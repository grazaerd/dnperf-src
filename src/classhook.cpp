#include <Windows.h>
#include <cstdint>
#include <mutex>
#include "mem.hpp"
#include "classhook.hpp"
#include <memory>
#include <mutex>
#include <condition_variable>
#include <winnt.h>
#include "polyhook2/Detour/x64Detour.hpp"
#include "threadpool.h"
#include "threadpool2.hpp"

typedef uint64_t _QWORD;

std::unique_ptr<PLH::x64Detour> common_ptr;
std::uint64_t commoncb = 0ull;

void* pmemleak2 = nullptr;
using tst = void(*)();
tst tfn = nullptr;
namespace classhook {
std::uint64_t r8_add;
std::uint64_t rdx_add;
std::mutex mtx;
std::unique_ptr<PLH::x64Detour> g_test;
std::uint64_t g_testcb = 0ULL;
using pfn_texture_process = std::int64_t(__fastcall*)(std::uint64_t, std::uint64_t);
pfn_texture_process texture_process = nullptr;
using pfn_unk = std::int64_t(__fastcall*)(std::uint64_t);
pfn_unk unk = nullptr;

using pfn_unk2 = void(__fastcall*)(__int64);
pfn_unk2 unk2 = nullptr;
// using pfn_unk3 = void(__fastcall*)(__int64, __int64, unsigned __int64*);
// pfn_unk3 unk3 = (pfn_unk3)0x7FF6A035FFC0;

using pfn_unk4 = uint64_t*(__fastcall*)(__int64 a1, signed int a2);
pfn_unk4 unk4 = nullptr;

using pfn_unk5 = void(__fastcall*)(int64_t rcx, int64_t rdx, int64_t r8);
pfn_unk5 unk5 = nullptr;

using pfn_unk6 = void(__fastcall*)(__int64 a1, __int64 a2, uint64_t* a3);
pfn_unk6 unk6 = nullptr;

//RM stutter related
using pfn_unk7 = __int64(__fastcall*)(__int64 a1, __int64 a2, __int64 a3, __int64 a4);
pfn_unk7 unk7 = nullptr;

using pfn_unk7b = void(__fastcall*)(__int64 a1, signed int a2);
pfn_unk7b unk7b = nullptr;

using pfn_unk8 = void(__fastcall*)(__int64 a1, __int64 a2, float a3, __int64 a4);
pfn_unk8 unk8 = nullptr;
using pfn_unk9 = void(__fastcall*)(__int64 a1);
pfn_unk9 unk9 = nullptr;

using pfn_unk10 = void(__fastcall*)(__int64 a1, char a2);
pfn_unk10 unk10 = nullptr;

using pfn_unk11 = void(__fastcall*)(__int64 a1);
pfn_unk11 unk11 = nullptr;

using pfn_unk12 = void(__fastcall*)(__int64* a1, __int64 a2);
pfn_unk12 unk12 = nullptr;

using pfn_unk13 = void(__fastcall*)(unsigned __int64* a1, int64_t a2, float a3);
pfn_unk13 unk13 = nullptr;

using pfn_unk14 = void(__fastcall*)(__int64 a1, __int64 a2);
pfn_unk14 unk14 = nullptr;

using pfn_unk15 = void(__fastcall*)(__int64 a1);
pfn_unk15 unk15 = nullptr;

using pfn_unk16 = void(__fastcall*)(__int64 a1, int a2, __int64 a3, unsigned int a4, unsigned int *a5, unsigned int a6);
pfn_unk16 unk16 = nullptr;

using pfn_unk17 = void(__fastcall*)(__int64 a1, __int128* a2, const char* a3, __int64 a4);
pfn_unk17 unk17 = nullptr;

using pfn_unk18 = void(__fastcall*)(__int64 a1, __int64 a2);
pfn_unk18 unk18 = nullptr;

using pfn_unk19 = void(__fastcall*)(__int64 a1, _QWORD a2, _QWORD a3 , _QWORD a4, _QWORD* a5);
pfn_unk19 unk19 = nullptr;
using pfn_unk20 = char(__fastcall*)(__int64 a1, __int64 a2);
pfn_unk20 unk20 = nullptr;

using pfn_unk21 = void(STDMETHODCALLTYPE*)(__int64 a1, __int64 a2, float a3);
pfn_unk21 unk21 = nullptr;

std::uint64_t var4 = 0ull;
std::uint8_t ts = 0;
std::mutex task_mutex;
bool task = false;
std::condition_variable task_cv;

using pfn_stutter = std::int64_t(__fastcall*)(std::int64_t, std::int64_t, double);
pfn_stutter stut = nullptr;

// int64_t asm_test(std::uint64_t param1, std::uint64_t param2) {
//     (void)pool.enqueue(texture_process, param1, param2);
//     return 1;
// }

// int64_t asm_test2(std::int64_t param1, std::int64_t param2, double param3) {

//     // asm("mov %%rcx, %[m_rcx] \n\t"
//     //     "mov %%rdx, %[m_rdx] \n\t"
//     //     // "mov $1, %%eax \n\t"
//     //     ::
//     //     [m_rcx] "m" (rcx_add),
//     //     [m_rdx] "m" (rdx_add));
//     auto future_result = pool.enqueue(stut, param1, param2, param3);
//     return future_result.get();
//     // asm("mov %[m_result], %%eax \n\t"
//     //     ::
//     //     [m_result] "m" (result));
// }
void asm_test3(__int64 param1) {
    (void)pool.enqueue(unk2, param1);
}

__int64 __fastcall asm_test4(__int64 a1, __int64 a2, __int64 a3, __int64 a4) {
    (void)pool.enqueue(unk7, a1,a2,a3,a4);
    return 1;
}
void __fastcall asm_test4b(__int64 a1, signed int a2) {
    (void)pool.enqueue(unk7b, a1,a2);
}
void asm_test5(__int64 a1, __int64 a2, float a3, __int64 a4) {
    (void)pool.enqueue(unk8, a1, a2, a3, a4);
}

void __fastcall asm_test6(__int64 a1) {
    (void)pool.enqueue(unk9, a1);
}

void __fastcall asm_test7(__int64 a1, char a2) {
    (void)pool.enqueue(unk10, a1, a2);
}

void __fastcall asm_test8(__int64 a1) {
    (void)pool.enqueue(unk11, a1);
}

void __fastcall asm_test9(__int64* a1, __int64 a2) {
    (void)pool.enqueue(unk12, a1, a2);
}

void __fastcall asm_test10(unsigned __int64* a1, int64_t a2, float a3) {
    (void)pool.enqueue(unk13, a1, a2, a3);
}

void __fastcall asm_test11(__int64 a1, __int64 a2) {
    (void)pool.enqueue(unk14, a1, a2);
}

char __fastcall asm_test12(__int64 a1) {
    (void)pool.enqueue(unk15, a1);
    return 1;
}

void __fastcall asm_test13(__int64 a1, int a2, __int64 a3, unsigned int a4, unsigned int *a5, unsigned int a6) {
    (void)pool.enqueue(unk16, a1, a2, a3, a4, a5, a6);
}

void __fastcall asm_test14(__int64 a1, __int128 *a2, const char* a3, __int64 a4) {
    (void)pool.enqueue(unk17, a1, a2, a3, a4);
}

void __fastcall asm_test15(__int64 a1, __int64 a2) {
    tpool2.submit_detached(unk14, a1, a2);
}

char __fastcall asm_test16(__int64 a1, _QWORD a2, _QWORD a3, _QWORD a4, _QWORD* a5) {
    (void)pool.enqueue(unk19, a1, a2, a3, a4, a5);
    return 1;
}

char __fastcall asm_test17(__int64 a1, __int64 a2) {
    (void)pool.enqueue(unk20, a1, a2);
    return 1;
}

void __fastcall asm_test18(__int64 a1) {
    (void)pool.enqueue(unk15, a1);
}

void STDMETHODCALLTYPE asm_test19(__int64 a1, __int64 a2, float a3) {
    (void)pool.enqueue(unk21, a1, a2, a3);
}

std::uint64_t asmvar1 = 0ull;
void func() {
    // asm("leaq %P[asm16](%%rip), %%r14\n\t"
    //     "leaq 8(%%rax), %%r15\n\t"
    //     "movq %%r15, %[unkptr19]\n\t"
    //     "movq %%r14, 8(%%rax)\n\t"
    //     ::
    //     [unkptr19] "m" (unk19),
    //     [asm16] "i" (asm_test16)
    //     );
asm volatile(
    "movq 104(%%rsp), %%r14\n\t"
    "movq 112(%%r14), %%r14\n\t"
    "movq %%r14, %[unkptr19]\n\t"

    "movq 104(%%rsp), %%r14\n\t"
    // "movq 112(%%r14), %%r14\n\t"
    "leaq %P[asm16](%%rip), %%r15\n\t"
    "movq %%r15, 112(%%r14)\n\t"
    :
    : [asm16] "i"(asm_test16),
    [unkptr19] "m" (unk19)
);

        asm("jmp *%[jmpcall]\n\t" :: [jmpcall] "m" (commoncb)
    );
  // call qword ptr [rax + 0x8]
}

static float var[1680];
static std::atomic<int> slot_index{0};

// uint64_t* __fastcall asm_test4(__int64 a1, signed int a2) {
//     // reserve a slot (mod 48 in case of wraparound)
//     int idx = slot_index.fetch_add(1, std::memory_order_relaxed) % 12;
//     float* slot = var + idx * 35; // start of slot
//     uint64_t** out = (uint64_t**)slot;

//     pool.enqueue([=] {
//         *out = unk4(a1, a2);  // store result of unk4 in the slot
//     });

//     return *(uint64_t**)slot; // return slot address (contains pointer later)
// }

// 40 57 48 83 ec ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 5c 24 ?? 48 89 74 24 ?? 48 8b d9 48 8b 51

// e8 ?? ?? ?? ?? e9 ?? ?? ?? ?? 49 c7 c0 // try patch it and notify thread tech

// 4c 8b c3 49 8b d6 48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? e9 // 18 nops

// bool task_ready = false;
// std::uint64_t* rcx = (std::uint64_t*)0x7FF6A0AFD6D0;
// void WorkerThreadLoop() {
//     while (true) {
//         // std::unique_lock<std::mutex> lock(task_mutex);
//         // task_cv.wait(lock, [] { return task_ready; });
//         if (task_ready == true) {
//             if (*rcx != 0 && rdx_add != 0 && r8_add != 0) {
//                 task_ready = false;
//                 unk3(*rcx, rdx_add, (unsigned __int64*)r8_add);
//             }
//         }
//     }
// }
// std::atomic<bool> task_flag{false};
// bool operation_completed = false;
// void Test() {
//     while(true) {
//         std::unique_lock<std::mutex> lk(task_mutex);
//         task_cv.wait(lk, [] { return operation_completed; });
//         unk(*(std::uint64_t*)0x7FF7B2540E20);
//         operation_completed = false;
//     }
// }
// void fun_7ff6773cfd10(int64_t rcx, int64_t rdx, int64_t r8) {
//     pool.enqueue(unk5, rcx, rdx, r8);
// }
// how about find the rbx and r14 before it enters the main function basically early calculation?
// if prevr8 != currentr8 || prevrdx != currentrdx
// calculation immediately to avoid stalls
void DetourHandler() {
    asm(
    "mov %%rbx, %[m_r8] \n\t"
    "mov %%r14, %[m_rdx] \n\t"
    ::
    [m_r8] "m" (r8_add),
    [m_rdx] "m" (rdx_add));

    asm(
        "mov %[jmpcall], %%rcx    \n\t"
        "jmp *%%rcx      \n\t"
        ::
          [jmpcall] "m" (g_testcb)
    );
}


// void thrdtest() {
//     while (true) {

//         unk(*(long long*)0x7FF6780D8060);

//     }
// }
// __attribute__((naked))
// void thrd() {
//     asm(
//         "mov %[rcxadd], %%rcx     \n\t"
//         "call *%[freefunc]    \n\t"
//         "ret \n\t"
//         ::
//           [freefunc] "r" (unk),
//           [rcxadd] "m" (*(uint64_t*)var4)
//         : "rcx"
//     );
// }

// NtReadFile related
// 48 89 5c 24 ?? 57 48 83 ec ?? 48 8b d9 e8 ?? ?? ?? ?? 48 8b 53 ?? 0f b6 f8

void test_hook() {
    // std::uint64_t* address1 = 0ull;
    // std::uint64_t* address2 = 0ull;
    // const char* bgfx_texture_loader = "40 57 41 56 48 83 ec ?? 48 8b fa 4c 8b f1 48 85 d2";
    // mem::PatternScan2(bgfx_texture_loader, address1);
    // texture_process = reinterpret_cast<pfn_texture_process>(address1);
    // mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address1), address2);
    // mem::IatMod(address2, asm_test);
// 48 8b c4 55 56 57 41 54 41 55 41 56 41 57 48 8d a8 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 0f 29 70 ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 85 ?? ?? ?? ?? 4d 8b f8 // try this threadpool
    // transform crasher
    // std::uint64_t* address3 = 0ull;
    // std::uint64_t* address4 = 0ull;
    // const char* stutter = "40 57 48 83 ec ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 5c 24 ?? 48 89 74 24 ?? 48 8b d9 48 8b 51";
    // mem::PatternScan2(stutter, address3);
    // if (address3 != 0ull) {
    //     unk2 = reinterpret_cast<pfn_unk2>(address3);
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address3), address4);
    //     if (address4 != 0ull) {
    //         mem::IatMod(address4, asm_test3);
    //     }
    // }


    // std::uint64_t* address5 = 0ull;
    // std::uint64_t* address6 = 0ull;
    // const char* idk = "48 89 5c 24 ?? 56 57 41 56 48 83 ec ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 44 24 ?? 8b fa";
    // mem::PatternScan2(idk, address5);
    // unk4 = reinterpret_cast<pfn_unk4>(address5);
    // mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address5), address6);
    // mem::IatMod(address6, asm_test4b);

    // void* ptet = nullptr;
    // const char* strfn = "40 55 56 57 41 54 41 55 41 56 41 57 48 8d ac 24 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 9c 24 ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 85 ?? ?? ?? ?? 4d 8b f0 48 8b da";
    // mem::PatternScan(strfn, ptet);
    // unk5 = reinterpret_cast<pfn_unk5>(ptet);
    // std::thread(thrdtest).detach();
    // const char* memleak2byte = "4c 8b c3 49 8b d6 48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? e9";
    // mem::PatternScan(memleak2byte, pmemleak2);
    // if (pmemleak2) {
    //     mem::Patch(std::bit_cast<void*>(pmemleak2), mem::nop_rep_18, sizeof(mem::nop_rep_18));
    // }
    // g_test = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(pmemleak2), std::bit_cast<uint64_t>(&DetourHandler), &g_testcb);
    // g_test->hook();

    // try this again comment as of 9/25/2025
    // const char* memleak2byte = "48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 8b 3d ?? ?? ?? ?? 44 38 67";
    // mem::PatternScan(memleak2byte, pmemleak2);
    // if (pmemleak2) {
    //     mem::Patch(std::bit_cast<void*>(pmemleak2), mem::nop_rep_12, sizeof(mem::nop_rep_12));
    // }
    // unk = reinterpret_cast<pfn_unk>(0x7FF676DEED20);
    // g_test = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(pmemleak2), std::bit_cast<uint64_t>(&thrd), &g_testcb);
    // g_test->hook();

    // Sleep(1000);
    // std::thread(Test).detach();
    // tfn = reinterpret_cast<tst>(pmemleak2);
    // std::thread(thrd).detach();

    // std::uint64_t* address7 = 0ull;
    // std::uint64_t* address8 = 0ull;
    // const char* idk2 = "48 8b c4 55 56 57 41 54 41 55 41 56 41 57 48 8d a8 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 0f 29 70 ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 85 ?? ?? ?? ?? 4d 8b f8";
    // mem::PatternScan2(idk2, address7);
    // unk5 = reinterpret_cast<pfn_unk5>(address7);
    // for (int i = 0; i != 22; i++) {
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address7), address8);
    //     mem::IatMod(address8, fun_7ff6773cfd10);
    // }

    // try to check all crashes area then hook and do nullptr checks
    // this reduces RM stuttering to 25-30ms
    //crashes also on MK buff then while loading hold W and spam right click
    // std::uint64_t* address9 = 0ull;
    // std::uint64_t* address10 = 0ull;
    // const char* stutter3 = "48 89 5c 24 ?? 57 48 83 ec ?? 48 8b d9 e8 ?? ?? ?? ?? 48 8b 53 ?? 0f b6 f8";
    // mem::PatternScan2(stutter3, address9);
    // unk7 = reinterpret_cast<pfn_unk7>(address9);
    // mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address9), address10);
    // mem::IatMod(address10, asm_test4);

    // patch to not crash
    // c7 03 ?? ?? ?? ?? 0f 28 85
    // std::uint64_t* address11 = 0ull;
    // std::uint64_t* address12 = 0ull;
    // const char* stutter4 = "48 63 41 ?? 48 2B C8 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? 48 63 41 ?? 48 2B C8 48 83 E9 ?? E9 ?? ?? ?? ?? 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC";
    // mem::PatternScan2(stutter4, address11);
    // if (address11 != 0ull) {
    //     unk8 = reinterpret_cast<pfn_unk8>(address11);
    //     for (int i = 0; i != 2; i++) {
    //         mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address11), address12);
    //         if (address12 != nullptr) {
    //             mem::IatMod(address12, asm_test5);
    //         }
    //     }
    // }

    // std::uint64_t* address13 = 0ull;
    // const char* stutter5 = "40 53 48 83 EC 20 48 8B 51 30 48 8B D9 48 85 D2 0F 84 A1 00 00 00 48 8B 49 28 E8 ?? ?? ?? ?? 84 C0 0F 84 90 00 00 00 48 8B 53 30 48 85 D2 0F 84 83 00 00 00 48 8B 4B 28 E8 ?? ?? ?? ?? 84 C0 75 08 33 C0 C7 00 FE FE 00 00 4C 8B 43 30 C7 44 24 30 FF FF FF FF";
    // mem::PatternScan2(stutter5, address13);
    // if (address13 != 0ull) {
    //     unk9 = reinterpret_cast<pfn_unk9>(address13);
    //     for (int i = 0; i != 5; i++) {
    //         std::uint64_t* address14 = 0ull;
    //         mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address13), address14);
    //         if (address14 != 0ull) {
    //             mem::IatMod(address14, asm_test6);
    //         }
    //     }
    // }

