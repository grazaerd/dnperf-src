#!/usr/bin/env python3
"""
Generate a C++ mem::Patch block from a raw byte-array list, pasted interactively.

Input accepts any of:
    0x66, 0x0F, 0x1F, 0x84, ...               (comma + 0x format)
    66 0F 1F 84 00 00 00 00 00 ...             (space-separated 2-digit)
    66 2E 0F1F 84 00 00000000 81 7B 12 6F6C6C2E
                                               (Cheat Engine "copy bytes")
    0x660F1F84...                              (one big run of hex)

Any hex chunk of even length is split into individual byte pairs.
Output arrays are always normalized to '0x66, 0x0F, ...' format.

Each block emits an `else { <log_func>(static_cast<const char*>(...)) }`
when the pattern scan fails. Disable with --no-else.

Usage:
    python gen_patches.py
    python gen_patches.py --start 23 --prefix hotspot
    python gen_patches.py --per-block
    python gen_patches.py --verbose
    python gen_patches.py --log-func mylog --no-else

Options:
    --start N       Variable index (default 1)
    --prefix NAME   Prefix for var names (default 'pHotspot')
    --per-block     Emit one pattern scan per line instead of merged block
    --verbose       Echo each parsed line in normalized 0x/comma format
    --log-func F    Logger function name (default 'logger')
    --no-else       Do not emit the else { logger(...) } block
"""

import re
import sys


def parse_bytes(line):
    """
    Parse any mix of:
        '0x66, 0x0F, 0x1F'
        '66 0F 1F'
        '66 2E 0F1F 84 00 00000000 81 7B 12 6F6C6C2E'   (Cheat Engine)
        '0x660F1F84'
    Every even-length hex chunk is split into 2-hex-digit byte pairs.
    Odd-length chunks are left-padded with '0'.
    Non-hex tokens (e.g. '??') are skipped.
    """
    # strip 0x / 0X prefixes anywhere in the line
    cleaned = re.sub(r'0[xX]', '', line)
    tokens = re.split(r'[,\s]+', cleaned.strip())
    result = []
    for tok in tokens:
        if not tok:
            continue
        if not re.fullmatch(r'[0-9A-Fa-f]+', tok):
            continue                      # skip non-hex (e.g. '??')
        if len(tok) % 2 == 1:
            tok = '0' + tok               # pad odd-length
        for i in range(0, len(tok), 2):
            result.append(int(tok[i:i+2], 16))
    return result


def detect_instr(ba):
    """Recognize NOP-prefix + cmp dword ptr [reg+disp], imm32."""
    if not ba:
        return None
    reg8 = ['rax', 'rcx', 'rdx', 'rbx', 'rsp', 'rbp', 'rsi', 'rdi']
    i = 0
    if len(ba) >= 9 and ba[:9] == [0x66, 0x0F, 0x1F, 0x84,
                                   0x00, 0x00, 0x00, 0x00, 0x00]:
        i = 9
    elif len(ba) >= 10 and ba[:10] == [0x66, 0x2E, 0x0F, 0x1F, 0x84,
                                       0x00, 0x00, 0x00, 0x00, 0x00]:
        i = 10
    rex_b = 0
    if i < len(ba) and 0x40 <= ba[i] <= 0x4F:
        rex_b = ba[i] & 0x01
        i += 1
    if i + 1 >= len(ba) or ba[i] != 0x81:
        return None
    modrm = ba[i + 1]
    mod, reg, rm = (modrm >> 6) & 3, (modrm >> 3) & 7, modrm & 7
    if reg != 7:
        return None
    if mod == 1:
        disp = ba[i + 2]; imm_start = i + 3
    elif mod == 0 and rm != 5:
        disp = 0; imm_start = i + 2
    else:
        return None
    if imm_start + 4 > len(ba):
        return None
    imm = bytes(ba[imm_start:imm_start + 4])
    imm_hex = int.from_bytes(imm, 'little')
    reg_idx = rm + (8 if rex_b else 0)
    reg_name = reg8[reg_idx] if reg_idx < 8 else f'r{reg_idx}'
    disp_str = f'+0x{disp:X}' if disp else ''
    ascii_str = ''.join(chr(b) if 32 <= b < 127 else '.' for b in imm)
    return f'cmp dword ptr [{reg_name}{disp_str}], 0x{imm_hex:08X}  "{ascii_str}"'


def format_bytes(ba):
    return ', '.join(f'0x{b:02X}' for b in ba)


def emit_else(var, log_func):
    return [
        '} else {',
        f'    {log_func}(static_cast<const char*>("{var} not found"));',
        '}',
    ]


