#include <bit>
#include <cstdint>
#include <memory>

#include "polyhook2/Detour/x64Detour.hpp"
#include "mem.hpp"
#include "util.hpp"
#include "guildmark.hpp"
#include "log.hpp"

uint64_t addrc_1 = 0ull; // 48 81 ec ?? ?? ?? ?? 4c 8b ca
uint64_t addrc_2 = 0ull; // e8 ?? ?? ?? ?? 44 8b cd 4c 8d 05 ?? ?? ?? ?? ba ?? ?? ?? ?? 48 8d 4c 24 ?? e8 ?? ?? ?? ?? 0f b7 0f
uint64_t addrc_3 = 0ull; // e8 ?? ?? ?? ?? 66 83 c3 ?? 66 3b df
uint64_t addrc_4 = 0ull; // e8 ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 0f 57 f6
uint64_t addrc_5 = 0ull; // e8 ?? ?? ?? ?? b9 ?? ?? ?? ?? 0f b7 96
uint64_t addrc_6 = 0ull; // 48 89 5c 24 ?? 48 89 6c 24 ?? 56 48 83 ec ?? 48 c7 02
uint64_t addrc_7 = 0ull; // 48 89 5c 24 ?? 48 89 74 24 ?? 57 48 83 ec ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 44 24 ?? 80 3d
__attribute__((used, retain, aligned(16)))
uint32_t addrval[16] = {
    0x3D000000u, 0x00000000u, 0x00000000u, 0x00000000u,   // 0..3
    0x00000000u, 0xBD000000u, 0x00000000u, 0x00000000u,   // 4..7
    0x00000000u, 0x00000000u, 0x3F000000u, 0x00000000u,   // 8..11
    0xBF800000u, 0x3F800000u, 0x3F000000u, 0x3F800000u,   // 12..15
};
uint64_t addrp = 0ull; // 48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 0f 28 c6 e8 ?? ?? ?? ?? 48 8b 8b + 3
uint64_t jmpback = 0ull; // 45 84 ff 74 ?? 48 8b ce ff 15 ?? ?? ?? ?? 48 8b c7 4c 8d 9c 24

uint64_t nullcb = 0ull;
uint32_t isDX11 = 0u; // c6 05 ?? ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 44 39 78
void* p_dx11 = nullptr;

std::unique_ptr<PLH::x64Detour> g_hook_guildmark;
void* g_dtr_addr = nullptr; // 80 3D ?? ?? ?? ?? ?? 0F 85 FB 03 00 00