// 9/27/2025 try this
    //40 56 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 48 8b f1 e8
    //what i've seen rax is 0/1/2

    //Works - merchant/hero tab
    // std::uint64_t* address15 = 0ull;
    // std::uint64_t* address16 = 0ull;
    // const char* stutter6 = "48 89 5c 24 ?? 57 48 83 ec ?? 0f b6 fa 48 8b d9 38 51 ?? 74 ?? e8 ?? ?? ?? ?? 40 84 ff 74 ?? 48 83 3d";
    // mem::PatternScan2(stutter6, address15);
    // if (address15 != 0ull) {
    //     unk10 = reinterpret_cast<pfn_unk10>(address15);
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address15), address16);
    //     if (address16 != 0ull) {
    //         mem::IatMod(address16, asm_test7);
    //     }
    // }

    // TODO add if any pattern is found just do work if not, continue or break?

    // one of stutters
    // n x n = total
    // 1st find x how many that class ref call = 1
    // 2nd find x how many that class ref call = 2
    // std::uint64_t* address17 = 0ull;
    // std::uint64_t* address18 = 0ull;
    // const char* stutter7 = "48 63 41 FC 48 2B C8 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC";
    // mem::PatternScan2(stutter7, address17);
    // unk11 = reinterpret_cast<pfn_unk11>(address17);
    // for (int i = 0; i != 500; i++) {
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address17), address18);
    //     mem::IatMod(address18, asm_test8);
    // }

    //crashes
    // ff 50 ?? 48 8b 03 0f 28 d7 48 8b d5 48 8b cb ff 50 ?? 48 8b 03 0f 28 d7 48 8b d5 48 8b cb ff 50 ?? 48 8b 03
    // also this ^ v same
    //48 8b c4 55 41 54 41 55 41 56 41 57 48 8d 68 ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 0f 29 70 ?? 0f 29 78 ?? 44 0f 29 40 ?? 44 0f 28 c2
    // __int64 __fastcall sub_1401451B0(_QWORD *a1, __int64 a2, float a3)
    // std::uint64_t* address19 = 0ull;
    // std::uint64_t* address20 = 0ull;
    // const char* stutter8 = "48 8b c4 55 41 54 41 55 41 56 41 57 48 8d 68 ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 0f 29 70 ?? 0f 29 78 ?? 44 0f 29 40 ?? 44 0f 28 c2";
    // mem::PatternScan2(stutter8, address19);
    // unk13 = reinterpret_cast<pfn_unk13>(address19);
    // for (int i = 0; i != 74; i++) {
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address19), address20);
    //     mem::IatMod(address20, asm_test10);
    // }

