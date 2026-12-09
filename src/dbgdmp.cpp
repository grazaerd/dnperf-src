// 44 8b ce 48 8b c8 4c 89 7c 24
#include <cstdint>
#include <memory>
#include <polyhook2/Detour/x64Detour.hpp>
#include "mem.hpp"



namespace dbg {

    std::unique_ptr<PLH::x64Detour> g_dbg;
    uint64_t g_dbg_cb = 0ull;

    __attribute__((naked))
    void detour_dbg() {
        asm volatile(
            "mov $0x002E1826, %%esi  \n\t"
            "jmp *%[jmpcb]           \n\t"
            :
            :
              [jmpcb] "m"(g_dbg_cb)
            : "memory"
        );
    }

    void hook() {

        void* adrs = nullptr;
        const char* adrsbyte = "44 8b ce 48 8b c8 4c 89 7c 24";
        mem::PatternScan(adrsbyte, adrs);

        if (adrs != nullptr) {
              g_dbg = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(adrs), std::bit_cast<uint64_t>(&detour_dbg), &g_dbg_cb);

            g_dbg->hook();
        }

    }


}
