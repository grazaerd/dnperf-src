#!/usr/bin/env python3
"""
Find a unique 4-byte signature for a target string within a candidate list.
Shows BOTH case-sensitive and case-insensitive patch variants for the best match.

Ranking criteria (in order):
  1. Fewer case-insensitive collisions  (hard fail avoided)
  2. Fewer past-NUL reads              (safety on short strings)
  3. Smaller offset                    (shorter encoding, e.g. disp8)
  4. Earlier alphabetical substring    (tie-break)

Options:
  --temp REG, -t   Scratch register for case-insensitive form (default: eax)
  --mem  REG, -m   Memory base register (default: rcx)
  --lowercase, -lc (kept for compatibility; both variants are always shown)

Usage:
    python find_sig.py
    python find_sig.py --temp ecx --mem r15
    python find_sig.py -t ecx -m r15
"""

import sys


# ---------------------------------------------------------------- NOP table

NOP_DATA = {
    1:  [0x90],
    2:  [0x66, 0x90],
    3:  [0x0F, 0x1F, 0x00],
    4:  [0x0F, 0x1F, 0x40, 0x00],
    5:  [0x0F, 0x1F, 0x44, 0x00, 0x00],
    6:  [0x66, 0x0F, 0x1F, 0x44, 0x00, 0x00],
    7:  [0x0F, 0x1F, 0x80, 0x00, 0x00, 0x00, 0x00],
    8:  [0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
    9:  [0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
    10: [0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
    11: [0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
    12: [0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
    13: [0x66, 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
    14: [0x66, 0x66, 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
    15: [0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00],
}


# ---------------------------------------------------------------- formatting

def fmt_raw(bs):
    """'66 0F 1F 84' — raw bytes, no 0x / no commas / uppercase."""
    return ' '.join(f'{b:02X}' for b in bs)


def format_nop_raw(byte_list):
    return fmt_raw(byte_list)


def print_nop_reference():
    print("NOP reference (raw, no 0x / no commas):")
    for n in sorted(NOP_DATA):
        print(f"  nop_{n:<2} = {format_nop_raw(NOP_DATA[n])}")
    print()
    print("Usage in mem::Patch:")
    print("  mem::Patch(std::bit_cast<void*>(var + 0xNN), "
          "mem::nop_K, sizeof(mem::nop_K));")
    print()


# ---------------------------------------------------------------- reg parsing

_REGS_32 = {'eax': 0, 'ecx': 1, 'edx': 2, 'ebx': 3,
            'esp': 4, 'ebp': 5, 'esi': 6, 'edi': 7}
_REGS_64 = {'rax': 0, 'rcx': 1, 'rdx': 2, 'rbx': 3,
            'rsp': 4, 'rbp': 5, 'rsi': 6, 'rdi': 7}


def _parse_32bit_reg(name):
    """Return (code, rex_r_bit) for a 32-bit register (eax..r15d)."""
    if name in _REGS_32:
        return _REGS_32[name], 0
    if name.startswith('r') and name.endswith('d'):
        try:
            n = int(name[1:-1])
        except ValueError:
            raise ValueError(f"Bad 32-bit reg: {name}")
        if 8 <= n <= 15:
            return n - 8, 0x04      # REX.R = 1
    raise ValueError(f"Unsupported 32-bit reg: {name}")


def _parse_64bit_reg(name):
    """Return (rm, rex_b_bit, needs_disp8_for_zero)."""
    if name in _REGS_64:
        rm = _REGS_64[name]
        return rm, 0, (rm == 5)     # rbp/r13 can't use mod=00
    if name.startswith('r'):
        try:
            n = int(name[1:])
        except ValueError:
            raise ValueError(f"Bad 64-bit reg: {name}")
        if 8 <= n <= 15:
            rm = n - 8
            return rm, 0x01, (rm == 5)  # REX.B = 1
    raise ValueError(f"Unsupported 64-bit reg: {name}")


# ---------------------------------------------------------------- opcode builders

def gen_mov_reg_mem32(dst, mem_base, offset):
    """mov dst32, [mem_base + offset]"""
    dst_code, rex_r = _parse_32bit_reg(dst)
    rm, rex_b, needs8 = _parse_64bit_reg(mem_base)
    out = []
    rex = 0x40 | rex_r | rex_b
    if rex != 0x40:
        out.append(rex)
    out.append(0x8B)
    if offset == 0 and not needs8:
        out.append((0 << 6) | (dst_code << 3) | rm)
    elif -128 <= offset <= 127:
        out.append((1 << 6) | (dst_code << 3) | rm)
        out.append(offset & 0xFF)
    else:
        out.append((2 << 6) | (dst_code << 3) | rm)
        out.extend((offset & 0xFFFFFFFF).to_bytes(4, 'little'))
    return out


def gen_or_reg_imm32(reg, imm32):
    """or reg32, imm32"""
    code, rex_r = _parse_32bit_reg(reg)
    rex = 0x40 | rex_r
    if code == 0 and rex == 0x40:
        # Short form: 0D id
        return [0x0D] + list((imm32 & 0xFFFFFFFF).to_bytes(4, 'little'))
    out = []
    if rex != 0x40:
        out.append(rex)
    out.append(0x81)
    out.append(0xC0 | (1 << 3) | code)
    out.extend((imm32 & 0xFFFFFFFF).to_bytes(4, 'little'))
    return out


def gen_cmp_reg_imm32(reg, imm32):
    """cmp reg32, imm32"""
    code, rex_r = _parse_32bit_reg(reg)
    rex = 0x40 | rex_r
    if code == 0 and rex == 0x40:
        return [0x3D] + list((imm32 & 0xFFFFFFFF).to_bytes(4, 'little'))
    out = []
    if rex != 0x40:
        out.append(rex)
    out.append(0x81)
    out.append(0xC0 | (7 << 3) | code)
    out.extend((imm32 & 0xFFFFFFFF).to_bytes(4, 'little'))
    return out


def gen_cmp_mem_imm32(mem_base, offset, imm32):
    """cmp dword ptr [mem_base + offset], imm32"""
    rm, rex_b, needs8 = _parse_64bit_reg(mem_base)
    out = []
    if rex_b:
        out.append(0x40 | rex_b)
    out.append(0x81)
    if offset == 0 and not needs8:
        out.append((0 << 6) | (7 << 3) | rm)
    elif -128 <= offset <= 127:
        out.append((1 << 6) | (7 << 3) | rm)
        out.append(offset & 0xFF)
    else:
        out.append((2 << 6) | (7 << 3) | rm)
        out.extend((offset & 0xFFFFFFFF).to_bytes(4, 'little'))
    out.extend((imm32 & 0xFFFFFFFF).to_bytes(4, 'little'))
    return out


def or20_dword(sig):
    """OR 0x20 into each byte of the 4-char ASCII substring, little-endian dword."""
    return int.from_bytes(bytes(b | 0x20 for b in sig.encode('ascii')), 'little')


# ---------------------------------------------------------------- signature search

def to_dword(s):
    """Little-endian 4-byte dword from an ASCII string of length 4."""
    return int.from_bytes(s.encode('ascii'), 'little')


def find_unique_signatures(target, candidates):
    """All offsets where the target's 4-byte substring is unique (case-sensitive)."""
    results = []
    if len(target) < 4:
        return results

    for offset in range(len(target) - 3):
        sig = target[offset:offset + 4]
        sig_lower = sig.lower()
        sig_dword = to_dword(sig)

        cs_collision = []
        ci_collision = []
        short_risk = []

        for c in candidates:
            if not c or c == target:
                continue
            if len(c) >= offset + 4:
                csub = c[offset:offset + 4]
                if csub == sig:
                    cs_collision.append(c)
                elif csub.lower() == sig_lower:
                    ci_collision.append(c)
            else:
                short_risk.append(c)

        if not cs_collision:
            results.append({
                'offset': offset,
                'substr': sig,
                'dword': sig_dword,
                'ci_collision': ci_collision,
                'short_risk': short_risk,
            })
    return results


def rank_key(r):
    return (len(r['ci_collision']), len(r['short_risk']),
            r['offset'], r['substr'])


# ---------------------------------------------------------------- output helpers

def print_patch_both(mem_reg, offset, substr, target, dword, temp_reg):
    """Print case-sensitive AND case-insensitive patch forms with opcodes."""
    off_hex = f"0x{offset:X}"
    d = f"{dword:08X}"
    or20 = or20_dword(substr)
    dor20 = f"{or20:08X}"

    # ----- case-sensitive -----
    print(f"[case-sensitive]")
    cs_asm = f"  cmp dword ptr [{mem_reg}+{off_hex}], {d}"
    print(f"{cs_asm}   ; \"{substr}\" -> {target}")
    try:
        cmp_mem_b = gen_cmp_mem_imm32(mem_reg, offset, dword)
        print(f"{' ' * len(cs_asm)}   ; opcode: {fmt_raw(cmp_mem_b)}")
    except ValueError:
        pass
    print(f"  jz  <match_target>")
    print()

    # ----- case-insensitive -----
    print(f"[case-insensitive]  (OR 0x20 per byte)")
    mov_b = gen_mov_reg_mem32(temp_reg, mem_reg, offset)
    or_b = gen_or_reg_imm32(temp_reg, 0x20202020)
    cmp_b = gen_cmp_reg_imm32(temp_reg, or20)

    lines = [
        (f"  mov {temp_reg}, [{mem_reg}+{off_hex}]", mov_b, ''),
        (f"  or  {temp_reg}, 20202020",              or_b,  ''),
        (f"  cmp {temp_reg}, {dor20}",               cmp_b, f'("{substr}" OR 0x20)'),
        (f"  jz  <match_target>",                    None,  ''),
    ]
    w = max(len(l[0]) for l in lines)
    for asm, op, note in lines:
        line = asm.ljust(w)
        if op is not None:
            line += f"   ; opcode: {fmt_raw(op)}"
            if note:
                line += f"   {note}"
        print(line)

    all_b = mov_b + or_b + cmp_b
    print()
    print(f"  combined ({len(all_b)} bytes): {fmt_raw(all_b)}")
    print("  C++: { " + ', '.join(f'0x{b:02X}' for b in all_b) + " }")


# ---------------------------------------------------------------- CLI

def parse_args(argv):
    opts = {'temp': 'eax', 'mem': 'rcx'}
    i = 0
    while i < len(argv):
        a = argv[i]
        if a in ('--temp', '-t') and i + 1 < len(argv):
            opts['temp'] = argv[i + 1]; i += 2
        elif a in ('--mem', '-m') and i + 1 < len(argv):
            opts['mem'] = argv[i + 1]; i += 2
        elif a in ('--lowercase', '-lc'):
            # legacy flag; both variants always shown
            i += 1
        elif a in ('-h', '--help'):
            print(__doc__)
            sys.exit(0)
        else:
            print(f"!! Unknown arg: {a}", file=sys.stderr)
            sys.exit(1)
    return opts


# ---------------------------------------------------------------- main

def main():
    opts = parse_args(sys.argv[1:])
    temp_reg = opts['temp']
    mem_reg = opts['mem']

    print("Enter unique target name:")
    try:
        target = input("> ").strip()
    except EOFError:
        return
    if not target:
        print("Empty target. Aborting.")
        return

    print()
    print("Paste candidate list (one per line). Blank line or Ctrl-D to finish:")
    candidates = []
    while True:
        try:
            line = input()
        except EOFError:
            break
        s = line.strip()
        if not s:
            break
        candidates.append(s)

    print()
    results = find_unique_signatures(target, candidates)

    if not results:
        print(f"!! No unique 4-byte signature found for '{target}'.")
        print("   Try a longer match or check for near-duplicates in the list.")
        print()
        print_nop_reference()
        return

    results.sort(key=rank_key)

    print(f"Target: {target}   len={len(target)}")
    print(f"Candidates: {len(candidates)}")
    print(f"Memory base: {mem_reg}   Temp reg: {temp_reg}")
    print()
    print(f"{'#':>2}  {'off':>5}  {'substr':>6}  {'bytes':>10}  {'dword':>10}  notes")
    print("-" * 82)

    for i, r in enumerate(results, 1):
        d = f"{r['dword']:08X}"
        b = r['substr'].encode('ascii').hex().upper()
        off_hex = f"0x{r['offset']:X}"
        notes = []
        if r['short_risk']:
            notes.append(f"{len(r['short_risk'])} short")
        if r['ci_collision']:
            notes.append(f"ci-collision: {r['ci_collision'][0]}")
        if i == 1:
            notes.append("<<< BEST")
        elif i == len(results):
            notes.append("<<< worst")
        note_str = "; ".join(notes) if notes else "OK"
        print(f"{i:>2}  {off_hex:>5}  {r['substr']:>6}  {b:>10}  {d:>10}  {note_str}")

    print()

    best = results[0]
    print(f"Recommended patch (offset +0x{best['offset']:X}):")
    print_patch_both(mem_reg, best['offset'], best['substr'], target,
                     best['dword'], temp_reg)
    print()

    short_alt = next((r for r in results if r['offset'] <= 7 and r is not best), None)
    if short_alt:
        print(f"--- Shorter alternative (disp8) — offset +0x{short_alt['offset']:X} ---")
        print_patch_both(mem_reg, short_alt['offset'], short_alt['substr'], target,
                         short_alt['dword'], temp_reg)
        print()

    print("Notes:")
    print(f"  - Adjust [{mem_reg}+...] to [r15+...], [rbx+...], etc. for your site.")
    print("  - If string is at [rbp-0x64]:  [rbp-0x64+0xNN] = [rbp-(0x64-0xNN)]")
    print("  - If string is at [rbp-0x40] (decimal -64):  [rbp-(0x40-0xNN)]")
    print("  - Original _stricmp is case-insensitive; use the case-insensitive form")
    print("    if incoming casing is not guaranteed. The case-sensitive cmp is shorter.")
    print("  - CE syntax: no 'h' suffix on the immediate.")
    print("  - 'short' means the offset reads past a shorter candidate's NUL.")
    print("    In this code path the buffer is a fixed-size SSE copy, so bytes")
    print("    past NUL are deterministic, not garbage — low real risk.")
    print(f"  - Case-insensitive form clobbers the temp register ({temp_reg});")
    print("    use --temp to change.")
    print("  - OR 0x20 mangles '_', '@', '[', '\\', ']', '^'; both sides are OR'd")
    print("    identically, so matching still works, but the immediate reflects")
    print("    those mangled bytes.")
    print()
    print_nop_reference()


if __name__ == "__main__":
    main()