//84 c0 75 ?? 33 c0 c7 00 ?? ?? ?? ?? 48 8b 03 45 33 c0 33 d2 48 8b cb ff 90 ?? ?? ?? ?? 48 85 db 74 ?? 48 8b d3 48 8b cf e8 ?? ?? ?? ?? 84 c0 75 ?? 33 c0 c7 00 ?? ?? ?? ?? 48 8b 03 45 33 c0 48 8b cb 41 8d 50 ?? ff 90 ?? ?? ?? ?? 48 85 db
// 90 90 EB
//     void* popentitle = nullptr;
//     const char* opentitlebyte = "84 c0 75 ?? 33 c0 c7 00 ?? ?? ?? ?? 48 8b 03 45 33 c0 33 d2 48 8b cb ff 90 ?? ?? ?? ?? 48 85 db 74 ?? 48 8b d3 48 8b cf e8 ?? ?? ?? ?? 84 c0 75 ?? 33 c0 c7 00 ?? ?? ?? ?? 48 8b 03 45 33 c0 48 8b cb 41 8d 50 ?? ff 90 ?? ?? ?? ?? 48 85 db";
//     mem::PatternScan(opentitlebyte, popentitle);
//     if (popentitle != nullptr) {
//         mem::Patch(popentitle, mem::nop2_jmp, sizeof(mem::nop2_jmp));
//     }
// // crashing due to this ^ FEFE
    // std::uint64_t* address21 = 0ull;
    // std::uint64_t* address22 = 0ull;
    // const char* stutter9 = "4c 8b dc 57 48 81 ec ?? ?? ?? ?? 41 0f 29 7b";
    // mem::PatternScan2(stutter9, address21);
    // if (address21 != 0ull) {
    //     unk14 = reinterpret_cast<pfn_unk14>(address21);
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address21), address22);
    //     if (address22 != 0ull) {
    //         mem::IatMod(address22, asm_test11);
    //     }
    // }

