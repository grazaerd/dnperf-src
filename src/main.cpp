#include <Windows.h>
#include <bit>
#include <cstddef>
#include <memory>
#include <polyhook2/Misc.hpp>
#include <synchapi.h>
#include <unordered_map>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <thread>
#include <cstdint>
#include <d3dx9.h>
#include <timeapi.h>
#include "proxy.hpp"
#include "mem.hpp"
#include "polyhook2/PE/IatHook.hpp"
#include "polyhook2/Detour/x64Detour.hpp"
#include "patches.hpp"
#include "dxport.hpp"
#include "createfile.hpp"
#include "sleep.hpp"
#include "io.hpp"
#include "stringsimd/strhook.hpp"
#include "classhook.hpp"
#include <dbghelp.h>
#include <winnt.h>
#include "crashlog.hpp"
#include "threadpool.h"
#include "fmod.hpp"
#include "assembly/inlasm.hpp"
#include "classhook.hpp"
#include "socket.hpp"
#include "libdeflate.h"
#include <float.h>
#include "assembly/inlasm.hpp"
#include <libloaderapi.h>
#include "getenv.hpp"
#include "dbgdmp.hpp"
#include "libcpuid.h"
#include "shadowobj.hpp"
#include <stdatomic.h>
#include "util.hpp"
#include <d3dx9math.h>
#include "guildmark.hpp"
#include "nanfix.hpp"
#include "shadowfixes.hpp"
#include "texbypass.hpp"

// #include "faststart.hpp"
HMODULE ourModule = nullptr;

std::unique_ptr<PLH::IatHook> g_VirtFreeHook;
uint64_t g_VirtFreeCallBack = 0ULL;
std::unique_ptr<PLH::IatHook> g_VirtAllocHook;
uint64_t g_VirtAllocCallBack = 0ULL;

std::unique_ptr<PLH::x64Detour> test1;
uint64_t test1cb = 0ULL;
std::unique_ptr<PLH::IatHook> test2;
uint64_t test2cb = 0ULL;
std::unique_ptr<PLH::IatHook> test3;
uint64_t test3cb = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test3;
uint64_t g_TestCallBack3 = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test4;
uint64_t g_TestCallBack4 = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test5;
uint64_t g_TestCallBack5 = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test7;
uint64_t g_TestCallBack7 = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test8;
uint64_t g_TestCallBack8 = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test9;
uint64_t g_TestCallBack9 = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test10;
uint64_t g_TestCallBack10 = 0ULL;
std::unique_ptr<PLH::x64Detour> g_Test11;
uint64_t g_TestCallBack11 = 0ULL;

std::unique_ptr<PLH::x64Detour> DetourPLH5;
uint64_t FtECB = 0ULL;


std::unique_ptr<PLH::x64Detour> myDetour2;
std::unique_ptr<PLH::x64Detour> myDetour3;
uint64_t myDetour3cb = 0ULL;

void* MemsetAddr = nullptr;

void* memleak2 = nullptr;

using LoadingEnd2 = void(*)();
LoadingEnd2 LoadEnd2 = nullptr;
uint64_t LoadEndCB2 = 0ULL;

using LoadingEnd3 = void(*)();
LoadingEnd3 LoadEnd3 = nullptr;
uint64_t LoadEndCB3 = 0ULL;

void* getfield = nullptr;
using GetField = void(*)();
GetField GFld = (GetField)getfield;
uint64_t GFldCB = 0ull;

void* pIFn = nullptr;
using InitFn = void(*)();
InitFn IFn = nullptr;
std::atomic<bool> istitle = { false };
std::unique_ptr<PLH::x64Detour> titlehook_ptr;
uint64_t titlehookcb = 0ULL;

void(*lg)() = nullptr;
void* ptitlescreen = nullptr;

void* pxigncode3 = nullptr;
uint64_t* xignparam1 = 0ull;
using xigncode3 = uint64_t(__fastcall*)(uint64_t*, std::int64_t);
auto xc3 = std::bit_cast<xigncode3>(pxigncode3);

void* pxignparam = nullptr;

std::unique_ptr<PLH::x64Detour> connecthook_ptr;
uint64_t onconnectcb = 0ULL;

void(*onconnect)() = nullptr;
bool isconnect = false;

LONG g_init_flag = 0;

std::unique_ptr<PLH::x64Detour> strlenlike_ptr;
uint64_t strlenlikecb = 0ULL;

// needs to be global
void* ptop_res = nullptr;
void* pbottom_res = nullptr;

HANDLE hEvt = CreateEventA(nullptr, TRUE, FALSE, nullptr);   // manual-reset
void TitleHook() {
    SetEvent(hEvt);
    PLH::FnCast(titlehookcb, lg)();
}
void ConnectHook() {
    isconnect = true;
    PLH::FnCast(onconnectcb, onconnect)();
}