__attribute__((naked, noinline))
void dragonnest_E9AE68() {
    asm volatile(
        ".intel_syntax noprefix\n"
        "    jmp .L_E9AE73\n"
        ".L_E9AE6A:\n"
        "    add rsp, 0x70\n"
        "    mov r14, qword ptr [rip + jmpback]\n"
        "    jmp r14\n"                                   // return back
        ".L_E9AE73:\n"
        "    sub rsp, 0x70\n"
        "    movzx eax, word ptr [rbx+0x13C]\n"
        "    cmp ax, 0xFFFF\n"
        "    je .L_E9AE6A\n"
        "    mov word ptr [rsp+0x60], ax\n"
        "    mov ecx, 1\n"
        "    lea rdx, [rsp+0x60]\n"
        "    xor r8d, r8d\n"
        "    mov rax, qword ptr [rip + addrc_1]\n"
        "    call rax\n"
        "    cmp ax, 0xFFFF\n"
        "    je .L_E9AE6A\n"
        "    mov dword ptr [rsp+0x62], eax\n"
        "    and eax, 0x0F\n"
        "    lea r13d, [rax+0xE2]\n"
        "    mov ecx, r13d\n"
        "    movzx edx, word ptr [rsp+0x62]\n"
        "    mov rax, qword ptr [rip + addrc_2]\n"
        "    call rax\n"
        "    mov ecx, r13d\n"
        "    mov edx, 1\n"
        "    mov rax, qword ptr [rip + addrc_3]\n"
        "    call rax\n"
        "    mov ecx, r13d\n"
        "    xor edx, edx\n"
        "    xor r8d, r8d\n"
        "    mov r9d, 0x80\n"
        "    mov dword ptr [rsp+0x20], 0x80\n"
        "    mov rax, qword ptr [rip + addrc_4]\n"
        "    call rax\n"
        "    mov ecx, r13d\n"
        "    xor edx, edx\n"
        "    lea r8,  [rip + addrval]\n"
        "    mov rax, qword ptr [rip + addrc_5]\n"
        "    call rax\n"
        "    mov ecx, r14d\n"
        "    lea rax, [rip + .L_E9AF12]\n"
        "    call rax\n"
        "    mov ecx, r12d\n"
        "    lea rax, [rip + .L_E9AF12]\n"
        "    call rax\n"
        "    mov ecx, dword ptr [rbp+0x7F]\n"
        "    lea rax, [rip + .L_E9AF12]\n"
        "    call rax\n"
        "    jmp .L_E9AE6A\n"

        ".L_E9AF12:\n"
        "    jmp .L_E9AF19\n"
        ".L_E9AF14:\n"
        "    add rsp, 0x78\n"
        "    ret\n"
        ".L_E9AF19:\n"
        "    sub rsp, 0x78\n"
        "    mov dword ptr [rsp+0x58], ecx\n"
        "    mov r8d, ecx\n"
        "    shr r8d, 6\n"
        "    mov rcx, qword ptr [rip + addrp]\n"
        "    lea rdx, [rsp+0x60]\n"
        "    mov rax, qword ptr [rip + addrc_6]\n"
        "    call rax\n"
        "    mov rbx, qword ptr [rax+0x08]\n"
        "    test rbx, rbx\n"
        "    je .L_E9AF14\n"
        "    mov r8d, dword ptr [rbx+0x124]\n"
        "    mov r9d, dword ptr [rbx+0x128]\n"
        "    cmp r8d, 0xFFFFFFFF\n"
        "    je .L_E9AF14\n"
        "    mov ecx, r8d\n"
        "    shr ecx, 6\n"
        "    je .L_E9AF14\n"
        "    mov eax, dword ptr [rsp+0x58]\n"
        "    and eax, 0x3F\n"
        "    xor edx, edx\n"
        "    div ecx\n"
        "    shl edx, 6\n"
        "    shl eax, 6\n"
        "    mov dword ptr [rsp+0x48], edx\n"
        "    mov dword ptr [rsp+0x4C], eax\n"
        "    add edx, 0x40\n"
        "    add eax, 0x40\n"
        "    mov dword ptr [rsp+0x50], edx\n"
        "    mov dword ptr [rsp+0x54], eax\n"
        "    movzx edx, word ptr [rbx+0x13C]\n"
        "    mov ecx, r13d\n"
        "    lea rax, [rsp+0x48]\n"
        "    mov qword ptr [rsp+0x20], rax\n"
        "    xor r10d, r10d\n"
        "    mov qword ptr [rsp+0x28], r10\n"
        "    mov qword ptr [rsp+0x30], r10\n"
        "    mov qword ptr [rsp+0x40], r10\n"
        "    mov dword ptr [rsp+0x38], 0xFFFFFFFF\n"
        "    mov rax, qword ptr [rip + addrc_7]\n"
        "    call rax\n"
        "    jmp .L_E9AF14\n"

        ".att_syntax prefix\n"
    );
}
namespace guildmark {