// find that reduced the stutter to 30ms of RM it was commented

    // std::uint64_t* address23 = 0ull;
    // std::uint64_t* address24 = 0ull;
    // const char* loading1 = "48 8b 49 ?? e9 ?? ?? ?? ?? cc cc cc 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 81 e9";
    // mem::PatternScan2(loading1, address23);
    // unk15 = reinterpret_cast<pfn_unk15>(address23);
    // for (int i = 0; i != 2; i++) {
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address23), address24);
    //     mem::IatMod(address24, asm_test12);
    // }

    // std::uint64_t* address25 = 0ull;
    // std::uint64_t* address26 = 0ull;
    // const char* stutter10 = "48 89 5c 24 ?? 48 89 6c 24 ?? 48 89 74 24 ?? 57 41 56 41 57 48 83 ec ?? 8b ac 24";
    // mem::PatternScan2(stutter10, address25);
    // unk16 = reinterpret_cast<pfn_unk16>(address25);
    // mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address25), address26);
    // mem::IatMod(address26, asm_test13);

    // std::uint64_t* address27 = 0ull;
    // std::uint64_t* address28 = 0ull;
    // const char* stutter11 = "48 89 5c 24 ?? 57 48 83 ec ?? 48 8b 02 48 8b d9 48 89 44 24";
    // mem::PatternScan2(stutter11, address27);
    // unk17 = reinterpret_cast<pfn_unk17>(address27);
    // mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address27), address28);
    // mem::IatMod(address28, asm_test14);

    // 40 53 55 56 57 41 56 41 57 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 4c 8b 35
    // void fun_7ff67948a620(int64_t rcx, int32_t edx, int32_t r8d, int64_t r9)
    std::uint64_t* address29 = 0ull;
    std::uint64_t* address30 = 0ull;
    const char* stutter12 = "48 63 41 ?? 48 2B C8 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC 48 63 41 ?? 48 2B C8 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? 48 63 41 ?? 48 2B C8 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? 48 63 41 ?? 48 2B C8 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC 48 63 41 ?? 48 2B C8 48 81 E9 ?? ?? ?? ?? E9 ?? ?? ?? ?? CC 48 63 41";
    mem::PatternScan2(stutter12, address29);
    if (address29 != 0ull) {
        unk14 = reinterpret_cast<pfn_unk14>(address29);
        for (int i = 0; i != 8; i++) {
            mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address29), address30);
            if (address30 != 0ull) {
                mem::IatMod((std::uint64_t*)address30, asm_test15);
            }
        }
    }