def emit_merged(arrays, start, prefix, log_func, use_else):
    out = []
    offsets, running = [], 0
    for ba in arrays:
        offsets.append(running)
        running += len(ba)

    out.append(f'// ==== Merged patch block ({len(arrays)} arrays) ====')
    out.append('')
    out.append('/*')
    out.append(' * Patch layout (offset from base pattern match):')
    for i, (ba, off) in enumerate(zip(arrays, offsets), 1):
        desc = detect_instr(ba) or f'{len(ba)} bytes'
        out.append(f' *   arr{i} @ +0x{off:X}: {desc}')
    out.append(' */')
    out.append('')

    var, var_byte = f'{prefix}{start}', f'hotspotbyte{start}'

    out.append(f'void* {var} = nullptr;')
    out.append(f'const char* {var_byte} = "{{PATTERN}}"')
    out.append(f'mem::PatternScan({var_byte}, {var});')
    out.append(f'if ({var}) {{')
    for i, ba in enumerate(arrays, 1):
        out.append(f'    const unsigned char arr{i}[] = {{ {format_bytes(ba)} }};')
    out.append(f'    const uintptr_t var = std::bit_cast<uintptr_t>({var});')
    for i, off in enumerate(offsets, 1):
        addr = 'var' if off == 0 else f'var + 0x{off:X}'
        out.append(f'    mem::Patch(std::bit_cast<void*>({addr}), '
                   f'arr{i}, sizeof(arr{i}));')
    if use_else:
        out.extend(emit_else(var, log_func))
    else:
        out.append('}')
    return '\n'.join(out)


def emit_per_block(arrays, start, prefix, log_func, use_else):
    out = [f'// ==== {len(arrays)} pattern-scan blocks ====', '']
    out.append('/*')
    out.append(' * Summary:')
    for idx, ba in enumerate(arrays, start):
        desc = detect_instr(ba) or f'{len(ba)} bytes'
        out.append(f' *   Patch {idx}: {desc}')
    out.append(' */')
    out.append('')

    for idx, ba in enumerate(arrays, start):
        var, var_byte = f'{prefix}{idx}', f'hotspotbyte{idx}'
        arr_name = f'arr{idx}'
        desc = detect_instr(ba) or f'{len(ba)} bytes'

        out.append(f'// --- Patch {idx}: {desc} ---')
        out.append(f'void* {var} = nullptr;')
        out.append(f'const char* {var_byte} = '
                   f'"{{PATTERN_{idx}}}"')
        out.append(f'mem::PatternScan({var_byte}, {var});')
        out.append(f'if ({var}) {{')
        out.append(f'    const unsigned char {arr_name}[] = '
                   f'{{ {format_bytes(ba)} }};')
        out.append(f'    const uintptr_t var = '
                   f'std::bit_cast<uintptr_t>({var});')
        out.append(f'    mem::Patch(std::bit_cast<void*>(var), '
                   f'{arr_name}, sizeof({arr_name}));')
        if use_else:
            out.extend(emit_else(var, log_func))
        else:
            out.append('}')
        out.append('')
    return '\n'.join(out)


def read_interactive():
    print("Paste byte arrays (one per line). Blank line or Ctrl-D to finish.")
    print("Accepts:")
    print("    0x66, 0x0F, 0x1F, ...")
    print("    66 0F 1F 84 00 00 00 00 00 ...")
    print("    66 2E 0F1F 84 00 00000000 81 7B 12 6F6C6C2E   (Cheat Engine)")
    print()
    lines = []
    while True:
        try:
            line = input()
        except EOFError:
            break
        if not line.strip():
            break
        lines.append(line)
    return lines


def main():
    args = sys.argv[1:]
    start, prefix, per_block, verbose = 1, 'pHotspot', False, False
    log_func, use_else = 'logger', True
    i = 0
    while i < len(args):
        if args[i] == '--start' and i + 1 < len(args):
            start = int(args[i + 1], 0); i += 2
        elif args[i] == '--prefix' and i + 1 < len(args):
            prefix = args[i + 1]; i += 2
        elif args[i] == '--per-block':
            per_block = True; i += 1
        elif args[i] == '--verbose':
            verbose = True; i += 1
        elif args[i] == '--log-func' and i + 1 < len(args):
            log_func = args[i + 1]; i += 2
        elif args[i] == '--no-else':
            use_else = False; i += 1
        else:
            i += 1

    if sys.stdin.isatty():
        lines = read_interactive()
    else:
        lines = sys.stdin.read().splitlines()

    arrays = []
    raw_lines = []
    for line in lines:
        s = line.strip()
        if not s or s.startswith('#') or s.startswith('//'):
            continue
        try:
            data = parse_bytes(s)
            if data:
                arrays.append(data)
                raw_lines.append(s)
        except ValueError:
            pass

    if not arrays:
        print('No byte arrays found.', file=sys.stderr)
        sys.exit(1)

    if verbose:
        print()
        print('// ==== Normalized input (0x/comma format) ====')
        for i, (raw, ba) in enumerate(zip(raw_lines, arrays), 1):
            print(f'// line {i} ({len(ba)} bytes): {format_bytes(ba)}')
            print(f'//   raw: {raw}')
        print()

    if per_block:
        print(emit_per_block(arrays, start, prefix, log_func, use_else))
    else:
        print(emit_merged(arrays, start, prefix, log_func, use_else))


if __name__ == '__main__':
    main()