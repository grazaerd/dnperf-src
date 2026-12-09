#include "shadowobj.hpp"
#include "polyhook2/Detour/x64Detour.hpp"
#include "mem.hpp"

#include <cstdint>
#include <memory>
// __attribute__((naked))
// void AsmRAX() {
//     asm volatile(
//         "mov %%rax, %[id]   \n\t"
//         "jmp *%[jmpcb] \n\t"
//     ::
//     [id] "m" (rdic58),
//     [jmpcb] "m" (cbID)
//     : "memory"
//     );
// }
namespace shadow {
    std::unique_ptr<PLH::x64Detour> g_detour;
    uint64_t g_detour_cb = 0ull;
    void* g_shadow = nullptr; // to skip add + 0x42
    uint64_t g_shadow_jmp = 0ull;

    __attribute__((naked))
    void no_shadow() {
        asm volatile(
            "cmpl $0x7A656572, -73(%%rbx)\n\t"
            "je 1f\n\t"
            "jmp *%[jmpcb]\n\t"
            "1:\n\t"
            "jmp *%[skipshadow]\n\t"
            ::
            [jmpcb] "m" (g_detour_cb),
            [skipshadow] "m" (g_shadow_jmp)
            : "memory"
        );
    }
    // this works but I need to remove shadow on ice I think
    void hook() {
        const char* shadowbyte = "41 b8 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 48 8d 4c 24 ?? e8 ?? ?? ?? ?? 48 8b 08 49 89 8f";
        mem::PatternScan(shadowbyte, g_shadow);
        if (g_shadow != nullptr) {
            g_shadow_jmp = std::bit_cast<uint64_t>(g_shadow) + 0x2C;
            g_detour = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(g_shadow), std::bit_cast<uint64_t>(&no_shadow), &g_detour_cb);

            g_detour->hook();
        }
    }


}