// xigncode heartbeat
// 40 57 48 83 ec ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 5c 24 ?? 48 89 74 24 ?? 49 8b f9 41 8b d8

// detour call by doing
// modifying *rax = function wrapper to threadpool
// function is using Func = void(__fastcall*)(__int64, __int64);
// ff 50 ?? 48 8b 03 0f 28 d7 48 8b d5 48 8b cb ff 50 ?? 48 8b 03 0f 28 d7 48 8b d5 48 8b cb ff 50 ?? 48 8b 03
// 48 8b d5 ff 50 ?? 48 8b 03 // detour need six bytes

    // std::uint64_t* address31 = 0ull;
    // const char* common_byte = "48 8b 44 24 ?? ff 50 ?? ff c3";
    // mem::PatternScan2(common_byte, address31);
    // if (address31 != 0ull) {
    //     common_ptr = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(address31), std::bit_cast<uint64_t>(&func), &commoncb);
    //     common_ptr->hook();
    // }

// 48 8d 05 ?? ?? ?? ?? 48 89 44 39 ?? 48 8b 47 ?? 48 63 48 ?? 8d 91 ?? ?? ?? ?? 89 54 39 ?? c6 87 + 3
// address + 8 then dereference to modify to add 8
    // std::uint64_t* address31 = 0ull;
    // const char* et_objectclass = ("48 8d 05 ?? ?? ?? ?? 48 89 44 39 ?? 48 8b 47 ?? 48 63 48 ?? 8d 91 ?? ?? ?? ?? 89 54 39 ?? c6 87");
    // mem::PatternScan2(et_objectclass, address31);
    // if (address31 != 0ull) {
    //     address31 = std::bit_cast<uint64_t*>(mem::moduleBase + mem::FindRVA(mem::moduleBase, address31, 3, 7));
    //     address31 = address31 + 1;
    //     unk19 = reinterpret_cast<pfn_unk19>(*(uint64_t*)address31);
    //     mem::IatMod(address31, asm_test16);
    // }
    // std::uint64_t* address31 = 0ull;
    // const char* stutter13 = "48 89 5c 24 ?? 57 48 83 ec ?? 48 8b 41 ?? 48 8b da";
    // mem::PatternScan2(stutter13, address31);
    // if (address31 != 0ull) {
    //     unk19 = reinterpret_cast<pfn_unk19>(address31);
    //         std::uint64_t* address32 = 0ull;
    //         mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address31), address32);
    //         if (address32 != 0ull) {
    //             mem::IatMod((std::uint64_t*)0x7FF7E77A8BA0, asm_test16);
    //         }
    // }
    // ^ instead of 0x7ff,  use the below sig hexbyte to string then + 8, because the main class (below sig) + 8
    // 48 63 41 ?? 48 2b c8 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 63 41 ?? 48 2b c8 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc cc