void ProcessAddress() {
    // const char* memleakbyte2 = "48 8b c6 48 8b 4d ?? 48 33 cc e8 ?? ?? ?? ?? 48 8b 9c 24 ?? ?? ?? ?? 48 81 c4 ?? ?? ?? ?? 41 5f 41 5e 41 5d 41 5c 5f 5e 5d c3 e8 ?? ?? ?? ?? 90 e8 ?? ?? ?? ?? 90 48 8d 0d";
    // mem::PatternScan(memleakbyte2, memleak2);
    const char* initfuncbyte = "48 8b c4 55 41 54 41 55 41 56 41 57 48 8d a8 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 85 ?? ?? ?? ?? 45 33 ed";
    mem::PatternScan(initfuncbyte, pIFn);
    IFn = reinterpret_cast<InitFn>(pIFn);
    void* ploadstuff1 = nullptr;
    const char* ploadstuff1byte = "e8 ?? ?? ?? ?? 4d 85 f6 74 ?? 41 83 be ?? ?? ?? ?? ?? 7d ?? 41 c7 86 ?? ?? ?? ?? ?? ?? ?? ?? 4d 89 be";
    mem::PatternScan(ploadstuff1byte, ploadstuff1);
    if (ploadstuff1 != nullptr){
        mem::Patch(std::bit_cast<void*>(ploadstuff1), mem::nop_5, sizeof(mem::nop_5));
    }

    ptitlescreen = ploadstuff1;
}
// int zlibhook(unsigned char* dest, unsigned long* destlen, const unsigned char* source, unsigned long sourcelen) {
//         if (destlen == nullptr) {
//             return Z_STREAM_ERROR;
//         }

//         size_t ng_destlen = static_cast<size_t>(*destlen);
//         const size_t ng_sourcelen = static_cast<size_t>(sourcelen);
//         const int result = zng_uncompress(dest, &ng_destlen, source, ng_sourcelen);
//         *destlen = static_cast<unsigned long>(ng_destlen);

//         return result;
// }
struct libdeflate_decompressor* decompressor = libdeflate_alloc_decompressor();

int zlibhook(unsigned char* dest, unsigned long* destlen, const unsigned char* source, unsigned long sourcelen) {
    #define Z_OK             0
    #define Z_STREAM_ERROR  -2
    #define Z_DATA_ERROR    -3
    #define Z_MEM_ERROR     -4
    #define Z_BUF_ERROR     -5

    if (destlen == nullptr) { return Z_STREAM_ERROR; }

    if (decompressor == nullptr) { return Z_MEM_ERROR; }

    size_t actual_out_bytes = 0;

    enum libdeflate_result result = libdeflate_zlib_decompress(
        decompressor,
        source,
        sourcelen,
        dest,
        *destlen,
        &actual_out_bytes
    );

    // libdeflate_free_decompressor(decompressor);
    if (result == LIBDEFLATE_SUCCESS) {
        *destlen = static_cast<unsigned long>(actual_out_bytes);
        return Z_OK;
    } else if (result == LIBDEFLATE_INSUFFICIENT_SPACE) {
        return Z_BUF_ERROR;
    } else {
        return Z_DATA_ERROR;
    }
}
void Fast() {
    logger((const char*)"Build Date: ",
           (const char*)__DATE__,
           (const char*)" ",
           (const char*)__TIME__);
    strsimd_hook::initialize();
    void* ZlibAddress = nullptr;
    const char* zlibbyte = "40 57 48 81 ec ?? ?? ?? ?? 8b 02";
    const char* zlibbyte2 = "48 89 5c 24 ?? 55 56 41 55 41 56 41 57 48 81 ec";
    // const char* strnlen = "8b 05 ?? ?? ?? ?? 4c 8b c9 83 f8";

    mem::PatternScan(zlibbyte, ZlibAddress);
    if (ZlibAddress != nullptr) {
        g_Test7 = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ZlibAddress), std::bit_cast<uint64_t>(&zlibhook), &g_TestCallBack7);
        g_Test7->hook();
    } else {
        mem::PatternScan(zlibbyte2, ZlibAddress);
        g_Test7 = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ZlibAddress), std::bit_cast<uint64_t>(&zlibhook), &g_TestCallBack7);
        g_Test7->hook();
    }
}

void LimitRam() {
    HANDLE hJob = CreateJobObjectA(nullptr, nullptr);

    auto jobLimitInfo = JOBOBJECT_EXTENDED_LIMIT_INFORMATION{};
    jobLimitInfo.BasicLimitInformation.LimitFlags = /*JOB_OBJECT_LIMIT_WORKINGSET |*/ JOB_OBJECT_LIMIT_SCHEDULING_CLASS;
    // jobLimitInfo.BasicLimitInformation.MinimumWorkingSetSize = 100 * 1024 * 1024;
    // jobLimitInfo.BasicLimitInformation.MaximumWorkingSetSize = 2648ULL * 1024 * 1024;
    jobLimitInfo.BasicLimitInformation.SchedulingClass = 9;
    SetInformationJobObject(hJob, JobObjectExtendedLimitInformation, &jobLimitInfo, sizeof(jobLimitInfo));
    AssignProcessToJobObject(hJob, mem::hProcess);
}


