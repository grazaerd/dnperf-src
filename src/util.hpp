#ifndef UTIL_HPP
#define UTIL_HPP

#include <io.h>
#include <cstdint>
#include <windows.h>

#if defined(__GNUC__)
#define likely(x)   __builtin_expect((x), 1)
#define unlikely(x) __builtin_expect((x), 0)
#else
#define likely(x)   (x)
#define unlikely(x) (x)
#endif

namespace util {

inline bool access(const char* path, std::uint8_t mode) {
    if (_access_s(path, mode) == 0) {
        return true;
    } else {
        return false;
    }
    return false;
}

inline void highres_sleep(DWORD millisecond) {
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

}

#endif