//     .rdata:0000000140F0BFE0 ; class CDnActionBase: CEtActionBase, CDnRenderBase, CDnActionSignalImp, CDnActionBase, CEtActionBase, TSmartPtrSignalImp<CSmartPtr<CEtBillboardEffect>,LinkParticleSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtBillboardEffect>,NormalParticleSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CDnEtcObject>,EtcObjectSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtEffectObject>,LinkFXSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtEffectObject>,TSmartPtrSignalStruct::Default>, TSmartPtrSignalImp<CSmartPtr<CEtAniObject>,ShaderCustomParamValueSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtDecal>,LinkDecalSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtOutlineObject>,TSmartPtrSignalStruct::Default>, TSmartPtrSignalImp<CSmartPtr<CEtSoundChannel>,SoundSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CDnEyeLightTrailObject>,TSmartPtrSignalStruct::Default>, TSmartPtrSignalImp<CSmartPtr<CEtLight>,TSmartPtrSignalStruct::Default>, TSmartPtrSignalImp<CSmartPtr<CEtAniObject>,OtherSelfEffectSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtEf
// .rdata:0000000140F0BFE0                 dq offset ??_R4CDnEtcObject@@6B@ ; const CDnEtcObject::`RTTI Complete Object Locator'
// .rdata:0000000140F0BFE8 ; const CDnEtcObject::`vftable'
// .rdata:0000000140F0BFE8 ??_7CDnEtcObject@@6B@ dq offset sub_1403FE460