void HighResSleep(DWORD millisecond) {
    if (millisecond < 1 || millisecond == 1000) {
        return;
    }
    const HANDLE timer = CreateWaitableTimerEx(NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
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
// RVAs from the disassembly
#define RVA_BASE 0x1418A40ULL
#define RVA_END  0x1418A48ULL

// Addresses of the *game's* globals, not the values
extern int64_t * const g_p_base =
    (int64_t *)(mem::moduleBase + RVA_BASE);
extern int64_t * const g_p_end  =
    (int64_t *)(mem::moduleBase + RVA_END);

char sub_1400A66102(uint64_t a1, uint64_t a2)
{
    // Fast reject (matches original: a1 == -1 or a2 == 0).
    if (unlikely(a1 == (uint64_t)-1) || unlikely(a2 == 0))
        return 0;

    // The original treats a1's low 32 bits as a signed index.
    const uint32_t idx = (uint32_t)a1;
    if (unlikely((int32_t)idx < 0))
        return 0;

    // Re-read the range on every call. Acquire pairs with the writer's
    // release-publish of `end`, so everything the writer wrote before
    // advancing `end` is guaranteed visible below.
    const int64_t base =
        atomic_load_explicit((_Atomic int64_t *)g_p_base, memory_order_acquire);
    const int64_t end  =
        atomic_load_explicit((_Atomic int64_t *)g_p_end,  memory_order_acquire);

    // Unsigned compare: one branch covers the upper bound.
    const uint32_t count = (uint32_t)((end - base) >> 4);
    if (unlikely(idx >= count))
        return 0;

    // Fields are covered by the acquire on `end`, so relaxed is enough.
    _Atomic(int64_t) *v5 =
        (_Atomic int64_t *)(base + ((int64_t)idx << 4));
    const int64_t f0 = atomic_load_explicit(&v5[0], memory_order_relaxed);
    const int64_t f1 = atomic_load_explicit(&v5[1], memory_order_relaxed);

    return (f0 == (int64_t)a1 && f1 == (int64_t)a2) ? 1 : 0;
}
__attribute__((naked))
void FastDDSMeta() {
    asm volatile(
        ".intel_syntax noprefix\n"

        "cmp   rdx, 0x80\n"
        "jb    1f\n"
        "cmp   DWORD PTR [rcx], 0x20534444\n"
        "jne   1f\n"
        "cmp   DWORD PTR [rcx+4], 124\n"
        "jne   1f\n"
        "test  BYTE PTR [rcx+10], 0x80\n"
        "jnz   1f\n"
        "cmp   DWORD PTR [rcx+28], 1\n"
        "ja    1f\n"
        "test  BYTE PTR [rcx+80], 4\n"
        "jz    2f\n"
        "cmp   DWORD PTR [rcx+84], 0x30315844\n"
        "jne   2f\n"
        "cmp   rdx, 0x94\n"
        "jb    1f\n"
        "cmp   DWORD PTR [rcx+132], 3\n"
        "jne   1f\n"

        "2:\n"
        "mov   QWORD PTR [r9+32], 1\n"
        "mov   DWORD PTR [r9+52], 3\n"
        "xor   eax, eax\n"
        "ret\n"

        "1:\n"
        "mov   eax, 0x80004005\n"
        "ret\n"

        ".att_syntax prefix\n"
    );
}
__attribute__((naked))
void sub_1400A6610() {
    __asm__ __volatile__(
        ".intel_syntax noprefix\n\t"
        "xor     eax, eax\n\t"
        "cmp     rcx, -1\n\t"
        "je      1f\n\t"
        "test    rdx, rdx\n\t"
        "je      1f\n\t"

        "test    ecx, ecx\n\t"
        "js      2f\n\t"

        "mov     rax, [rip + g_p_base]\n\t"
        "mov     rax, [rax]\n\t"
        "mov     r8,  [rip + g_p_end]\n\t"
        "mov     r8,  [r8]\n\t"
        "sub     r8,  rax\n\t"
        "shr     r8,  4\n\t"
        "cmp     ecx, r8d\n\t"
        "jae     2f\n\t"

        "mov     r8d, ecx\n\t"
        "and     r8d, 0x7FFFFFFF\n\t"
        "shl     r8,  4\n\t"

        "mov     r9,  [rax + r8]\n\t"
        "mov     rax, [rax + r8 + 8]\n\t"

        "xor     r9,  rcx\n\t"
        "xor     rax, rdx\n\t"
        "or      rax, r9\n\t"
        "sete    al\n\t"

        "1:\n\t"
        "ret\n\t"

        "2:\n\t"
        "xor     eax, eax\n\t"
        "ret\n\t"

        ".att_syntax prefix"
    );
}
__attribute__((target("avx2,fma")))
int64_t sub_140BD0EF0(int64_t a1, int32_t a2, int64_t a3) {
    const int32_t base_idx = *reinterpret_cast<int32_t*>(a1 + 8);
    const int32_t delta = static_cast<int32_t>(
        static_cast<uint32_t>(a2) - static_cast<uint32_t>(base_idx));

    int32_t* const counter_ptr = reinterpret_cast<int32_t*>(
        *reinterpret_cast<int64_t*>(a1 + 64) + 4LL * delta);

    const bool negate_flag = *reinterpret_cast<uint8_t*>(a1 + 88) != 0;
    int32_t n = *counter_ptr;

    if (n > 0 || !negate_flag) {
        if (n < 0) {
            const uint32_t u = static_cast<uint32_t>(n);
            const uint32_t m = 0u - (u >> 31);
            n = static_cast<int32_t>((u ^ m) - m);
            *counter_ptr = n;
        }

        if (n > 0) {
            const __m256_u m01 = _mm256_loadu_ps(reinterpret_cast<const float*>(a3));
            const __m256_u m23 = _mm256_loadu_ps(reinterpret_cast<const float*>(a3 + 32));

            const __m256_u M0 = _mm256_permute2f128_ps(m01, m01, 0x00);
            const __m256_u M1 = _mm256_permute2f128_ps(m01, m01, 0x11);
            const __m256_u M2 = _mm256_permute2f128_ps(m23, m23, 0x00);
            const __m256_u M3 = _mm256_permute2f128_ps(m23, m23, 0x11);

            const int64_t offset = static_cast<int64_t>(delta) * 64;
            const float* __restrict src = reinterpret_cast<const float*>(
                *reinterpret_cast<int64_t*>(a1 + 16) + offset);
            float* __restrict dst = reinterpret_cast<float*>(
                *reinterpret_cast<int64_t*>(a1 + 40) + offset);

            int32_t i = 0;
            do {
                __m256_u b0 = _mm256_loadu_ps(src);
                __m256_u b1 = _mm256_loadu_ps(src + 8);

                __m256_u r0 = _mm256_fmadd_ps(
                    _mm256_permute_ps(b0, 0x00), M0,
                    _mm256_fmadd_ps(
                        _mm256_permute_ps(b0, 0x55), M1,
                        _mm256_fmadd_ps(
                            _mm256_permute_ps(b0, 0xAA), M2,
                            _mm256_mul_ps(_mm256_permute_ps(b0, 0xFF), M3))));

                __m256_u r1 = _mm256_fmadd_ps(
                    _mm256_permute_ps(b1, 0x00), M0,
                    _mm256_fmadd_ps(
                        _mm256_permute_ps(b1, 0x55), M1,
                        _mm256_fmadd_ps(
                            _mm256_permute_ps(b1, 0xAA), M2,
                            _mm256_mul_ps(_mm256_permute_ps(b1, 0xFF), M3))));

                _mm256_storeu_ps(dst,     r0);
                _mm256_storeu_ps(dst + 8, r1);

                src += 16;
                dst += 16;
            } while (++i < n);
        }

        if (negate_flag) {
            n = -n;
            *counter_ptr = n;
        }
    }

    return static_cast<uint32_t>(n);
}
std::unique_ptr<PLH::x64Detour> cbp;
uint64_t cbtres = 0ull;
void faster() {

    ProcessAddress();

    void* pd3d11flag = nullptr;
    const char* d3d11byte = "b8 ?? ?? ?? ?? be ?? ?? ?? ?? 0f 45 f0";
    mem::PatternScan(d3d11byte, pd3d11flag);
    if (pd3d11flag != nullptr) {
        const unsigned char arr[] = { 0xB8, 0x21, 0x09, 0x00, 0x00, 0xBE, 0x21, 0x09, 0x00, 0x00 };
        mem::Patch(pd3d11flag, arr, sizeof(arr));
    }

    void* test = nullptr;
    // const char* ptest = "48 89 74 24 ?? 57 48 83 ec ?? 48 8b f2 48 8b f9 48 83 f9 ?? 0f 84 ?? ?? ?? ?? 48 85 d2 0f 84 ?? ?? ?? ?? 48 89 5c 24 ?? 0f b6 1d ?? ?? ?? ?? 84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 85 ff 78 ?? 48 8b 05 ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 48 2b c2 48 c1 f8 ?? 3b f8 7d ?? 48 63 c7 48 c1 e0 ?? 48 03 c2 48 8b 50 ?? 48 39 38 75 ?? 48 3b d6 75 ?? 84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8b 5c 24 ?? b0 ?? 48 8b 74 24 ?? 48 83 c4 ?? 5f c3 84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8b 5c 24 ?? 32 c0 48 8b 74 24 ?? 48 83 c4 ?? 5f c3 48 8b 74 24 ?? 32 c0 48 83 c4 ?? 5f c3 cc cc cc cc cc cc cc cc 40 55 56 57 41 54 41 55 41 56 41 57 48 8d 6c 24 ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 9c 24 ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 45 ?? 49 8b f8 48 8b f1 48 89 4d ?? 48 8b 02 48 89 45";
    const char* ptest2 = "48 89 5c 24 ?? 48 89 6c 24 ?? 48 89 74 24 ?? 41 56 48 83 ec ?? 8b c2";
    mem::PatternScan(ptest2, test);
    if (test != nullptr) {
        cbp = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(test), std::bit_cast<uint64_t>(&sub_140BD0EF0), &cbtres);
        cbp->hook();
    }
    // void* pmemleak6 = nullptr;
    // const char* memleak6byte = "00 00 00 04 c7 05";
    // mem::PatternScan(memleak6byte, pmemleak6);
    // if (pmemleak6 != nullptr) {
    //     mem::Patch(pmemleak6, mem::memleak, sizeof(mem::memleak));
    // }
    // void* pmemleak7 = nullptr;
    // const char* memleak7byte = "00 00 00 04 41 b8";
    // mem::PatternScan(memleak7byte, pmemleak7);
    // if (pmemleak7 != nullptr) {
    //     mem::Patch(pmemleak7, mem::memleak, sizeof(mem::memleak));
    // }
    // // void* pmemleak8 = nullptr;
    // // const char* memleak8byte = "00 40 ?? 00 41 ?? 14";
    // // mem::PatternScan(memleak8byte, pmemleak8);
    // // if (pmemleak8 != nullptr) {
    // //     mem::Patch(pmemleak8, mem::memleak2, sizeof(mem::memleak2));
    // // }

    // // not sure about this
    // void* pmemleak9 = nullptr;
    // const char* memleak9byte = "76 05 48 8B D3";
    // for (uint8_t i = 0; i != 6; i++) {
    //     mem::PatternScan(memleak9byte, pmemleak9);
    //     if (pmemleak9 != nullptr) {
    //         mem::Patch(pmemleak9, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }

    // void* pmemleak10 = nullptr;
    // const char* memleak10byte = "48 0f af 71";
    // mem::PatternScan(memleak10byte, pmemleak10);
    // if (pmemleak10 != nullptr) {
    //     mem::Patch(pmemleak10, mem::nop_5, sizeof(mem::nop_5));
    // }
    // void* pmemleak11 = nullptr;
    // const char* memleak11byte = "76 05 48 8B C6 EB 0B";
    // for (uint8_t i = 0; i != 48; i++) {
    //     mem::PatternScan(memleak11byte, pmemleak11);
    //     if (pmemleak11 != nullptr) {
    //         mem::Patch(pmemleak11, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }
    // void* pmemleak12 = nullptr;
    // const char* memleak12byte = "76 05 48 8B FD EB 0B";
    // for (uint8_t i = 0; i != 47; i++) {
    //     mem::PatternScan(memleak12byte, pmemleak12);
    //     if (pmemleak12 != nullptr) {
    //         mem::Patch(pmemleak12, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }
    // void* pmemleak13 = nullptr;
    // const char* memleak13byte = "76 05 48 8B EB EB 0B";
    // for (uint8_t i = 0; i != 42; i++) {
    //     mem::PatternScan(memleak13byte, pmemleak13);
    //     if (pmemleak13 != nullptr) {
    //         mem::Patch(pmemleak13, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }
    // void* pmemleak14 = nullptr;
    // const char* memleak14byte = "76 05 49 8B C7 EB 0B";
    // for (uint8_t i = 0; i != 34; i++) {
    //     mem::PatternScan(memleak14byte, pmemleak14);
    //     if (pmemleak14 != nullptr) {
    //         mem::Patch(pmemleak14, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }
    // void* pmemleak15 = nullptr;
    // const char* memleak15byte = "76 05 48 8B C7 EB 0B";
    // for (uint8_t i = 0; i != 32; i++) {
    //     mem::PatternScan(memleak15byte, pmemleak15);
    //     if (pmemleak15 != nullptr) {
    //         mem::Patch(pmemleak15, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }
    // void* pmemleak16 = nullptr;
    // const char* memleak16byte = "76 05 48 8B C5 EB 0B";
    // for (uint8_t i = 0; i != 16; i++) {
    //     mem::PatternScan(memleak16byte, pmemleak16);
    //     if (pmemleak16 != nullptr) {
    //         mem::Patch(pmemleak16, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }
    // void* pmemleak17 = nullptr;
    // const char* memleak17byte = "76 05 49 8B D7 EB 0A";
    // for (uint8_t i = 0; i != 16; i++) {
    //     mem::PatternScan(memleak17byte, pmemleak17);
    //     if (pmemleak17 != nullptr) {
    //         mem::Patch(pmemleak17, mem::nop_2, sizeof(mem::nop_2));
    //     }
    // }

    // void* dx11call = nullptr;
    // const char* d3d11callbyte = "0f 9d c0 88 83";
    // mem::PatternScan(d3d11callbyte, dx11call);
    // if (dx11call != nullptr) {
    //     const unsigned char arr[] = { 0x30, 0xC0, 0x90 };
    //     mem::Patch(dx11call, arr, sizeof(arr));
    // }
    // void* dx11call1 = nullptr;
    // const char* d3d11call1byte = "00 ff ff 00 00 48 ?? af";
    // mem::PatternScan(d3d11call1byte, dx11call1);
    // if (dx11call1 != nullptr) {
    //     const unsigned char arr[] = { 0x00, 0x02, 0x00, 0x00 };
    //     mem::Patch(dx11call1, arr, sizeof(arr));
    // }
    // void* dx11call2 = nullptr;
    // const char* d3d11call2byte = "ff ff 00 00 48 8b b0";
    // mem::PatternScan(d3d11call2byte, dx11call2);
    // if (dx11call2 != nullptr) {
    //     const unsigned char arr[] = { 0x00, 0x02, 0x00, 0x00 };
    //     mem::Patch(dx11call2, arr, sizeof(arr));
    // }
    // void* dx11call3 = nullptr;
    // const char* d3d11call3byte = "ff ff 00 00 48 8b 0b";
    // mem::PatternScan(d3d11call3byte, dx11call3);
    // if (dx11call3 != nullptr) {
    //     const unsigned char arr[] = { 0x00, 0x02, 0x00, 0x00 };
    //        mem::Patch(dx11call3, arr, sizeof(arr));
    // }

    void* pgamedbgs = nullptr;
    const char* gamedbgsbyte = "0f 84 ?? ?? ?? ?? 44 8b cd";
    mem::PatternScan(gamedbgsbyte, pgamedbgs);
    if (pgamedbgs != nullptr) {
        mem::Patch(pgamedbgs, mem::jmpfar, sizeof(mem::jmpfar));
    }
    // const char* sig = 
    //     "77 0E 48 8D 04 ?? 48 8B";
    // static constexpr uint8_t nop4[] = { 0x0F, 0x1F, 0x40, 0x00 };
    // static constexpr uint8_t nop1 = 0x90;
    // std::array<uint8_t*, 20> hits{};
    // std::array<uint8_t,  20> orig{};


    // for (int i = 0; i != 20; ++i) {
    //     void* hit = nullptr;
    //     mem::PatternScan(sig, hit);
    //     if (!hit) break;
    //     hits[i] = (uint8_t*)hit;
    //     orig[i] = *hits[i];
    //     mem::Patch(hits[i], &nop1, 1);
    // }

    // for (int i = 0; i != 20; ++i) {
    //     if (!hits[i]) continue;
    //     mem::Patch(hits[i], &orig[i], 1);
    // }

    // for (int i = 0; i != 20; ++i) {
    //     if (!hits[i]) continue;
    //     mem::Patch(hits[i] + 12, nop4, sizeof(nop4));
    // }
    // void* pgamedbgs1 = nullptr;
    // const char* gamedbgsbyte1 = "48 89 5c 24 ?? 48 89 6c 24 ?? 56 57 41 56 48 83 ec ?? 33 ed 49 be";
    // mem::PatternScan(gamedbgsbyte1, pgamedbgs1);
    // if (pgamedbgs1 != nullptr) {
    //     mem::Patch(pgamedbgs1, mem::ret, sizeof(mem::ret));
    // }

    // cause of camera wobbling
    // void* ptestr = nullptr;
    // const char* asd = "00 00 80 01 ?? 41 58";
    // mem::PatternScan(asd, ptestr);
    // if (ptestr != nullptr) {
    //     const unsigned char arr[] = { 0x00, 0x00, 0x70, 0x00 };
    //     mem::Patch(ptestr, arr, sizeof(arr));
    // }

    void* pgpk = nullptr;
    const char* gpkbyte = "48 8d 15 ?? ?? ?? ?? 33 c9 ff 15 ?? ?? ?? ?? 48 89 05 ?? ?? ?? ?? 33 c9";
    mem::PatternScan(gpkbyte, pgpk);
    if (pgpk != nullptr) {
        mem::Patch(pgpk, mem::nop_60, sizeof(mem::nop_60));
    }
    void* pgpk2 = nullptr;
    const char* gpkbyte2 = "83 fa ?? 0f 85 ?? ?? ?? ?? 57 48 81 ec ?? ?? ?? ?? 49 8b f9";
    mem::PatternScan(gpkbyte2, pgpk2);
    if (pgpk2 != nullptr) {
        mem::Patch(pgpk2, mem::ret, sizeof(mem::ret));
    }

    const char* bstrstr_byte = "45 33 FF 66 66 66 0F 1F 84 00 ?? ?? ?? ?? 49 8B BD ?? ?? ?? ?? 49 03 FF 0F 84 ?? ?? ?? ?? 48 8D 55 ?? 48 83 7D ?? ?? 48 0F 47 55 ?? 48 8B CF E8 ?? ?? ?? ?? 48 85 C0 0F 84 ?? ?? ?? ?? BA ?? ?? ?? ?? 48 8B CF E8 ?? ?? ?? ?? 48 85 C0 0F 84";
    const char* bbottom_res = "49 FF C4 49 81 C7 ?? ?? ?? ?? 4C 3B E6 0F 8C";

    mem::PatternScan(bstrstr_byte, ptop_res);
    mem::PatternScan(bbottom_res, pbottom_res);

    if (ptop_res != nullptr && pbottom_res != nullptr) {
        mem::Patch(ptop_res, mem::reslooptop1, sizeof(mem::reslooptop1));
        mem::Patch(pbottom_res, mem::resloopbottom1, sizeof(mem::resloopbottom1));
    }

    void* pHotspot18 = nullptr;
    const char* hotspotbyte18 = "48 63 C7 48 69 F0 3C 01 00 00 49 03 B5 D0 02 00 00 74 35 48 8D 54 24 60 48 83 7D A0 32 48 0F 47 55 98 48 8B CE E8 ?? ?? ?? ?? 48 85 C0 74 19 BA 5C 00 00 00 48 8B C8 E8 ?? ?? ?? ?? 4C 8B F0 48 85 C0 0F 85 EF 00 00 00 FF C7 41 3B FF 7C B1";
    mem::PatternScan(hotspotbyte18, pHotspot18);
    if (pHotspot18) {
        uintptr_t var = std::bit_cast<uintptr_t>(pHotspot18);
        mem::Patch(std::bit_cast<void*>(var), mem::strstrloop, sizeof(mem::strstrloop));
    }
    // classhook::test_hook();
}

// part 1 (done logging)
// on start, optimized patch talk_npc, talk_quest and \xml
// after hitting connect repatch it to just xml to lessen uops

// part 2 (hotspot on start/loading the game) (need to log to confirm list of data)
// optimized patch talk_npc\ and mapdata
//
// __attribute__((naked))
// void DetourAgain() {
//     asm(
//         "mov %%r12, %%rcx     \n\t"
//         "call %P[freefunc]    \n\t"
//         "mov %[jmpcall], %%rcx    \n\t"
//         "jmp *%%rcx      \n\t"
//         ::
//           [freefunc] "i" (free),
//           [jmpcall] "m" (LoadEndCB)
//     );
// }
void* __fastcall sub_140D3E810(__int64 a1, char a2, unsigned int a3, const void* a4, int a5) {
    __int64 v6 = a1 + a3;
    unsigned int v7 = (unsigned int)(16 * a5);
    unsigned int sel = (unsigned int)(a2 & 0x10);
    char *dst      = (char *)(v6 + 5775696 + (sel << 12));
    int  *counter  = (int  *)(a1 + 5906768 + (sel >> 2));
    int mult = (v7 >> 6) & 1;

    const char *src = (const char *)a4;

    __m128i x0 = _mm_loadu_si128((const __m128i *)(src +  0));
    __m128i x1 = _mm_loadu_si128((const __m128i *)(src + 16 * mult));
    __m128i x2 = _mm_loadu_si128((const __m128i *)(src + 32 * mult));
    __m128i x3 = _mm_loadu_si128((const __m128i *)(src + 48 * mult));

    _mm_storeu_si128((__m128i *)(dst +  0), x0);
    _mm_storeu_si128((__m128i *)(dst + 16 * mult), x1);
    _mm_storeu_si128((__m128i *)(dst + 32 * mult), x2);
    _mm_storeu_si128((__m128i *)(dst + 48 * mult), x3);

    *counter += a5;

    return dst;
}

int strcmp_sse2(const char *s0, const char *s1) {
    const __m128i *lp = (const __m128i *)s0;
    const __m128i *rp = (const __m128i *)s1;
    const __m128i all0 = _mm_setzero_si128();

    __m128i l, r;
    unsigned int m;
    size_t i = 0;

    do {
        l = _mm_loadu_si128(lp + i);
        r = _mm_loadu_si128(rp + i);

        unsigned int eq_mask   = _mm_movemask_epi8(_mm_cmpeq_epi8(l, r));
        unsigned int null_mask = _mm_movemask_epi8(_mm_cmpeq_epi8(l, all0));

        m = (~eq_mask | null_mask) & 0xFFFF;

        ++i;
    } while (!m);

    int index = __builtin_ctz(m);
    const unsigned char* p0 = reinterpret_cast<const unsigned char*>(s0) + ((i - 1) * 16);
    const unsigned char* p1 = reinterpret_cast<const unsigned char*>(s1) + ((i - 1) * 16);
    auto val = (int)p0[index] - (int)p1[index];
    return (val > 0) - (val < 0);
}
__int64 __fastcall BoneFind(__int64 a1, const char* a2)
{
    auto* it = reinterpret_cast<uint64_t*>(
        *reinterpret_cast<uint64_t*>(a1 + 520));

    auto* end = reinterpret_cast<uint64_t*>(
        *reinterpret_cast<uint64_t*>(a1 + 528));

    uint32_t index = 0;

    for (; it != end; ++it, ++index)
    {
        const char* boneName =
            reinterpret_cast<const char*>(*it + 8);

        if (strcmp_sse2(a2, boneName) == 0)
            return index;
    }

    return 0xFFFFFFFF;
}
// uint64_t cbID4 = 0ull;
// __attribute__((naked))
// void AsmRAX() {
//     asm volatile(
//         "mov $0x10000000, %%ecx \n"
//         "jmp *%[jmpcb] \n\t"
//     ::
//     [jmpcb] "m" (cbID4)
//     : "memory"
//     );
// }
std::unique_ptr<PLH::x64Detour> bone_ptr;
uint64_t bonecb = 0ull;
// remove this when thread are transferred to proxy.cpp
void MainThread() {
        // shadow::hook();
        hksocket::hook();
        SLP::Hook();
        fmod::hook();
        env::hook();
        // dbg::Hook();
        io::initialize();
        dxport::hook();
        nanfix::hook();
        sf::hook();
        tbypass::hook();
        LimitRam();
        LoadLibraryA("gamesec.dll");
        void* pstutter1 = nullptr;
        const char* stutter1byte = "ff 50 ?? 85 c0 0f 88 ?? ?? ?? ?? 4c 8d 05";
        mem::PatternScan(stutter1byte, pstutter1);
        if (pstutter1 != nullptr) { mem::Patch(std::bit_cast<void*>(pstutter1), mem::nop_11, sizeof(mem::nop_11)); }
        Fast();
        Patches();

        void* fastexit = nullptr;
        const char* fastexitbyte = "48 8b 49 ?? ff 15 ?? ?? ?? ?? 4c 8b 47";
        mem::PatternScan(fastexitbyte, fastexit);
        g_Test10 = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(fastexit), std::bit_cast<uint64_t>(&inlasm::fast_exit), &g_TestCallBack10);
        g_Test10->hook();



        test2 = std::make_unique<PLH::IatHook>(static_cast<std::string>("kernel32.dll"),
                                            static_cast<std::string>("Sleep"),
                                            std::bit_cast<uint64_t>(&HighResSleep),
                                            &test2cb,
                                            L"");
        test2->hook();

        titlehook_ptr = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ptitlescreen), std::bit_cast<uint64_t>(&TitleHook), &titlehookcb);
        titlehook_ptr->hook();

        //e8 ?? ?? ?? ?? 48 85 c0 0f 84 ?? ?? ?? ?? 33 d2 41 b8 ?? ?? ?? ?? 48 8d 4d ?? e8 ?? ?? ?? ?? 48 c7 c0

        // xigncode

        void* pxignparam = nullptr;
        const char* xignparambyte = "48 8b 0d ?? ?? ?? ?? 48 8b 01 48 8b 5c 24 ?? 48 83 c4";
        const char* xignbyte = "48 8b c4 55 41 54 41 55 41 56 41 57 48 8d 68 ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 45 ?? 48 8b f9 48 89 4d";
        mem::PatternScan(xignbyte, pxigncode3);
        mem::PatternScan(xignparambyte, pxignparam);

        xc3 = std::bit_cast<xigncode3>(pxigncode3);
        xignparam1 = std::bit_cast<uint64_t*>(mem::moduleBase + mem::FindRVA(mem::moduleBase, pxignparam, 3, 7));
        std::thread([] {
           if (xc3 != nullptr && xignparam1 != 0ull) { xc3(xignparam1, 0); }
        }).detach();
        // ^ this works

        void* pconnect = nullptr;
        const char* onconnectbyte = "48 8b 57 ?? 48 8b cf 48 83 fa ?? 72 ?? 48 8b 0f 4c 8b 47 ?? 49 83 f8 ?? 0f 85 ?? ?? ?? ?? 48 8b 01 48 3b 05 ?? ?? ?? ?? 0f 85 ?? ?? ?? ?? 0f b7 41 ?? 66 3b 05 ?? ?? ?? ?? 0f 85 ?? ?? ?? ?? 0f b6 41 ?? 3a 05 ?? ?? ?? ?? 0f 85 ?? ?? ?? ?? 48 8b 0d"; // we hook to check if they tried to connect in game
        mem::PatternScan(onconnectbyte, pconnect);
        connecthook_ptr = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(pconnect), std::bit_cast<uint64_t>(&ConnectHook), &onconnectcb);
        connecthook_ptr->hook();

        void* pstutterlog = nullptr;
        const char* pstutterlogbyte = "7e ?? 49 8b f7 48 8b 87";
        mem::PatternScan(pstutterlogbyte, pstutterlog);
        if (pstutterlog != nullptr) { mem::Patch(std::bit_cast<void*>(pstutterlog), mem::jmp, sizeof(mem::jmp)); }

        while(!isconnect) { HighResSleep(1); }

        if (ptop_res != nullptr && pbottom_res != nullptr) {
            mem::Patch(ptop_res, mem::reslooptop2, sizeof(mem::reslooptop2));
            mem::Patch(pbottom_res, mem::resloopbottom2, sizeof(mem::resloopbottom2));
        }

        if (pstutterlog != nullptr) { mem::Patch(std::bit_cast<void*>(pstutterlog), mem::jle, sizeof(mem::jle)); }
        connecthook_ptr->unHook();

        void* tes3t = nullptr;
        const char* testbyte = "40 55 57 48 83 EC ?? 48 8B FA";
        mem::PatternScan(testbyte, tes3t);
        if (tes3t != nullptr) {
            auto sz = mem::MeasureFunctionSize((const uint8_t*)BoneFind);
            mem::Patch(tes3t, (void*)BoneFind, sz);
        }
        guildmark::initialize();
        guildmark::hook();
        // move to late init thread
        if (mem::data.vendor == VENDOR_AMD) {
            mem::nvidia_dll = std::bit_cast<uint64_t>(GetModuleHandleA("nvwgf2umx.dll"));
            mem::amd_dll = std::bit_cast<uint64_t>(GetModuleHandleA("amdxx64.dll"));
            mem::nvidia_dllsz = mem::GetModuleSize(std::bit_cast<HMODULE>(mem::nvidia_dll));
            mem::amd_dllsz = mem::GetModuleSize(std::bit_cast<HMODULE>(mem::amd_dll));
            void* pmemcpyrep = nullptr;
            const char* memcpyrepbyte = "49 81 f8 ?? ?? ?? ?? 76 ?? 49 81 f8";
            if (mem::nvidia_dllsz != 0ull) {
                mem::PatternScan3(memcpyrepbyte, pmemcpyrep, (void*)mem::nvidia_dll, mem::nvidia_dll);
                if (pmemcpyrep != nullptr) {
                    mem::Patch(pmemcpyrep, mem::nop_31, sizeof(mem::nop_31));
                }
            }
            if (mem::amd_dllsz != 0ull) {
                mem::PatternScan3(memcpyrepbyte, pmemcpyrep, (void*)mem::amd_dll, mem::amd_dll);
                if (pmemcpyrep != nullptr) {
                    mem::Patch(pmemcpyrep, mem::nop_31, sizeof(mem::nop_31));
                }
            }
        }

  //    void* readfile = nullptr;
  //    const char* readfilebyte = "48 89 4C 24 ?? 53 48 83 EC ?? 41 8B D9";
     // mem::PatternScan(readfilebyte, readfile);
     // test1 = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(readfile), std::bit_cast<uint64_t>(&readfilesub_140BF5B10), &test1cb);
     // test1->hook();

}
// https://libcpuid.sourceforge.net/doxy/group__libcpuid.html#ga4c0b398deee739a645387c7329a4c289
__attribute__((noinline))
void initcpuid() {
    cpuid_get_raw_data(&mem::raw);
    cpu_identify(&mem::raw, &mem::data);
}
// transfer all calls to proxy instead of dll main
BOOL DllMain(HMODULE hMod, DWORD dwReason, [[maybe_unused]] LPVOID lpReserved) {
    switch (dwReason) {
        case DLL_PROCESS_ATTACH:
            timeBeginPeriod(1);
            SetEvent(CreateEventA(nullptr, TRUE, FALSE, "Local\\netapi32_graz"));
            initcpuid();
            AddVectoredExceptionHandler(1, std::bit_cast<PVECTORED_EXCEPTION_HANDLER>(&CrashLog));
            ourModule = hMod;
            DisableThreadLibraryCalls(hMod);
            Proxy_Attach();
            mem::modulesz = mem::GetModuleSize(std::bit_cast<HMODULE>(mem::moduleBase));
            std::thread([&] {
                WaitForSingleObject(hEvt, INFINITE);
                if (IFn != nullptr) { IFn(); }
            }).detach();
            faster();
            std::thread(MainThread).detach();
            // Sleep(5000);
            // Sleep(INFINITE);
        break;

        case DLL_PROCESS_DETACH:
            Proxy_Detach();
        break;
    }
    return TRUE;
}