    void initialize() {
        const char* addrc_1byte = "48 81 ec ?? ?? ?? ?? 4c 8b ca";
        mem::PatternScan(addrc_1byte, *std::bit_cast<void**>(&addrc_1));

        const char* addrc_2byte = "e8 ?? ?? ?? ?? 44 8b cd 4c 8d 05 ?? ?? ?? ?? ba ?? ?? ?? ?? 48 8d 4c 24 ?? e8 ?? ?? ?? ?? 0f b7 0f";
        mem::PatternScan(addrc_2byte, *std::bit_cast<void**>(&addrc_2));
        if (addrc_2 != 0ull) {
            addrc_2 = mem::GetCallAddress(static_cast<int64_t>(addrc_2));
        }

        const char* addrc_3byte = "e8 ?? ?? ?? ?? 66 83 c3 ?? 66 3b df";
        mem::PatternScan(addrc_3byte, *std::bit_cast<void**>(&addrc_3));
        if (addrc_3 != 0ull) {
            addrc_3 = mem::GetCallAddress(static_cast<int64_t>(addrc_3));
        }

        const char* addrc_4byte = "e8 ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 0f 57 f6";
        mem::PatternScan(addrc_4byte, *std::bit_cast<void**>(&addrc_4));
        if (addrc_4 != 0ull) {
            addrc_4 = mem::GetCallAddress(static_cast<int64_t>(addrc_4));
        }

        const char* addrc_5byte = "e8 ?? ?? ?? ?? b9 ?? ?? ?? ?? 0f b7 96";
        mem::PatternScan(addrc_5byte, *std::bit_cast<void**>(&addrc_5));
        if (addrc_5 != 0ull) {
            addrc_5 = mem::GetCallAddress(static_cast<int64_t>(addrc_5));
        }

        const char* addrc_6byte = "48 89 5c 24 ?? 48 89 6c 24 ?? 56 48 83 ec ?? 48 c7 02";
        mem::PatternScan(addrc_6byte, *std::bit_cast<void**>(&addrc_6));

        const char* addrc_7byte = "48 89 5c 24 ?? 48 89 74 24 ?? 57 48 83 ec ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 44 24 ?? 80 3d";
        mem::PatternScan(addrc_7byte, *std::bit_cast<void**>(&addrc_7));

        const char* interfacebyte = "48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 0f 28 c6 e8 ?? ?? ?? ?? 48 8b 8b";
        mem::PatternScan(interfacebyte, *std::bit_cast<void**>(&addrp));
        if (addrp != 0ull) {
            addrp = *std::bit_cast<uint64_t*>((mem::moduleBase + mem::FindRVA(mem::moduleBase, std::bit_cast<void*>(addrp), 3, 7)));
        }

        const char* dtrbyte = "80 3D ?? ?? ?? ?? ?? 0F 85 FB 03 00 00";
        mem::PatternScan(dtrbyte, g_dtr_addr);

        const char* dxbyte = "c6 05 ?? ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 44 39 78";
        mem::PatternScan(dxbyte, p_dx11);

        const char* jmpbyte = "45 84 ff 74 ?? 48 8b ce ff 15 ?? ?? ?? ?? 48 8b c7 4c 8d 9c 24";
        mem::PatternScan(jmpbyte, *std::bit_cast<void**>(&jmpback));
    }

    // check if dx11 or not and add timer for 10s
    void hook() {
        uint8_t timer = 3;
        if (addrc_1 != 0ull && addrc_2 != 0ull && addrc_3 != 0ull && addrc_4 != 0ull && addrc_5 != 0ull && addrc_6 != 0ull && addrc_7 != 0ull && addrp != 0ull && p_dx11 != nullptr && g_dtr_addr != nullptr && jmpback != 0ull) {
            while (isDX11 != 1) {
                util::highres_sleep(1000);
                if (p_dx11 != nullptr) {
                    isDX11 = *std::bit_cast<volatile uint8_t*>((mem::moduleBase + mem::FindRVA(mem::moduleBase, std::bit_cast<void*>(p_dx11), 2, 7)));
                }
                if (isDX11 == 1) {
                    break;
                }
                timer--;
                if (timer == 0) {
                    break;
                }
            }
            if (isDX11 == 1) {
                if (g_dtr_addr != nullptr) {
                    g_hook_guildmark = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(g_dtr_addr), std::bit_cast<uint64_t>(&dragonnest_E9AE68), &nullcb);
                    g_hook_guildmark->hook();
                }
            }
        }
    }

}