// class MATransAction: CDnBaseTransAction, MAMovementInterface, MAActorRenderBase, CDnRenderBase, MAFaceAniBase, MADamageBase, CDnDamageBase, CEtCustomRender, CDnActionSignalImp, CDnActionBase, CEtActionBase, TSmartPtrSignalImp<CSmartPtr<CEtBillboardEffect>,LinkParticleSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtBillboardEffect>,NormalParticleSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CDnEtcObject>,EtcObjectSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtEffectObject>,LinkFXSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtEffectObject>,TSmartPtrSignalStruct::Default>, TSmartPtrSignalImp<CSmartPtr<CEtAniObject>,ShaderCustomParamValueSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtDecal>,LinkDecalSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CEtOutlineObject>,TSmartPtrSignalStruct::Default>, TSmartPtrSignalImp<CSmartPtr<CEtSoundChannel>,SoundSignalStruct>, TSmartPtrSignalImp<CSmartPtr<CDnEyeLightTrailObject>,TSmartPtrSignalStruct::Default>, TSmartPtrSignalImp<CSmartPtr<CEtLight>,TSmartPtrSignalStruct::Default>, T
// .rdata:0000000140F16880                 dq offset ??_R4CDnGiantMonsterActor@@6B@_28 ; const CDnGiantMonsterActor::`RTTI Complete Object Locator'
// .rdata:0000000140F16888 ; const CDnGiantMonsterActor::`vftable'
// .rdata:0000000140F16888 ??_7CDnGiantMonsterActor@@6B@_28 dq offset sub_14048CC1C

    // std::uint64_t* address29 = 0ull;
    // std::uint64_t* address30 = 0ull;
    // const char* stutter12 = "48 89 5c 24 ?? 57 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 48 8b 02";
    // mem::PatternScan2(stutter12, address29);
    // if (address29 != 0ull) {
    //     unk20 = reinterpret_cast<pfn_unk20>(address29);
    //     for (int i = 0; i != 5; i++) {
    //         mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address29), address30);
    //         if (address30 != 0ull) {
    //             mem::IatMod(address30, asm_test17);
    //         }
    //     }
    // }
// 49 c7 c0 ?? ?? ?? ?? 49 ff c0 43 80 3c 04
// need to nop and recreate assembly then test r12,r12 if yes xor rax,rax and ret
    // already found alternative way, check faster() on main.cpp
    // std::uint64_t* address23 = 0ull;
    // std::uint64_t* address24 = 0ull;
    // const char* loading1 = "48 63 41 ?? 48 2b c8 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 63 41 ?? 48 2b c8 48 8b 81 ?? ?? ?? ?? 48 63 40 ?? 48 8d 8c 01 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 63 41 ?? 48 2b c8 48 8b 81 ?? ?? ?? ?? 48 63 40 ?? 48 8d 8c 01 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 63 41 ?? 48 2b c8 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 63 41 ?? 48 2b c8 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 63 41 ?? 48 2b c8 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 63 41 ?? 48 2b c8 48 81 e9 ?? ?? ?? ?? e9 ?? ?? ?? ?? cc 48 81 e9";
    // mem::PatternScan2(loading1, address23);
    // unk15 = reinterpret_cast<pfn_unk15>(address23);
    // for (int i = 0; i != 8; i++) {
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address23), address24);
    //     if (address24 != 0ull) {
    //         mem::IatMod(address24, asm_test12);
    //     }
    // }
// ^^ but its not that good due to sig pattern is complicated
// 48 89 5c 24 ?? 57 48 83 ec ?? 48 8b 81 ?? ?? ?? ?? 48 8b f9 48 63 58 (main funct)
// e8 ?? ?? ?? ?? 3b c3 0f 8c ?? ?? ?? ?? f3 0f 10 8f // 13 nops // patch this to avoid crashing in RM also crashing with velskud transformation

