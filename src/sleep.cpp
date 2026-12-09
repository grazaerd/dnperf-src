#include <synchapi.h>
#include <handleapi.h>
#include <libloaderapi.h>

#include "polyhook2/PE/EatHook.hpp"
#include "polyhook2/PE/IatHook.hpp"
#include "sleep.hpp"

std::unique_ptr<PLH::EatHook> sleep_ptr;
std::uint64_t sleepcb = 0ull;
std::unique_ptr<PLH::IatHook> sleepkb_ptr;
std::uint64_t sleepkbcb = 0ull;
HMODULE hKernel32;
HMODULE hKernelBase;
const char* const s_sleep = "Sleep";

namespace SLP {
#define INFINITE 0xffffffff
// Replace KERNELBASE.Sleep
void HighResSleep(DWORD millisecond) {
    if (millisecond < 1) {
        return;
    }
    const HANDLE timer = CreateWaitableTimerExW(NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!timer) {
        return;
    }

    LARGE_INTEGER due_time;

    due_time.QuadPart = -static_cast<LONGLONG>(millisecond) * 10000;

    if (!SetWaitableTimer(timer, &due_time, 0, NULL, NULL, FALSE)) {
        CloseHandle(timer);
        return;
    }

    WaitForSingleObject(timer, INFINITE);

    CloseHandle(timer);
}

void Hook() {
    hKernel32 = GetModuleHandleA("kernel32.dll");
    hKernelBase = GetModuleHandleA("fmodex64.dll");
    sleep_ptr = std::make_unique<PLH::EatHook>(s_sleep, hKernel32, std::bit_cast<uint64_t>(&HighResSleep), std::bit_cast<uint64_t*>(&sleepcb));
    sleep_ptr->hook();
    sleepkb_ptr = std::make_unique<PLH::IatHook>(static_cast<std::string>("KernelBase.dll"),
                                        static_cast<std::string>("Sleep"),
                                        std::bit_cast<uint64_t>(&HighResSleep),
                                        &sleepkbcb,
                                        static_cast<std::wstring>(L"fmodex64.dll"));
    sleepkb_ptr->hook();

}

}