// fmodex
// 48 8b c4 57 41 54 41 55 41 56 41 57 48 81 ec ? ? ? ? 48 c7 44 24 ? ? ? ? ? 48 89 58 ? 48 89 70 ? 48 8b 05 ? ? ? ? 48 33 c4 48 89 84 24 ? ? ? ? 41 0f b6 f9 // x64dbg output is void no param
    // std::uint64_t* address23 = 0ull;
    // std::uint64_t* address24 = 0ull;
    // const char* loading1 = "40 55 56 57 48 81 EC 00 01 00 00 48 C7 44 24 30 FE FF FF FF 48 89 9C 24 38 01 00 00 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 84 24 F0 00 00 00 48 8B F2 48 8B D9 E8 ?? ?? ?? ?? 48 8B 83 B8 0D 00 00 4C 63 40 08 48 8D 8B B8 0D 00 00 49 03 C8 48 8B 01 FF 90 ?? ?? ?? ?? 33 FF 84 C0 75 7A 48 8B 03 33 D2 48 8B CB FF 90 ?? ?? ?? ?? 84 C0 75 68 F3 0F 10 9B 98 32 00 00 0F 57 C9 F3 0F 59 D9 F3 0F 58 9B 9C 32 00 00 F3 0F 10 83 A0 32 00 00 F3 0F 59 C1 F3 0F 58 D8 F3 0F 10 05 ?? ?? ?? ?? 0F 28 D0 F3 0F 5D D3 F3 0F 10 0D ?? ?? ?? ?? F3 0F 5F CA F3 0F 5D C1 E8 ?? ?? ?? ?? 0F 28 C8 F3 0F 59 0D ?? ?? ?? ?? F3 0F 5C 0D ?? ?? ?? ?? F3 0F 11 8B 88 36 00 00 EB 09 89 BB 88 36 00 00 0F 57 C9 F3 0F 10 83 90 36 00 00";
    // mem::PatternScan2(loading1, address23);
    // unk21 = reinterpret_cast<pfn_unk21>(address23);
    // for (int i = 0; i != 5; i++) {
    //     mem::PatternScan2(mem::uint64ToHexByteString((uint64_t)address23), address24);
    //     if (address24 != 0ull) {
    //         mem::IatMod(address24, asm_test19);
    //     }
    // }


// 40 55 41 56 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 4c 8b f1 // void one param

// 40 55 56 57 41 54 41 55 41 56 41 57 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 9c 24 ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 49 8b d8 4c 8b f2 //void (__fastcall*)(__int64 a1, __int64 a2, __int64 a3)

//TitleTask offload it to threadpool to speed up loading?
// 48 8b c4 55 41 54 41 55 41 56 41 57 48 8d 68 ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 0f 29 70 ?? 0f 29 78 ?? 44 0f 29 40 ?? 44 0f 29 48 ?? 48 8b 05

// mainframe init try to offload also
// 40 55 48 81 EC 80 00 00 00 48 8B E9

//48 89 5c 24 ?? 48 89 74 24 ?? 57 48 83 ec ?? 0f 29 74 24 ?? 48 8b f2 0f 28 f2 48 8b f9
// mov rax, 0;
}

}

// 40 57 41 56 48 83 ec ?? 48 8b fa 4c 8b f1 48 85 d2

// IatMod and replace the VMT to get rcx and rdx
// create a function
// threadpool depends on total threads of CPU



// 48 83 e9 ?? e9 ?? ?? ?? ?? cc cc cc cc cc cc cc cc cc cc cc cc cc cc cc 48 89 4c 24 ?? 57 48 83 ec ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 5c 24 ?? 48 8d 3d //0x00007FF76BFCF948 + 0x10
// after getting 7FF76BFCF948
// set it as byte hex, to get the array byte of 8 then pattern scan that. 0x00007FF76BFCF948 -> 48 F9 FC 6B F7 7F 00 00
// #include <iostream>
// #include <cstdint>
// #include <iomanip>

// int main() {
//     uint64_t address = 0x00007FF76BFCF948;

//     uint8_t* bytes = reinterpret_cast<uint8_t*>(&address);

//     for (int i = 0; i < 8; ++i) {
//         std::cout << std::hex << std::uppercase
//                   << std::setw(2) << std::setfill('0')
//                   << static_cast<int>(bytes[i]) << " ";
//     }

//     std::cout << std::endl;
//     return 0;
// }

// ff 50 ?? eb ?? ff 50 ?? 8b f8

// ff 50 10
// get 10 (10 is hex so its 16 in decimal)

// 0x00007FF76BFCF948 + 10 == replace it using IatMod with your function

// asm
// rcx and rdx
// set rax as 1
// after that every update of rcx and rdx + bool ret 1
