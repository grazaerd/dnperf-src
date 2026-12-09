#include <bit>
#include <cstdint>
#include <libcpuid.h>
#include <string>
#include <winscard.h>

#include "mem.hpp"
#include "patches.hpp"
#include "log.hpp"

// Find address
// Patch
// Hook // not needed probably
// Optimize further such as nop cmp/jcc/mov etc // pain to debug

//delay this or else deadlock
void Patches() {

    //safe to nop
    //1st and 2nd jmps
    //3rd jmp
    //5th jmp
    //not safe
    //4th jmp //jnl
    //6th jmp

    // multiple threads
    void* g_dst1 = nullptr;
    const char* byte1 = "e8 ?? ?? ?? ?? 90 84 c0 74 ?? 49 8b 46";
    mem::PatternScan(byte1, g_dst1);
    if (g_dst1 != nullptr) {
        uintptr_t varmain1 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst1));
        // mem::Patch(std::bit_cast<void*>(varmain1 + 0x10), std::string(19, '\x90').c_str(), 19);
        mem::Patch(std::bit_cast<void*>(varmain1 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        // mem::Patch(std::bit_cast<void*>(varmain1 + 0x40), std::string(4, '\x90').c_str(), 4);
        // mem::Patch(std::bit_cast<void*>(varmain1 + 0x6B), mem::nop_5, sizeof(mem::nop_5));
        mem::Patch(std::bit_cast<void*>(varmain1 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain1 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }

    // multiple threads
    void* g_dst2 = nullptr;
    const char* byte2 = "e8 ?? ?? ?? ?? 84 c0 74 ?? 32 d2";
    mem::PatternScan(byte2, g_dst2);
    if (g_dst2 != nullptr) {
        uintptr_t varmain2 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst2));
        // mem::Patch(std::bit_cast<void*>(varmain2 + 0x10), std::string(19, '\x90').c_str(), 19);
        mem::Patch(std::bit_cast<void*>(varmain2 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        // mem::Patch(std::bit_cast<void*>(varmain2 + 0x40), std::string(4, '\x90').c_str(), 4);
        // mem::Patch(std::bit_cast<void*>(varmain2 + 0x6B), mem::nop_5, sizeof(mem::nop_5)); // Crashes on Halfmoon desert
        mem::Patch(std::bit_cast<void*>(varmain2 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain2 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }

    // crashes on end of pvp using x64dbg
    // or we can nop the after the call (upper function) 0xFEFE crashes
    void* g_dst3crash = nullptr;
    const char* byte3crash = "e8 ?? ?? ?? ?? 88 5c 24 ?? e9";
    mem::PatternScan(byte3crash, g_dst3crash);
    if (g_dst3crash != nullptr) {
        uintptr_t varmaincrash3 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst3crash));
        mem::Patch(std::bit_cast<void*>(varmaincrash3 + 0x1A), mem::nop_12, sizeof(mem::nop_12));
    }

    // multiple threads
    void* g_dst3 = nullptr;
    const char* byte3 = "e8 ?? ?? ?? ?? 84 c0 74 ?? 48 8b 03 48 8d 54 24 ?? 48 89 44 24";
    mem::PatternScan(byte3, g_dst3);
    if (g_dst3 != nullptr) {
        uintptr_t varmain3 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst3));
        // mem::Patch(std::bit_cast<void*>(varmain3 + 0x10), std::string(19, '\x90').c_str(), 19);
        mem::Patch(std::bit_cast<void*>(varmain3 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        // mem::Patch(std::bit_cast<void*>(varmain3 + 0x40), std::string(4, '\x90').c_str(), 4);
        // mem::Patch(std::bit_cast<void*>(varmain3 + 0x6B), mem::nop_5, sizeof(mem::nop_5));
        mem::Patch(std::bit_cast<void*>(varmain3 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain3 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }

//15% + 13% enter leave
// skill critical section
// multiple threads ; but its performance issue
    void* g_dst4 = nullptr;
    const char* byte4 = "e8 ?? ?? ?? ?? 83 fe ?? 75 ?? 84 c0";
    mem::PatternScan(byte4, g_dst4);
    if (g_dst4 != nullptr) {
        uintptr_t varmain4 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst4));
        mem::Patch(std::bit_cast<void*>(varmain4 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain4 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain4 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }

    // disable for free camera
    // void* g_dst5 = nullptr;
    // const char* byte5 = "e8 ?? ?? ?? ?? 84 c0 74 ?? 49 8b d5 49 8b cc e8 ?? ?? ?? ?? 84 c0 75 ?? c7 07";
    // mem::PatternScan(byte5, g_dst5);
    // if (g_dst5 != nullptr) {
    //     uintptr_t varmain5 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst5));
    //     // mem::Patch(std::bit_cast<void*>(varmain5 + 0x10), std::string(19, '\x90').c_str(), 19);
    //     mem::Patch(std::bit_cast<void*>(varmain5 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
    //     // mem::Patch(std::bit_cast<void*>(varmain5 + 0x40), std::string(4, '\x90').c_str(), 4);
    //     // mem::Patch(std::bit_cast<void*>(varmain5 + 0x6B), mem::nop_5, sizeof(mem::nop_5));
    //     mem::Patch(std::bit_cast<void*>(varmain5 + 0x75), mem::nop_17, sizeof(mem::nop_17));
    //     mem::Patch(std::bit_cast<void*>(varmain5 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    // }

    // multiple threads
    void* g_dst6 = nullptr;
    const char* byte6 = "e8 ?? ?? ?? ?? 84 c0 75 ?? c7 06 ?? ?? ?? ?? 49 8d 4e";
    mem::PatternScan(byte6, g_dst6);
    if (g_dst6 != nullptr) {
        uintptr_t varmain6 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst6));
        // mem::Patch(std::bit_cast<void*>(varmain6 + 0x10), std::string(19, '\x90').c_str(), 19);
        mem::Patch(std::bit_cast<void*>(varmain6 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        // mem::Patch(std::bit_cast<void*>(varmain6 + 0x40), std::string(4, '\x90').c_str(), 4);
        // mem::Patch(std::bit_cast<void*>(varmain6 + 0x6B), mem::nop_5, sizeof(mem::nop_5));
        mem::Patch(std::bit_cast<void*>(varmain6 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain6 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }

    // no multiple threads ; good ; but pattern is not found but got nopped by other patch
    void* g_dst7 = nullptr;
    // const char* byte7 = "e8 ?? ?? ?? ?? 84 c0 74 ?? 4c 39 74 33 ?? 74 ?? 48 03 9f";
    // mem::PatternScan(byte7, g_dst7);
    // if (g_dst7 != nullptr) {
    //     uintptr_t varmain7 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst7));
    //     // mem::Patch(std::bit_cast<void*>(varmain6 + 0x10), std::string(19, '\x90').c_str(), 19);
    //     mem::Patch(std::bit_cast<void*>(varmain7 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
    //     // mem::Patch(std::bit_cast<void*>(varmain6 + 0x40), std::string(4, '\x90').c_str(), 4);
    //     // mem::Patch(std::bit_cast<void*>(varmain6 + 0x6B), mem::nop_5, sizeof(mem::nop_5));
    //     mem::Patch(std::bit_cast<void*>(varmain7 + 0x75), mem::nop_17, sizeof(mem::nop_17));
    //     mem::Patch(std::bit_cast<void*>(varmain7 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    // }
    //dont ret the main func else it will deform the player mesh
    // crashes with g_dst2
    // no multiple threads ; good
    void* g_dst8 = nullptr;
    const char* byte8 = "40 53 57 41 56 48 83 ec ?? 48 8d 0d";
    mem::PatternScan(byte8, g_dst8);
    if (g_dst8 != nullptr) {
        uintptr_t varmain8 = std::bit_cast<uintptr_t>(g_dst8);
        mem::Patch(std::bit_cast<void*>(varmain8 + 0x86), mem::nop_6, sizeof(mem::nop_6));
        mem::Patch(std::bit_cast<void*>(varmain8 + 0xB5), mem::nop_6, sizeof(mem::nop_6));
        mem::Patch(std::bit_cast<void*>(varmain8 + 0xF0), mem::nop_6, sizeof(mem::nop_6));
        mem::Patch(std::bit_cast<void*>(varmain8 + 0x11F), mem::nop_6, sizeof(mem::nop_6));
    }

    // multiple threads
    void* g_dst9 = nullptr;
    const char* byte9 = "e8 ?? ?? ?? ?? 48 8b 5d ?? 48 85 db 74 ?? 4c 8b 75";
    mem::PatternScan(byte9, g_dst9);
    if (g_dst9 != nullptr) {
        uintptr_t varmain9 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst9));
        mem::Patch(std::bit_cast<void*>(varmain9 + 0x29), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain9 + 0x55), std::string(15, '\x90').c_str(), 15);
        mem::Patch(std::bit_cast<void*>(varmain9 + 0x6F), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain9 + 0xA2), mem::nop_13, sizeof(mem::nop_13));
    }

    // multiple threads
    void* g_dst10 = nullptr;
    const char* byte10 = "41 57 48 83 ec ?? 48 8b 81 ?? ?? ?? ?? 4c 8b f9";
    mem::PatternScan(byte10, g_dst10);
    if (g_dst10 != nullptr) {
        uintptr_t varmain10 = std::bit_cast<uintptr_t>(g_dst10);
        mem::Patch(std::bit_cast<void*>(varmain10 + 0x66), mem::nop_13, sizeof(mem::nop_13));
        mem::Patch(std::bit_cast<void*>(varmain10 + 0x88), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain10 + 0xAC), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain10 + 0xCD), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain10 + 0xFC), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain10 + 0x1A7), mem::nop_6, sizeof(mem::nop_6));
        mem::Patch(std::bit_cast<void*>(varmain10 + 0x1AF), mem::nop_13, sizeof(mem::nop_13));
    }

    // no multiple threads ; good
    void* g_dst11 = nullptr;
    const char* byte11 = "e8 ?? ?? ?? ?? 84 c0 0f 84 ?? ?? ?? ?? 48 03 5f";
    mem::PatternScan(byte11, g_dst11);
    if (g_dst11 != nullptr) {
        uintptr_t varmain11 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst11));
        mem::Patch(std::bit_cast<void*>(varmain11 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain11 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain11 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }

    // no multiple threads ; good
    void* g_dst12 = nullptr;
    const char* byte12 = "48 89 5c 24 ?? 48 89 6c 24 ?? 48 89 74 24 ?? 48 89 7c 24 ?? 41 56 48 83 ec ?? 48 8d 99 ?? ?? ?? ?? 41 0f b7 f8";
    mem::PatternScan(byte12, g_dst12);
    if (g_dst12 != nullptr) {
        uintptr_t varmain12 = std::bit_cast<uintptr_t>(g_dst12);
        mem::Patch(std::bit_cast<void*>(varmain12 + 0x2D), mem::nop_5, sizeof(mem::nop_5));
        mem::Patch(std::bit_cast<void*>(varmain12 + 0x6A), mem::nop_5, sizeof(mem::nop_5));
    }
    // no multiple threads ; good
    void* g_dst13 = nullptr;
    const char* byte13 = "44 89 44 24 ?? 53 55 56 57 41 54 41 55 41 57";
    mem::PatternScan(byte13, g_dst13);
    if (g_dst13 != nullptr) {
        uintptr_t varmain13 = std::bit_cast<uintptr_t>(g_dst13);
        mem::Patch(std::bit_cast<void*>(varmain13 + 0x23), mem::nop_5, sizeof(mem::nop_5));
        mem::Patch(std::bit_cast<void*>(varmain13 + 0x2E8), mem::nop_5, sizeof(mem::nop_5));
    }
    // //crashes title to character screen
    // void* g_dst14 = nullptr;
    // const char* byte14 = "40 53 55 56 57 41 56 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 41 8b e8";
    // mem::PatternScan(byte14, g_dst14);
    // if (g_dst14 != nullptr) {
    //     uintptr_t varmain14 = std::bit_cast<uintptr_t>(g_dst14);
    //     mem::Patch(std::bit_cast<void*>(varmain14 + 0x45), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain14 + 0x177), mem::nop_6, sizeof(mem::nop_6));
    // }
    // no multiple threads ; good
    void* g_dst15 = nullptr;
    const char* byte15 = "48 8b c4 57 41 54 41 55 41 56 41 57 48 83 ec ?? 48 c7 40 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 68 ?? 48 89 70 ?? 44 8b e1";
    mem::PatternScan(byte15, g_dst15);
    if (g_dst15 != nullptr) {
        uintptr_t varmain15 = std::bit_cast<uintptr_t>(g_dst15);
        mem::Patch(std::bit_cast<void*>(varmain15 + 0x39), mem::nop_6, sizeof(mem::nop_6));
        mem::Patch(std::bit_cast<void*>(varmain15 + 0x47), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain15 + 0x6B), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain15 + 0x9A), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain15 + 0xC6), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain15 + 0x118), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain15 + 0x147), mem::nop_18, sizeof(mem::nop_18));
        mem::Patch(std::bit_cast<void*>(varmain15 + 0x1F4), std::string(1, '\xC3').c_str(), 1);
    }
    // multiple threads // tho test mov al 1 ret
    void* g_dst16 = nullptr;
    const char* byte16 = "e8 ?? ?? ?? ?? 84 c0 75 ?? 41 c7 06 ?? ?? ?? ?? 41 8b 9f";
    mem::PatternScan(byte16, g_dst16);
    if (g_dst16 != nullptr) {
        uintptr_t varmain16 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst16));
        mem::Patch(std::bit_cast<void*>(varmain16 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain16 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain16 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }
    // causing crashes on  4/14/2026 patch
    // void* g_dst17 = nullptr;
    // const char* byte17 = "48 8b c4 55 56 57 41 54 41 55 41 56 41 57 48 8d a8 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 58 ?? 0f 29 70 ?? 0f 29 78 ?? 44 0f 29 40 ?? 44 0f 29 48 ?? 44 0f 29 90 ?? ?? ?? ?? 44 0f 29 98 ?? ?? ?? ?? 44 0f 29 a0 ?? ?? ?? ?? 44 0f 29 a8";
    // mem::PatternScan(byte17, g_dst17);
    // if (g_dst17 != nullptr) {
    //     uintptr_t varmain17 = std::bit_cast<uintptr_t>(g_dst17);
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x125), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x259), mem::nop_18, sizeof(mem::nop_18));
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x27D), mem::nop_18, sizeof(mem::nop_18));
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x2F7), mem::nop_18, sizeof(mem::nop_18));
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x32B), mem::nop_18, sizeof(mem::nop_18));
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x739), mem::nop_18, sizeof(mem::nop_18));
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x768), mem::nop_18, sizeof(mem::nop_18));
    //     mem::Patch(std::bit_cast<void*>(varmain17 + 0x84A), mem::nop_6, sizeof(mem::nop_6));
    // }
    // this is fine
    void* g_dst18 = nullptr;
    const char* byte18 = "ff 15 ?? ?? ?? ?? 90 80 bc 24";
    mem::PatternScan(byte18, g_dst18);
    if (g_dst18 != nullptr) {
        uintptr_t varmain18 = std::bit_cast<uintptr_t>(g_dst18);
        mem::Patch(std::bit_cast<void*>(varmain18), mem::nop_6, sizeof(mem::nop_6));
        mem::Patch(std::bit_cast<void*>(varmain18 + 0x164), mem::nop_6, sizeof(mem::nop_6));
    }
    // memset
    void* g_dst19 = nullptr;
    const char* byte19 = "e8 ?? ?? ?? ?? 4c 8b c7 48 8d 4c 24 ?? ba ?? ?? ?? ?? e8 ?? ?? ?? ?? 4c 8d 3d";
    mem::PatternScan(byte19, g_dst19);
    if (g_dst19 != nullptr) {
        uintptr_t varmain19 = std::bit_cast<uintptr_t>(g_dst19);
        mem::Patch(std::bit_cast<void*>(varmain19), mem::nop_5, sizeof(mem::nop_5));
        mem::Patch(std::bit_cast<void*>(varmain19 + 0x2D), mem::nop_5, sizeof(mem::nop_5));
    }
// ui
// ff 15 ?? ?? ?? ?? 90 80 bc 24
//0x164
//memset? ui strings
// e8 ?? ?? ?? ?? 4c 8b c7 48 8d 4c 24 ?? ba ?? ?? ?? ?? e8 ?? ?? ?? ?? 4c 8d 3d
// + 0x2D

// not main thread // to find this: ch1 crowded, then going back and forth TH to warehouse
// uses by two threads so... fk
    // multiple thread using this
    // void* g_dst24 = nullptr;
    // const char* byte24 = "e8 ?? ?? ?? ?? 33 c9 48 8d 05 ?? ?? ?? ?? 48 89 4b";
    // mem::PatternScan(byte24, g_dst24);
    // if (g_dst24 != nullptr) {
    //     uintptr_t varmain24 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst24));
    //     mem::Patch(std::bit_cast<void*>(varmain24 + 0x3C), std::string(27, '\x90').c_str(), 27);
    //     // mem::Patch(std::bit_cast<void*>(varmain24 + 0x3C), "\xF3\x90", 2);
    //     mem::Patch(std::bit_cast<void*>(varmain24 + 0x3C), "\x86\xC0", 2);
    //     mem::Patch(std::bit_cast<void*>(varmain24 + 0x82), std::string(31, '\x90').c_str(), 31);
    //     mem::Patch(std::bit_cast<void*>(varmain24 + 0x1BE), std::string(14, '\x90').c_str(), 14);
    //     mem::Patch(std::bit_cast<void*>(varmain24 + 0x1D3), std::string(9, '\x90').c_str(), 9);
    // }

    // void* g_dst25 = nullptr;
    // const char* byte25 = "48 8b ce ff 15 ?? ?? ?? ?? 90 41 8b 5e";
    // mem::PatternScan(byte25, g_dst25);
    // if (g_dst25 != nullptr) {
    //     uintptr_t varmain25 = std::bit_cast<uintptr_t>(g_dst25);
    //     mem::Patch(std::bit_cast<void*>(varmain25), std::string(9, '\x90').c_str(), 9);
    //     // mem::Patch(std::bit_cast<void*>(varmain25), "\x86\xC0", 2);
    //     mem::Patch(std::bit_cast<void*>(varmain25 + 0x29), std::string(9, '\x90').c_str(), 9);
    //     mem::Patch(std::bit_cast<void*>(varmain25 + 0x10C), std::string(9, '\x90').c_str(), 9);
    //     mem::Patch(std::bit_cast<void*>(varmain25 + 0x116), std::string(9, '\x90').c_str(), 9);
    // }
    // void* g_dst20 = nullptr;
    // const char* byte20 = "48 8b c8 ff 15 ?? ?? ?? ?? 90 33 d2";
    // mem::PatternScan(byte20, g_dst20);
    // if (g_dst20 != nullptr) {
    //     uintptr_t varmain20 = std::bit_cast<uintptr_t>(g_dst20);
    //     mem::Patch(std::bit_cast<void*>(varmain20), std::string(9, '\x90').c_str(), 9);
    //     // mem::Patch(std::bit_cast<void*>(varmain20), "\x86\xC0", 2);
    //     mem::Patch(std::bit_cast<void*>(varmain20 + 0x315), mem::nop_13, sizeof(mem::nop_13));
    // }
    // void* g_dst21 = nullptr;
    // const char* byte21 = "e8 ?? ?? ?? ?? 80 7b ?? ?? 74 ?? 48 8b cb 48 83 c4";
    // mem::PatternScan(byte21, g_dst21);
    // if (g_dst21 != nullptr) {
    //     uintptr_t varmain21 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst21));
    //     mem::Patch(std::bit_cast<void*>(varmain21 + 0x39), std::string(9, '\x90').c_str(), 9);
    //     // mem::Patch(std::bit_cast<void*>(varmain21 + 0x39), "\x86\xC0", 2);
    //     mem::Patch(std::bit_cast<void*>(varmain21 + 0xE3), std::string(9, '\x90').c_str(), 9);
    // }

    // march 16 2025 this might crashing idk
    // this one is fine but need to test it a lot
    // multiple thread 4/28/2026
    void* g_dst22 = nullptr;
    const char* byte22 = "48 8d 8e ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 8b 8e ?? ?? ?? ?? 0f b7 81";
    mem::PatternScan(byte22, g_dst22);
    if (g_dst22 != nullptr) {
        uintptr_t varmain22 = std::bit_cast<uintptr_t>(g_dst22);
        mem::Patch(std::bit_cast<void*>(varmain22), mem::nop_12, sizeof(mem::nop_12));
        // mem::Patch(std::bit_cast<void*>(varmain22), "\x86\xC0", 2);
        mem::Patch(std::bit_cast<void*>(varmain22 + 0xF7), mem::nop_12, sizeof(mem::nop_12));
    }
    // v testing for data race disable it after
    //crashes
    // void* g_dst23 = nullptr;
    // const char* byte23 = "e8 ?? ?? ?? ?? 48 8b 45 ?? 4c 8d 7d";
    // mem::PatternScan(byte23, g_dst23);
    // if (g_dst23 != nullptr) {
    //     uintptr_t varmain23 = std::bit_cast<uintptr_t>(g_dst23);
    //     mem::Patch(std::bit_cast<void*>(varmain23), mem::nop_5, sizeof(mem::nop_5));
    //     mem::Patch(std::bit_cast<void*>(varmain23 + 0x387), mem::nop_5, sizeof(mem::nop_5));
    // }

    // void* g_dst26 = nullptr;
    // const char* byte26 = "48 89 5c 24 ?? 57 48 83 ec ?? 48 8b f9 48 8d 0d";
    // mem::PatternScan(byte26, g_dst26);
    // if (g_dst26 != nullptr) {
    //     uintptr_t varmain26 = std::bit_cast<uintptr_t>(g_dst26);
    //     mem::Patch(std::bit_cast<void*>(varmain26 + 0x14), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain26 + 0x101), mem::nop_6, sizeof(mem::nop_6));
    // }

    // void* g_dst26 = nullptr;
    // const char* byte26 = "ff 15 ?? ?? ?? ?? 90 48 85 db 0f 84 ?? ?? ?? ?? 48 c7 44 24";
    // mem::PatternScan(byte26, g_dst26);
    // if (g_dst26 != nullptr) {
    //     uintptr_t varmain26 = std::bit_cast<uintptr_t>(g_dst26);
    //     mem::Patch(std::bit_cast<void*>(varmain26), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain26 + 0x229), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst27 = nullptr;
    // const char* byte27 = "ff 15 ?? ?? ?? ?? 90 41 8b 5e";
    // mem::PatternScan(byte27, g_dst27);
    // if (g_dst27 != nullptr) {
    //     uintptr_t varmain27 = std::bit_cast<uintptr_t>(g_dst27);
    //     mem::Patch(std::bit_cast<void*>(varmain27), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain27 + 0x29), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain27 + 0x10C), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain27 + 0x116), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst28 = nullptr;
    // const char* byte28 = "ff 15 ?? ?? ?? ?? 83 7f ?? ?? 0f 85";
    // mem::PatternScan(byte28, g_dst28);
    // if (g_dst28 != nullptr) {
    //     uintptr_t varmain28 = std::bit_cast<uintptr_t>(g_dst28);
    //     mem::Patch(std::bit_cast<void*>(varmain28), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain28 + 0xED), mem::nop_6, sizeof(mem::nop_6));
    // }
    // ^ testing for data race disable it after
    // void* g_dst29 = nullptr;
    // const char* byte29 = "e8 ?? ?? ?? ?? 33 c9 48 8d 05 ?? ?? ?? ?? 48 89 4b";
    // mem::PatternScan(byte29, g_dst29);
    // if (g_dst29 != nullptr) {
    //     uintptr_t varmain29 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst29));
    //     mem::Patch(std::bit_cast<void*>(varmain29 + 0x50), mem::nop_6, sizeof(mem::nop_6));
    //     // mem::Patch(std::bit_cast<void*>(varmain29 + 0x9B), mem::nop_6, sizeof(mem::nop_6));
    //     // mem::Patch(std::bit_cast<void*>(varmain29 + 0x1C6), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain29 + 0x1D6), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst30 = nullptr;
    // const char* byte30 = "ff 15 ?? ?? ?? ?? 90 33 d2 41 b8 ?? ?? ?? ?? 48 8d 4d";
    // mem::PatternScan(byte30, g_dst30);
    // if (g_dst30 != nullptr) {
    //     uintptr_t varmain30 = std::bit_cast<uintptr_t>(g_dst30);
    //     mem::Patch(std::bit_cast<void*>(varmain30), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain30 + 0x319), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst31 = nullptr;
    // const char* byte31 = "ff 15 ?? ?? ?? ?? 90 4c 8d b7";
    // mem::PatternScan(byte31, g_dst31);
    // if (g_dst31 != nullptr) {
    //     uintptr_t varmain31 = std::bit_cast<uintptr_t>(g_dst31);
    //     mem::Patch(std::bit_cast<void*>(varmain31), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain31 + 0x3A), mem::nop_6, sizeof(mem::nop_6));
    // }

// single thread I think
// ff 15 ?? ?? ?? ?? 90 4c 8d b7
// 0x0 6
// 0x3A 6
    // to be added

// ff 15 ?? ?? ?? ?? 90 c7 84 24

// ff 15 ?? ?? ?? ?? 90 33 c0 48 89 85

// ff 15 ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 63 0c b0 48 c1 e1 ?? 48 03 0d ?? ?? ?? ?? 48 8b 29 48 8b 59 ?? 40 84 ff 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 85 db 74

// add now vvvvvvv
// march 2025 this crashes
//crashes
    // void* g_dst32 = nullptr;
    // const char* byte32 = "ff 15 ?? ?? ?? ?? 90 41 8b fc 48 8b 05 ?? ?? ?? ?? 4c 8b 05 ?? ?? ?? ?? 49 2b c0 48 c1 f8 ?? 48 85 c0 74 ?? 66 0f 1f 84 00";
    // mem::PatternScan(byte32, g_dst32);
    // if (g_dst32 != nullptr) {
    //     uintptr_t varmain32 = std::bit_cast<uintptr_t>(g_dst32);
    //     mem::Patch(std::bit_cast<void*>(varmain32), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain32 + 0x8C), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain32 + 0x47C), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain32 + 0x4B2), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain32 + 0x538), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst33 = nullptr;
    // const char* byte33 = "ff 15 ?? ?? ?? ?? 90 41 8b fc 48 8b 05 ?? ?? ?? ?? 4c 8b 05 ?? ?? ?? ?? 49 2b c0 48 c1 f8 ?? 48 85 c0 74 ?? 66 0f 1f 84 00";
    // mem::PatternScan(byte33, g_dst33);
    // if (g_dst33 != nullptr) {
    //     uintptr_t varmain33 = std::bit_cast<uintptr_t>(g_dst33);
    //     mem::Patch(std::bit_cast<void*>(varmain33), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0x22), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0x46), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0x74), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0xAD), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0x10D), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0x164), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0x241), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain33 + 0x2FC), mem::nop_6, sizeof(mem::nop_6));
    // }

// currently crashing vvv march 16 2025
    // void* g_dst34 = nullptr;
    // const char* byte34 = "ff 15 ?? ?? ?? ?? 4c 8b 05 ?? ?? ?? ?? 48 8d 0d";
    // mem::PatternScan(byte34, g_dst34);
    // if (g_dst34 != nullptr) {
    //     uintptr_t varmain34 = std::bit_cast<uintptr_t>(g_dst34);
    //     mem::Patch(std::bit_cast<void*>(varmain34), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain34 + 0x67), mem::nop3_ret, sizeof(mem::nop3_ret));
    // }
    // void* g_dst35 = nullptr;
    // const char* byte35 = "74 ?? 48 8b cf ff 15 ?? ?? ?? ?? 90 48 85 db";
    // mem::PatternScan(byte35, g_dst35);
    // if (g_dst35 != nullptr) {
    //     uintptr_t varmain35 = std::bit_cast<uintptr_t>(g_dst35);
    //     mem::Patch(std::bit_cast<void*>(varmain35), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain35 + 0x229), mem::jmp, sizeof(mem::jmp));
    // }

    // void* g_dst36 = nullptr;
    // const char* byte36 = "48 8b c4 57 41 54 41 55 41 56 41 57 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 68 ?? 48 89 70 ?? 0f 29 70 ?? 0f 29 78 ?? 4c 8b ea";
    // mem::PatternScan(byte36, g_dst36);
    // if (g_dst36 != nullptr) {
    //     uintptr_t varmain36 = std::bit_cast<uintptr_t>(g_dst36);
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x49), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x6E), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x92), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0xBB), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0xF4), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x2AC), mem::ret, sizeof(mem::ret));
    // }
    // void* g_dst37 = nullptr;
    // const char* byte37 = "48 8b c4 48 89 48 ?? 57 41 54 41 55 41 56 41 57 48 81 ec ?? ?? ?? ?? 48 c7 44 24";
    // mem::PatternScan(byte37, g_dst37);
    // if (g_dst37 != nullptr) {
    //     uintptr_t varmain37 = std::bit_cast<uintptr_t>(g_dst37);
    //     mem::Patch(std::bit_cast<void*>(varmain37 + 0x66), mem::nop_8, sizeof(mem::nop_8));
    //     mem::Patch(std::bit_cast<void*>(varmain37 + 0x82), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(varmain37 + 0x5E1), mem::nop_8, sizeof(mem::nop_8));
    //     mem::Patch(std::bit_cast<void*>(varmain37 + 0x60D), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst38 = nullptr;
    // const char* byte38 = "ff 15 ?? ?? ?? ?? 90 48 8b 0d ?? ?? ?? ?? 48 8b 01 44 89 7c 24 ?? f3 0f 10 05 ?? ?? ?? ?? f3 0f 11 44 24 ?? c7 44 24";
    // mem::PatternScan(byte38, g_dst38);
    // if (g_dst38 != nullptr) {
    //     uintptr_t varmain38 = std::bit_cast<uintptr_t>(g_dst38);
    //     mem::Patch(std::bit_cast<void*>(varmain38), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(varmain38 + 0x3E), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain38 + 0x67), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain38 + 0xC4), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst39 = nullptr;
    // const char* byte39 = "74 ?? ff 15 ?? ?? ?? ?? 48 8d b3";
    // mem::PatternScan(byte39, g_dst39);
    // if (g_dst39 != nullptr) {
    //     uintptr_t varmain39 = std::bit_cast<uintptr_t>(g_dst39);
    //     mem::Patch(std::bit_cast<void*>(varmain39), mem::nop_8, sizeof(mem::nop_8));
    //     mem::Patch(std::bit_cast<void*>(varmain39 + 0xE7), mem::nop_8, sizeof(mem::nop_8));
    // }
// currently crashing ^^^ march 16 2025

// multiple thread
    // void* g_dst40 = nullptr;
    // const char* byte40 = "48 8b c4 41 54 41 56 41 57 48 83 ec ?? 48 c7 40 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 68 ?? 48 89 70 ?? 48 89 78 ?? 4c 8d 25";
    // mem::PatternScan(byte40, g_dst40);
    // if (g_dst40 != nullptr) {
    //     uintptr_t varmain40 = std::bit_cast<uintptr_t>(g_dst40);
    //     mem::Patch(std::bit_cast<void*>(varmain40 + 0x37), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(varmain40 + 0x48), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain40 + 0x6C), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain40 + 0x9A), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain40 + 0xC9), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain40 + 0x17B), mem::ret, sizeof(mem::ret));
    // }
    // void* g_dst40crash = nullptr;
    // const char* byte40crash = "84 c0 75 ?? 41 c7 07 ?? ?? ?? ?? 44 39 bb ?? ?? ?? ?? 74";
    // mem::PatternScan(byte40crash, g_dst40crash);
    // if (g_dst40crash != nullptr) {
    //     uintptr_t varmain40crash = std::bit_cast<uintptr_t>(g_dst40crash);
    //     mem::Patch(std::bit_cast<void*>(varmain40crash), mem::nop_11, sizeof(mem::nop_11));
    // }
// fmodex
    // void* g_dst41 = nullptr;
    // const char* byte41 = "ff 15 ?? ?? ?? ?? 48 8b 4f ?? 48 8d 54 24 ?? 45 33 c0";
    // mem::PatternScan(byte41, g_dst41);
    // if (g_dst41 != nullptr) {
    //     uintptr_t varmain41 = std::bit_cast<uintptr_t>(g_dst41);
    //     mem::Patch(std::bit_cast<void*>(varmain41), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain41 + 0x1F), mem::nop_6, sizeof(mem::nop_6));
    // }
    // check using x64dbg tid() != 388C
// multiple thread // find this it got nopped this is multiple thread
    // void* g_dst42 = nullptr;
    // const char* byte42 = "ff 15 ?? ?? ?? ?? 4c 8b 45 ?? 48 8b 4d";
    // mem::PatternScan(byte42, g_dst42);
    // if (g_dst42 != nullptr) {
    //     uintptr_t varmain42 = std::bit_cast<uintptr_t>(g_dst42);
    //     mem::Patch(std::bit_cast<void*>(varmain42), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain42 + 0x75F), mem::nop_7, sizeof(mem::nop_7));
    // }
    // void* g_dst43 = nullptr;
    // const char* byte43 = "e8 ?? ?? ?? ?? 44 8b 54 24 ?? 84 c0";
    // mem::PatternScan(byte43, g_dst43);
    // if (g_dst43 != nullptr) {
    //     uintptr_t varmain43 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst43));
    //     mem::Patch(std::bit_cast<void*>(varmain43 + 0x3A), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain43 + 0x80), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain43 + 0xA3), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst44 = nullptr;
    // const char* byte44 = "ff 15 ?? ?? ?? ?? 90 48 8b 73";
    // mem::PatternScan(byte44, g_dst44);
    // if (g_dst44 != nullptr) {
    //     uintptr_t varmain44 = std::bit_cast<uintptr_t>(g_dst44);
    //     mem::Patch(std::bit_cast<void*>(varmain44), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(varmain44 + 0x61), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst45 = nullptr;
    // const char* byte45 = "ff 15 ?? ?? ?? ?? 90 45 33 ff 4c 89 7c 24";
    // mem::PatternScan(byte45, g_dst45);
    // if (g_dst45 != nullptr) {
    //     uintptr_t varmain45 = std::bit_cast<uintptr_t>(g_dst45);
    //     mem::Patch(std::bit_cast<void*>(varmain45), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0x2B), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0x4F), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0x7D), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0xB6), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0x116), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0x16D), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0x24A), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain45 + 0x2FC), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst46 = nullptr;
    // const char* byte46 = "e8 ?? ?? ?? ?? 0f b6 c8 84 db";
    // mem::PatternScan(byte46, g_dst46);
    // if (g_dst46 != nullptr) {
    //     uintptr_t varmain46 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst46));
    //     mem::Patch(std::bit_cast<void*>(varmain46 + 0x3A), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain46 + 0x80), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain46 + 0xA3), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst47 = nullptr;
    // const char* byte47 = "e8 ?? ?? ?? ?? 80 7b ?? ?? 74 ?? 48 8b cb 48 83 c4";
    // mem::PatternScan(byte47, g_dst47);
    // if (g_dst47 != nullptr) {
    //     uintptr_t varmain47 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst47));
    //     mem::Patch(std::bit_cast<void*>(varmain47 + 0x3C), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(varmain47 + 0xE6), mem::nop_6, sizeof(mem::nop_6));
    // }
// fmodex
    // void* g_dst48 = nullptr;
    // const char* byte48 = "74 ?? 48 8b c8 ff 15 ?? ?? ?? ?? 48 8b 54 24";
    // mem::PatternScan(byte48, g_dst48);
    // if (g_dst48 != nullptr) {
    //     uintptr_t varmain48 = std::bit_cast<uintptr_t>(g_dst48);
    //     mem::Patch(std::bit_cast<void*>(varmain48), mem::jmp, sizeof(mem::jmp));
    //     mem::Patch(std::bit_cast<void*>(varmain48 + 0x48A), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(varmain48 + 0x4C1), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(varmain48 + 0x4D8), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(varmain48 + 0x53F), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(varmain48 + 0x571), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(varmain48 + 0x6DD), mem::jmp, sizeof(mem::jmp));
    // }
// multiple thread?
    // void* g_dst49 = nullptr;
    // const char* byte49 = "45 84 ed 74 ?? 49 8b cc ff 15 ?? ?? ?? ?? 90";
    // mem::PatternScan(byte49, g_dst49);
    // if (g_dst49 != nullptr) {
    //     uintptr_t varmain49 = std::bit_cast<uintptr_t>(g_dst49);
    //     mem::Patch(std::bit_cast<void*>(varmain49), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain49 + 0x192), mem::nop_15, sizeof(mem::nop_15));
    // }
    // void* g_dst50 = nullptr;
    // const char* byte50 = "ff 15 ?? ?? ?? ?? 90 48 8b 93 ?? ?? ?? ?? 48 85 d2 0f 84";
    // mem::PatternScan(byte50, g_dst50);
    // if (g_dst50 != nullptr) {
    //     uintptr_t varmain50 = std::bit_cast<uintptr_t>(g_dst50);
    //     mem::Patch(std::bit_cast<void*>(varmain50), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(varmain50 + 0x865), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* g_dst51 = nullptr;
    // const char* byte51 = "84 c9 74 ?? 48 8b ca ff 15 ?? ?? ?? ?? 90 4c 89 bc 24";
    // mem::PatternScan(byte51, g_dst51);
    // if (g_dst51 != nullptr) {
    //     uintptr_t varmain51 = std::bit_cast<uintptr_t>(g_dst51);
    //     mem::Patch(std::bit_cast<void*>(varmain51), mem::nop_14, sizeof(mem::nop_14));
    //     mem::Patch(std::bit_cast<void*>(varmain51 + 0x277), mem::nop_13, sizeof(mem::nop_13));
    // }
    // void* g_dst52 = nullptr;
    // const char* byte52 = "ff 15 ?? ?? ?? ?? c6 43 ?? ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 49 8b d5";
    // mem::PatternScan(byte52, g_dst52);
    // if (g_dst52 != nullptr) {
    //     uintptr_t varmain52 = std::bit_cast<uintptr_t>(g_dst52);
    //     mem::Patch(std::bit_cast<void*>(varmain52), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain52 + 0x11), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain52 + 0x93), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain52 + 0xA4), mem::nop_6, sizeof(mem::nop_6));
    // }

    // no multiple threads
    // one of big stalls in game fmodex
    void* g_dst53 = nullptr;
    const char* byte53 = "74 ?? 49 8b ce ff 15 ?? ?? ?? ?? 90 c6 43";
    mem::PatternScan(byte53, g_dst53);
    if (g_dst53 != nullptr) {
        uintptr_t varmain53 = std::bit_cast<uintptr_t>(g_dst53);
        mem::Patch(std::bit_cast<void*>(varmain53), mem::jmp, sizeof(mem::jmp));
        mem::Patch(std::bit_cast<void*>(varmain53 + 0x28), mem::nop_13, sizeof(mem::nop_13));
        mem::Patch(std::bit_cast<void*>(varmain53 + 0x3F), mem::nop_13, sizeof(mem::nop_13));
        mem::Patch(std::bit_cast<void*>(varmain53 + 0xC9), mem::nop_13, sizeof(mem::nop_13));
        mem::Patch(std::bit_cast<void*>(varmain53 + 0xFA), mem::nop_13, sizeof(mem::nop_13));
        mem::Patch(std::bit_cast<void*>(varmain53 + 0x194), mem::jmp, sizeof(mem::jmp));
    }

    // multiple threads
    void* g_dst54 = nullptr;
    const char* byte54 = "84 c9 74 ?? 48 8b ca ff 15 ?? ?? ?? ?? 90 48 89 75";
    mem::PatternScan(byte54, g_dst54);
    if (g_dst54 != nullptr) {
        uintptr_t varmain54 = std::bit_cast<uintptr_t>(g_dst54);
        mem::Patch(std::bit_cast<void*>(varmain54), mem::nop_14, sizeof(mem::nop_14));
        mem::Patch(std::bit_cast<void*>(varmain54 + 0xAA5), mem::nop_18, sizeof(mem::nop_18));
    }

    // multiple threads
    void* g_dst55 = nullptr;
    const char* byte55 = "45 84 ff 74 ?? 49 8b cc ff 15 ?? ?? ?? ?? 45 33 c9";
    mem::PatternScan(byte55, g_dst55);
    if (g_dst55 != nullptr) {
        uintptr_t varmain55 = std::bit_cast<uintptr_t>(g_dst55);
        mem::Patch(std::bit_cast<void*>(varmain55), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain55 + 0x1CE), mem::nop_14, sizeof(mem::nop_14));
    }

    // multiple threads
    void* g_dst56 = nullptr;
    const char* byte56 = "40 84 f6 74 ?? 48 8b cb ff 15 ?? ?? ?? ?? 4c 8b 45";
    mem::PatternScan(byte56, g_dst56);
    if (g_dst56 != nullptr) {
        uintptr_t varmain56 = std::bit_cast<uintptr_t>(g_dst56);
        mem::Patch(std::bit_cast<void*>(varmain56), mem::nop_14, sizeof(mem::nop_14));
        mem::Patch(std::bit_cast<void*>(varmain56 + 0x7F4), mem::nop_rep_16, sizeof(mem::nop_rep_16));
    }

    // multiple threads
    void* g_dst57 = nullptr;
    const char* byte57 = "45 84 ed 74 ?? 49 8b cc ff 15 ?? ?? ?? ?? 90";
    mem::PatternScan(byte57, g_dst57);
    if (g_dst57 != nullptr) {
        uintptr_t varmain57 = std::bit_cast<uintptr_t>(g_dst57);
        mem::Patch(std::bit_cast<void*>(varmain57), mem::nop_15, sizeof(mem::nop_15));
        mem::Patch(std::bit_cast<void*>(varmain57 + 0x192), mem::nop_15, sizeof(mem::nop_15));
    }

    // multiple threads
    void* g_dst58 = nullptr;
    const char* byte58 = "40 84 f6 74 ?? 49 8b cf ff 15 ?? ?? ?? ?? 90";
    mem::PatternScan(byte58, g_dst58);
    if (g_dst58 != nullptr) {
        uintptr_t varmain58 = std::bit_cast<uintptr_t>(g_dst58);
        mem::Patch(std::bit_cast<void*>(varmain58), mem::nop_15, sizeof(mem::nop_15));
        mem::Patch(std::bit_cast<void*>(varmain58 + 0x40E), mem::nop_14, sizeof(mem::nop_14));
    }

    // multiple threads
    void* g_dst59 = nullptr;
    const char* byte59 = "45 84 f6 74 ?? 48 8b ce ff 15 ?? ?? ?? ?? 90 48 c7 c3";
    mem::PatternScan(byte59, g_dst59);
    if (g_dst59 != nullptr) {
        uintptr_t varmain59 = std::bit_cast<uintptr_t>(g_dst59);
        mem::Patch(std::bit_cast<void*>(varmain59), mem::nop_15, sizeof(mem::nop_15));
        mem::Patch(std::bit_cast<void*>(varmain59 + 0x3D), mem::nop_14, sizeof(mem::nop_14));
    }

    // multiple threads
    void* g_dst60 = nullptr;
    const char* byte60 = "84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 85 ff 78 ?? 48 8b 05 ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 48 2b c2 48 c1 f8 ?? 3b f8 7d ?? 48 63 c7 48 c1 e0 ?? 48 03 c2 48 8b 50 ?? 48 39 38 75 ?? 48 3b d6 75 ?? 84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8b 5c 24 ?? b0 ?? 48 8b 74 24 ?? 48 83 c4 ?? 5f c3 84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8b 5c 24 ?? 32 c0 48 8b 74 24 ?? 48 83 c4 ?? 5f c3 48 8b 74 24 ?? 32 c0 48 83 c4 ?? 5f c3 cc cc cc cc cc cc cc cc 8b 81 ?? ?? ?? ?? c3 cc cc cc cc cc cc cc cc cc 4c 8b dc";
    mem::PatternScan(byte60, g_dst60);
    if (g_dst60 != nullptr) {
        uintptr_t varmain60 = std::bit_cast<uintptr_t>(g_dst60);
        mem::Patch(std::bit_cast<void*>(varmain60), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain60 + 0x46), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain60 + 0x69), mem::nop_17, sizeof(mem::nop_17));
    }

    // multiple threads
    void* g_dst61 = nullptr;
    const char* byte61 = "45 84 e4 74 ?? 48 8b cf ff 15 ?? ?? ?? ?? 90 48 85 db";
    mem::PatternScan(byte61, g_dst61);
    if (g_dst61 != nullptr) {
        uintptr_t varmain61 = std::bit_cast<uintptr_t>(g_dst61);
        mem::Patch(std::bit_cast<void*>(varmain61), mem::nop_15, sizeof(mem::nop_15));
        mem::Patch(std::bit_cast<void*>(varmain61 + 0x229), mem::nop_14, sizeof(mem::nop_14));
    }

    // multiple threads ; duplicate patch
    void* g_dst62 = nullptr;
    const char* byte62 = "e8 ?? ?? ?? ?? 44 8b 5c 24 ?? 49 b9";
    mem::PatternScan(byte62, g_dst62);
    if (g_dst62 != nullptr) {
        uintptr_t varmain62 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst62));
        mem::Patch(std::bit_cast<void*>(varmain62 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain62 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain62 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }
    //crashes
    // void* g_dst63 = nullptr;
    // const char* byte63 = "e8 ?? ?? ?? ?? 48 8b 45 ?? 4c 8d 7d";
    // mem::PatternScan(byte63, g_dst63);
    // if (g_dst63 != nullptr) {
    //     uintptr_t varmain63 = std::bit_cast<uintptr_t>(g_dst63);
    //     mem::Patch(std::bit_cast<void*>(varmain63), mem::nop_5, sizeof(mem::nop_5));
    //     mem::Patch(std::bit_cast<void*>(varmain63 + 0x387), mem::nop_5, sizeof(mem::nop_5));
    // }

    // no multiple thread
    // void* g_dst64 = nullptr;
    // const char* byte64 = "48 85 DB 74 ?? 48 8B CB FF 15 ?? ?? ?? ?? 90 4C 8D 77";
    // mem::PatternScan(byte64, g_dst64);
    // if (g_dst64 != nullptr) {
    //     uintptr_t varmain64 = std::bit_cast<uintptr_t>(g_dst64);
    //     mem::Patch(std::bit_cast<void*>(varmain64), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x4A), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x2CF), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x2E0), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x2ED), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x30D), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x3A2), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x3B3), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x3C0), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(varmain64 + 0x3E0), mem::nop_9, sizeof(mem::nop_9));
    // }
    void* g_dst65 = nullptr;
    const char* byte65 = "e8 ?? ?? ?? ?? 84 c0 75 ?? 4c 8b 47";
    mem::PatternScan(byte65, g_dst65);
    if (g_dst65 != nullptr) {
        uintptr_t varmain65 = mem::GetCallAddress(std::bit_cast<std::int64_t>(g_dst65));
        mem::Patch(std::bit_cast<void*>(varmain65 + 0x2F), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain65 + 0x75), mem::nop_17, sizeof(mem::nop_17));
        mem::Patch(std::bit_cast<void*>(varmain65 + 0x98), mem::nop_17, sizeof(mem::nop_17));
    }

    // "deadlocks"
    // void* g_dst36 = nullptr;
    // const char* byte36 = "48 8b c4 57 41 54 41 55 41 56 41 57 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 68 ?? 48 89 70 ?? 0f 29 70 ?? 0f 29 78 ?? 4c 8b ea";
    // mem::PatternScan(byte36, g_dst36);
    // if (g_dst36 != nullptr) {
    //     uintptr_t varmain36 = std::bit_cast<uintptr_t>(g_dst36);
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x49), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x6E), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x92), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0xBB), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0xF4), mem::nop_15, sizeof(mem::nop_15));
    //     mem::Patch(std::bit_cast<void*>(varmain36 + 0x2AC), mem::ret, sizeof(mem::ret));
    // }

    // void* g_dst26 = nullptr;
    // const char* byte26 = "48 89 5c 24 ?? 57 48 83 ec ?? 48 8b f9 48 8d 0d";
    // mem::PatternScan(byte26, g_dst26);
    // if (g_dst26 != nullptr) {
    //     uintptr_t varmain26 = std::bit_cast<uintptr_t>(g_dst26);
    //     mem::Patch(std::bit_cast<void*>(varmain26 + 0x14), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(varmain26 + 0x101), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* deadlock3 = nullptr;
    // const char* dlbyte3 = "48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 45 33 c0";
    // mem::PatternScan(dlbyte3, deadlock3);
    // if (deadlock3 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock3);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0xE5), mem::nop_13, sizeof(mem::nop_13));
    // }

    // void* deadlock4 = nullptr;
    // const char* dlbyte4 = "ff 15 ?? ?? ?? ?? 90 85 f6";
    // mem::PatternScan(dlbyte4, deadlock4);
    // if (deadlock4 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock4);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1EA), mem::nop_6, sizeof(mem::nop_6));
    // }

    // void* deadlock5 = nullptr;
    // const char* dlbyte5 = "48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8b 35";
    // mem::PatternScan(dlbyte5, deadlock5);
    // if (deadlock5 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock5);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0xA6), mem::nop_13, sizeof(mem::nop_13));
    // }

    // void* deadlock6 = nullptr;
    // const char* dlbyte6 = "ff 15 ?? ?? ?? ?? 90 33 c0 48 89 85";
    // mem::PatternScan(dlbyte6, deadlock6);
    // if (deadlock6 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock6);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1382), mem::nop_6, sizeof(mem::nop_6));
    // }

    // void* deadlock7 = nullptr;
    // const char* dlbyte7 = "48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8d 8b ?? ?? ?? ?? 4c 8b 41";
    // mem::PatternScan(dlbyte7, deadlock7);
    // if (deadlock7 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock7);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0x101), mem::ret, sizeof(mem::ret));
    //     mem::Patch(std::bit_cast<void*>(var + 0x178), mem::ret, sizeof(mem::ret));
    // }

    // void* deadlock8 = nullptr;
    // const char* dlbyte8 = "ff 15 ?? ?? ?? ?? 90 80 3d";
    // mem::PatternScan(dlbyte8, deadlock8);
    // if (deadlock8 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock8);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x12F), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x153), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x165), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x189), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x57E), mem::nop_6, sizeof(mem::nop_6));
    // }

    // void* deadlock9 = nullptr;
    // const char* dlbyte9 = "ff 15 ?? ?? ?? ?? 90 c7 84 24";
    // mem::PatternScan(dlbyte9, deadlock9);
    // if (deadlock9 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock9);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0xBB), mem::ret, sizeof(mem::ret));
    // }

    // void* deadlock10 = nullptr;
    // const char* dlbyte10 = "40 57 48 83 EC ?? 48 C7 44 24 ?? ?? ?? ?? ?? 48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 48 8B F9 48 8D 05 ?? ?? ?? ?? 48 89 01 48 8D 0D ?? ?? ?? ?? FF 15 ?? ?? ?? ?? 90 48 8B 57 ?? 48 85 D2 0F 84 ?? ?? ?? ?? 48 8B 4F ?? E8 ?? ?? ?? ?? 90 84 C0 0F 84 ?? ?? ?? ?? 48 83 7F ?? ?? 0F 84 ?? ?? ?? ?? 48 8B 5F ?? 48 8B F3 48 C1 EE ?? 0F B6 2D ?? ?? ?? ?? 48 8B C3 48 C1 E8 ?? 8B CB 40 84 ED 74 ?? 48 8D 0D ?? ?? ?? ?? FF 15 ?? ?? ?? ?? 90 8B C6 8B CB 89 5C 24 ?? 48 98 48 C1 E0 ?? 48 89 44 24 ?? 33 F6 48 89 74 24 ?? 48 63 C9 48 03 C9 48 8B 05 ?? ?? ?? ?? 0F 10 44 24 ?? 0F 11 04 C8 4C 8B 05 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 49 3B C8 74 ?? 39 19 74 ?? 48 83 C1 ?? 49 3B C8 75 ?? 49 3B C8 74 ?? 48 8D 51 ?? 4C 2B C2 E8 ?? ?? ?? ?? 90 48 83 2D ?? ?? ?? ?? ?? 48 8B 15 ?? ?? ?? ?? 48 39 15 ?? ?? ?? ?? 74 ?? 89 1A 48 83 05 ?? ?? ?? ?? ?? EB ?? 4C 8D 44 24 ?? 48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 90 40 84 ED 74 ?? 48 8D 0D ?? ?? ?? ?? FF 15 ?? ?? ?? ?? 90 48 C7 47 ?? ?? ?? ?? ?? 48 89 77 ?? 48 8D 0D ?? ?? ?? ?? 48 8B 5C 24 ?? 48 8B 6C 24 ?? 48 8B 74 24 ?? 48 83 C4 ?? 5F 48 FF 25 ?? ?? ?? ?? CC CC CC CC CC CC 48 8B C4 57";
    // mem::PatternScan(dlbyte10, deadlock10);
    // if (deadlock10 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock10);
    //     mem::Patch(std::bit_cast<void*>(var + 0x2B), mem::nop_14, sizeof(mem::nop_14));
    //     mem::Patch(std::bit_cast<void*>(var + 0x83), mem::nop_14, sizeof(mem::nop_14));
    //     mem::Patch(std::bit_cast<void*>(var + 0x12E), mem::nop_14, sizeof(mem::nop_14));
    //     mem::Patch(std::bit_cast<void*>(var + 0x163), mem::ret, sizeof(mem::ret));
    // }

    // void* deadlock11 = nullptr;
    // const char* dlbyte11 = "48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? c6 05 ?? ?? ?? ?? ?? 45 33 c9 44 89 4c 24 ?? 48 8b 4f";
    // mem::PatternScan(dlbyte11, deadlock11);
    // if (deadlock11 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock11);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0x78), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0xAA), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0xB7), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0xD8), mem::nop_10, sizeof(mem::nop_10));
    //     mem::Patch(std::bit_cast<void*>(var + 0xE6), mem::nop_14, sizeof(mem::nop_14));
    // }

    // void* deadlock12 = nullptr;
    // const char* dlbyte12 = "ff 15 ?? ?? ?? ?? 90 48 89 5f";
    // mem::PatternScan(dlbyte12, deadlock12);
    // if (deadlock12 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock12);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x30), mem::ret, sizeof(mem::ret));
    // }

    // void* deadlock13 = nullptr;
    // const char* dlbyte13 = "48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 45 33 db";
    // mem::PatternScan(dlbyte13, deadlock13);
    // if (deadlock13 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock13);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0xF8), mem::nop_13, sizeof(mem::nop_13));
    //     mem::Patch(std::bit_cast<void*>(var + 0x121), mem::nop_13, sizeof(mem::nop_13));
    // }

    // void* deadlock14 = nullptr;
    // const char* dlbyte14 = "ff 15 ?? ?? ?? ?? 90 48 8b 57 ?? 48 85 d2 0f 84 ?? ?? ?? ?? 48 8b 4f ?? e8 ?? ?? ?? ?? 90 84 c0 0f 84 ?? ?? ?? ?? 48 83 7f ?? ?? 0f 84 ?? ?? ?? ?? 48 8b 5f ?? 48 8b f3 48 c1 ee ?? 0f b6 2d ?? ?? ?? ?? 48 8b c3 48 c1 e8 ?? 8b cb 40 84 ed 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 90 8b c6 8b cb 89 5c 24 ?? 48 98 48 c1 e0 ?? 48 89 44 24 ?? 33 f6 48 89 74 24 ?? 48 63 c9 48 03 c9 48 8b 05 ?? ?? ?? ?? 0f 10 44 24 ?? 0f 11 04 c8 4c 8b 05 ?? ?? ?? ?? 48 8b 0d ?? ?? ?? ?? 49 3b c8 74 ?? 39 19 74 ?? 48 83 c1 ?? 49 3b c8 75 ?? 49 3b c8 74 ?? 48 8d 51 ?? 4c 2b c2 e8 ?? ?? ?? ?? 90 48 83 2d ?? ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 48 39 15 ?? ?? ?? ?? 74 ?? 89 1a 48 83 05 ?? ?? ?? ?? ?? eb ?? 4c 8d 44 24 ?? 48 8d 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 90 40 84 ed 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 90 48 c7 47 ?? ?? ?? ?? ?? 48 89 77 ?? 48 8d 0d ?? ?? ?? ?? 48 8b 5c 24 ?? 48 8b 6c 24 ?? 48 8b 74 24 ?? 48 83 c4 ?? 5f 48 ff 25 ?? ?? ?? ?? cc cc cc cc cc cc 40 55 56 41 54 48 83 ec ?? 48 8b 05 ?? ?? ?? ?? 48 8b f2 48 8b 15 ?? ?? ?? ?? 48 8b ee 48 2b ea 48 2b c2 4d 8b e0 48 c1 fd ?? 48 c1 f8 ?? 49 b8 ?? ?? ?? ?? ?? ?? ?? ?? 49 3b c0 0f 84 ?? ?? ?? ?? 48 8b 0d ?? ?? ?? ?? 48 2b ca 48 89 5c 24 ?? 48 89 7c 24 ?? 48 8d 78 ?? 48 c1 f9 ?? 49 8b c0 48 8b d1 4c 89 74 24 ?? 48 d1 ea 48 2b c2 4c 89 7c 24 ?? 48 3b c8 76 ?? 48 8b c7 eb ?? 48 8d 04 0a 48 3b c7 48 0f 42 c7 4c 8d 3c c5 ?? ?? ?? ?? 49 3b c0 48 c7 c2 ?? ?? ?? ?? 49 8b cf 48 0f 47 ca e8 ?? ?? ?? ?? 49 8b 0c 24 48 8b d8 48 89 0c e8 48 8b c8 4c 8b 05 ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 4c 8d 34 e8 49 3b f0 75 ?? 4c 2b c2 eb ?? 4c 8b c6 4c 2b c2 e8 ?? ?? ?? ?? 4c 8b 05 ?? ?? ?? ?? 49 8d 4e ?? 4c 2b c6 48 8b d6 e8 ?? ?? ?? ?? 48 8b 0d ?? ?? ?? ?? 48 85 c9 74 ?? 48 8b 15 ?? ?? ?? ?? 48 2b d1 48 83 e2 ?? 48 81 fa ?? ?? ?? ?? 72 ?? 4c 8b 41 ?? 48 83 c2 ?? 49 2b c8 48 8d 41 ?? 48 83 f8 ?? 77 ?? 49 8b c8 e8 ?? ?? ?? ?? 48 8d 0c fb 48 89 1d ?? ?? ?? ?? 48 8b 7c 24 ?? 49 8b c6 4c 8b 74 24 ?? 48 89 0d ?? ?? ?? ?? 49 8d 0c 1f 48 8b 5c 24 ?? 4c 8b 7c 24 ?? 48 89 0d ?? ?? ?? ?? 48 83 c4 ?? 41 5c 5e 5d c3 e8 ?? ?? ?? ?? cc e8 ?? ?? ?? ?? cc cc cc cc cc cc cc 40 57 48 83 ec ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 5c 24 ?? 48 89 6c 24";
    // mem::PatternScan(dlbyte14, deadlock14);
    // if (deadlock14 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock14);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x58), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x103), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x131), mem::ret, sizeof(mem::ret));
    // }
    // void* deadlock15 = nullptr;
    // const char* dlbyte15 = "48 8b c4 88 50 ?? 56 57 41 56 48 83 ec ?? 48 c7 40 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 68 ?? 48 8b d9 48 8d 05 ?? ?? ?? ?? 48 89 01 48 c7 41 ?? ?? ?? ?? ?? 33 c0 48 89 41 ?? 89 41 ?? 4c 8d 35 ?? ?? ?? ?? 4c 89 74 24 ?? c6 44 24 ?? ?? 49 8b ce ff 15 ?? ?? ?? ?? 90 40 b6 ?? 40 88 35 ?? ?? ?? ?? 48 8b 53 ?? 48 85 d2 74 ?? 48 8b 4b ?? e8 ?? ?? ?? ?? 84 c0 0f 85 ?? ?? ?? ?? 0f b6 35 ?? ?? ?? ?? 48 8d bb ?? ?? ?? ?? 48 8d 2d ?? ?? ?? ?? 48 89 6c 24 ?? 40 88 74 24 ?? 40 84 f6 74 ?? 48 8b cd ff 15 ?? ?? ?? ?? 90 48 8b 15 ?? ?? ?? ?? 48 39 15 ?? ?? ?? ?? 75 ?? 48 8b 05 ?? ?? ?? ?? 48 2b 05 ?? ?? ?? ?? 48 c1 f8 ?? 89 84 24 ?? ?? ?? ?? 48 39 15 ?? ?? ?? ?? 74 ?? 89 02 48 83 05 ?? ?? ?? ?? ?? eb ?? 4c 8d 84 24 ?? ?? ?? ?? 48 8d 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 0f 57 c0 f3 0f 7f 44 24 ?? 48 8b 15 ?? ?? ?? ?? 48 39 15 ?? ?? ?? ?? 74 ?? 0f 11 02 48 83 05 ?? ?? ?? ?? ?? eb ?? 4c 8d 44 24 ?? e8 ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 83 c0 ?? 4c 63 08 44 89 8c 24 ?? ?? ?? ?? 48 89 05 ?? ?? ?? ?? 49 8b c1 48 03 c0 4c 8b 05 ?? ?? ?? ?? 49 8b d1 49 63 4c c0 ?? 48 ff c1 48 c1 e1 ?? 49 03 c9 48 89 4c 24 ?? 48 89 7c 24 ?? 48 03 d2 0f 10 44 24 ?? 41 0f 11 04 d0 48 8b 15 ?? ?? ?? ?? 48 39 15 ?? ?? ?? ?? 74 ?? 44 89 0a 48 83 05 ?? ?? ?? ?? ?? eb ?? 4c 8d 84 24 ?? ?? ?? ?? 48 8d 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 44 8b 8c 24 ?? ?? ?? ?? 49 63 f9 48 c1 e7 ?? 48 03 3d ?? ?? ?? ?? 40 84 f6 74 ?? 48 8b cd ff 15 ?? ?? ?? ?? 0f 10 07 0f 11 43 ?? 49 8b ce ff 15 ?? ?? ?? ?? 48 8b c3 4c 8d 5c 24 ?? 49 8b 5b ?? 49 8b 6b ?? 49 8b e3 41 5e 5f 5e c3 cc cc cc cc cc 48 89 5c 24 ?? 48 89 74 24";
    // mem::PatternScan(dlbyte15, deadlock15);
    // if (deadlock15 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock15);
    //     mem::Patch(std::bit_cast<void*>(var + 0x50), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0xA2), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1CD), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1DD), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* deadlock16 = nullptr;
    // const char* dlbyte16 = "ff 15 ?? ?? ?? ?? 90 c6 43 ?? ?? 45 33 db";
    // mem::PatternScan(dlbyte16, deadlock16);
    // if (deadlock16 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock16);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x7A), mem::nop_7, sizeof(mem::nop_7));
    // }
    // void* deadlock17 = nullptr;
    // const char* dlbyte17 = "ff 15 ?? ?? ?? ?? 90 40 32 f6 83 6b";
    // mem::PatternScan(dlbyte17, deadlock17);
    // if (deadlock17 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock17);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x92), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* deadlock18 = nullptr;
    // const char* dlbyte18 = "ff 15 ?? ?? ?? ?? 90 48 8b 57 ?? 48 85 d2 0f 84 ?? ?? ?? ?? 48 8b 4f ?? e8 ?? ?? ?? ?? 90 84 c0 0f 84 ?? ?? ?? ?? 48 83 7f ?? ?? 0f 84 ?? ?? ?? ?? 48 8b 5f ?? 48 8b f3 48 c1 ee ?? 0f b6 2d ?? ?? ?? ?? 48 8b c3 48 c1 e8 ?? 8b cb 40 84 ed 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 90 8b c6 8b cb 89 5c 24 ?? 48 98 48 c1 e0 ?? 48 89 44 24 ?? 33 f6 48 89 74 24 ?? 48 63 c9 48 03 c9 48 8b 05 ?? ?? ?? ?? 0f 10 44 24 ?? 0f 11 04 c8 4c 8b 05 ?? ?? ?? ?? 48 8b 0d ?? ?? ?? ?? 49 3b c8 74 ?? 39 19 74 ?? 48 83 c1 ?? 49 3b c8 75 ?? 49 3b c8 74 ?? 48 8d 51 ?? 4c 2b c2 e8 ?? ?? ?? ?? 90 48 83 2d ?? ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 48 39 15 ?? ?? ?? ?? 74 ?? 89 1a 48 83 05 ?? ?? ?? ?? ?? eb ?? 4c 8d 44 24 ?? 48 8d 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 90 40 84 ed 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 90 48 c7 47 ?? ?? ?? ?? ?? 48 89 77 ?? 48 8d 0d ?? ?? ?? ?? 48 8b 5c 24 ?? 48 8b 6c 24 ?? 48 8b 74 24 ?? 48 83 c4 ?? 5f 48 ff 25 ?? ?? ?? ?? cc cc cc cc cc cc 40 53 48 83 ec ?? 48 8b d9 e8 ?? ?? ?? ?? 33 c9 0f 28 05";
    // mem::PatternScan(dlbyte18, deadlock18);
    // if (deadlock18 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock18);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x58), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x103), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x131), mem::ret, sizeof(mem::ret));
    // }
    // void* deadlock19 = nullptr;
    // const char* dlbyte19 = "ff 15 ?? ?? ?? ?? 90 45 33 ed 41 8b ed 48 8b 13";
    // mem::PatternScan(dlbyte19, deadlock19);
    // if (deadlock19 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock19);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x118), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* deadlock20 = nullptr;
    // const char* dlbyte20 = "ff 15 ?? ?? ?? ?? 48 8d 84 24";
    // mem::PatternScan(dlbyte20, deadlock20);
    // if (deadlock20 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock20);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x37), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x4C), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x6B), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x96), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0xF2), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x10C), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x138), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x20D), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x22B), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x23A), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x248), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* deadlock21 = nullptr;
    // const char* dlbyte21 = "ff 15 ?? ?? ?? ?? 90 48 8d 46 ?? 48 03 c0";
    // mem::PatternScan(dlbyte21, deadlock21);
    // if (deadlock21 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock21);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x9C), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* deadlock22 = nullptr;
    // const char* dlbyte22 = "ff 15 ?? ?? ?? ?? 48 8d 84 24";
    // mem::PatternScan(dlbyte22, deadlock22);
    // if (deadlock22 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock22);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x38), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x45), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x173), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1DF), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x24E), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x289), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x511), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x51E), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x607), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x63D), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x668), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x675), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x6D2), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x77A), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x787), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x810), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x8C5), mem::nop_6, sizeof(mem::nop_6));
    // }
    // void* deadlock23 = nullptr;
    // const char* dlbyte23 = "ff 15 ?? ?? ?? ?? 90 4c 8d af";
    // mem::PatternScan(dlbyte23, deadlock23);
    // if (deadlock23 != nullptr) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(deadlock23);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x23), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x5F), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x545), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x5A6), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x5BD), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x61E), mem::nop_6, sizeof(mem::nop_6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x63C), mem::nop_7, sizeof(mem::nop_7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x64A), mem::nop_6, sizeof(mem::nop_6));
    // }

    //FF 15 ?? ?? ?? ?? 90 0F 57 C9 F3 0F 7F 4C 24 ?? 45 33 FF
// FF 15 ?? ?? ?? ?? 8B 5F ?? 48 8B CF FF 15 ?? ?? ?? ?? 85 DB 0F 8E
//
// stutter related to RM summon (theres still spike but smoother)
// 48 8b cb ff 15 ?? ?? ?? ?? 4c 8b 45 //56
// 74 ?? 49 8b cc ff 15 ?? ?? ?? ?? 90 4d 85 ff //57
// 74 ?? 49 8b cf ff 15 ?? ?? ?? ?? 90 c6 45 //58
// 74 ?? 48 8b ce ff 15 ?? ?? ?? ?? 90 48 c7 c3 //59
// 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 85 ff 78 ?? 48 8b 05 ?? ?? ?? ?? 48 8b 15 ?? ?? ?? ?? 48 2b c2 48 c1 f8 ?? 3b f8 7d ?? 48 63 c7 48 c1 e0 ?? 48 03 c2 48 8b 50 ?? 48 39 38 75 ?? 48 3b d6 75 ?? 84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8b 5c 24 ?? b0 ?? 48 8b 74 24 ?? 48 83 c4 ?? 5f c3 84 db 74 ?? 48 8d 0d ?? ?? ?? ?? ff 15 ?? ?? ?? ?? 48 8b 5c 24 ?? 32 c0 48 8b 74 24 ?? 48 83 c4 ?? 5f c3 48 8b 74 24 ?? 32 c0 48 83 c4 ?? 5f c3 cc cc cc cc cc cc cc cc 8b 81 ?? ?? ?? ?? c3 cc cc cc cc cc cc cc cc cc 4c 8b dc //60
// Misc
    void* icestack = nullptr;
    const char* icestackbyte = "74 ?? 8b d3 48 8b cf e8 ?? ?? ?? ?? f3 0f 10 0d ?? ?? ?? ?? 48 8b ce 0f 28 d9 f3 0f 11 4c 24 ?? 0f 28 d1 e8 ?? ?? ?? ?? 48 8b bc 24 ?? ?? ?? ?? 0f 28 74 24 ?? 0f 28 7c 24 ?? 48 83 c4 ?? 41 5c";
    mem::PatternScan(icestackbyte, icestack);
    if (icestack != nullptr) {
        mem::Patch(icestack, std::string(1, '\xEB').c_str(), 1);
    }
// NtWait
    void* ntwait1 = nullptr;
    const char* ntwaitbyte1 = "40 57 48 83 ec ?? 80 b9 ?? ?? ?? ?? ?? 48 8b f9 75";
    mem::PatternScan(ntwaitbyte1, ntwait1);
    if (ntwait1 != nullptr) {
        uintptr_t ntwaitptr = std::bit_cast<uintptr_t>(ntwait1);
        mem::Patch(std::bit_cast<void*>(ntwaitptr + 0x6), mem::nop_7, sizeof(mem::nop_7));
        mem::Patch(std::bit_cast<void*>(ntwaitptr + 0x10), mem::nop_12, sizeof(mem::nop_12));
        mem::Patch(std::bit_cast<void*>(ntwaitptr + 0x24), mem::nop_3, sizeof(mem::nop_3));
        mem::Patch(std::bit_cast<void*>(ntwaitptr + 0x2C), mem::nop_48, sizeof(mem::nop_48));
    }
// memset
    void* memset1 = nullptr;
    const char* memsetbyte1 = "e8 ?? ?? ?? ?? 48 8b 54 24 ?? 49 63 04 97";
    mem::PatternScan(memsetbyte1, memset1);
    if (memset1 != nullptr) {
        mem::Patch(std::bit_cast<void*>(memset1), mem::nop_5, sizeof(mem::nop_5));
    }
    void* memset2 = nullptr;
    const char* memsetbyte2 = "e8 ?? ?? ?? ?? 4d 8b 0e 44 8b c7 49 8b d7";
    mem::PatternScan(memsetbyte2, memset2);
    if (memset2 != nullptr) {
        mem::Patch(std::bit_cast<void*>(memset2), mem::nop_5, sizeof(mem::nop_5));
    }
    void* memset3 = nullptr;
    const char* memsetbyte3 = "e8 ?? ?? ?? ?? 45 33 c0 4c 89 44 24";
    mem::PatternScan(memsetbyte3, memset3);
    if (memset3 != nullptr) {
        mem::Patch(std::bit_cast<void*>(memset3), mem::nop_5, sizeof(mem::nop_5));
    }
    void* memset4 = nullptr;
    const char* memsetbyte4 = "e8 ?? ?? ?? ?? 48 8d b4 24 ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 89 74 24 ?? 41 b9";
    mem::PatternScan(memsetbyte4, memset4);
    if (memset4 != nullptr) {
        mem::Patch(std::bit_cast<void*>(memset4), mem::nop_5, sizeof(mem::nop_5));
    }
    void* memset5 = nullptr;
    const char* memsetbyte5 = "33 d2 41 b8 ?? ?? ?? ?? 48 8d 4d ?? e8 ?? ?? ?? ?? 48 c7 c0";
    mem::PatternScan(memsetbyte5, memset5);
    if (memset5 != nullptr) {
        mem::Patch(std::bit_cast<void*>(memset5), mem::nop_17, sizeof(mem::nop_17));
    }


    // e8 ?? ?? ?? ?? 4c 8d 44 24 ?? 33 d2 4c 8d 4c 24
// Eternity Engine Ani File

// Eternity Engine UI File 0.3

    // Misc // speed up the start
    void* precheck = nullptr;
    const char* precheckbyte = "e8 ?? ?? ?? ?? 84 c0 75 ?? 45 33 c9 4c 8d 05 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 33 c9 ff 15 ?? ?? ?? ?? 32 c0 48 81 c4 ?? ?? ?? ?? 5d c3 48 89 9c 24";
    mem::PatternScan(precheckbyte, precheck);
    if (precheck != nullptr) {
        uintptr_t varprecheck = std::bit_cast<uintptr_t>(precheck);
        mem::Patch(std::bit_cast<void*>(precheck), mem::nop_5, sizeof(mem::nop_5));
        mem::Patch(std::bit_cast<void*>(varprecheck + 0x7), mem::jmp, sizeof(mem::jmp)); // for intel
    }

// 48 8b 4d ?? 48 33 cc e8 ?? ?? ?? ?? 48 8b 9c 24 ?? ?? ?? ?? 48 81 c4 ?? ?? ?? ?? 41 5f 41 5e 41 5d 41 5c 5f 5e 5d c3 e8 ?? ?? ?? ?? 90 e8 ?? ?? ?? ?? 90 48 8d 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? cc


// b9 ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 8b f0 48 89 45 ?? 48 8d 05 ?? ?? ?? ?? 48 89 06 48 8d 5e

// the jmps nop it
// 48 8b 57 ? 49 2b d0 48 83 e2
// 48 8b 53 ? 48 2b d1 48 83 e2 ? 48 81 fa ? ? ? ? 72 ? 48 8b 41 ? 48 83 c2 ? 48 2b c8 48 83 c1 ? 48 83 f9 ? 77 ? 48 8b c8 e8 ? ? ? ? 48 8d 04 f7 48 89 3b 48 8b 74 24 ? 48 89 43 ? 49 8d 04 3e

    void* panimread = nullptr;
    const char* panimreadbyte = "74 ?? 48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 41 88 87";
    mem::PatternScan(panimreadbyte, panimread);
    if (panimread != nullptr) {
        mem::Patch(std::bit_cast<void*>(panimread), std::string(1, '\xEB').c_str(), 1);
    }

    void* presaudio = nullptr;
    const char* resaduiobyte = "e8 ?? ?? ?? ?? 40 88 b7 ?? ?? ?? ?? e9 ?? ?? ?? ?? 48 8b ce";
    mem::PatternScan(resaduiobyte, presaudio);
    if (presaudio != nullptr) {
        mem::Patch(std::bit_cast<void*>(presaudio), mem::nop_5, sizeof(mem::nop_5));
    }
//rtl section
// 49 8b 86 ? ? ? ? 48 63 48 ? 48 81 c1 ? ? ? ? 49 03 ce 89 91 ? ? ? ? ba ? ? ? ? e8 ? ? ? ? 41 8b 54 24
    // if you add this, slow down will show on memmove
    // void* pmemleak10 = nullptr;
    // const char* pmemleakbyte10 = "48 8b d3 48 83 c1 ?? e8";
    // mem::PatternScan(pmemleakbyte10, pmemleak10);
    // if (pmemleak10 != nullptr) {
    //     const unsigned char var_cus[] = { 0x49, 0x8B, 0xD6 };
    //     mem::Patch(std::bit_cast<void*>(pmemleak10), var_cus, sizeof(var_cus));
    // }
    // void* pmemleak11 = nullptr;
    // const char* pmemleakbyte11 = "48 3B C8 76 05 48 8B DE EB 0B 48 8D 1C 0A 48 3B DE 48 0F 42 DE 49 3B D8 48 8D 0C 9D 00 00 00 00";
    // mem::PatternScan(pmemleakbyte11, pmemleak11);
    // if (pmemleak11 != nullptr) {
    //     mem::Patch(std::bit_cast<void*>(pmemleak11), mem::nop_5, sizeof(mem::nop_5));
    // }
//causes slow down on some skills (not ice stack)
// 74 ? 48 ff c1 48 83 f9 ? 7c ? e9

    // misc patches
    void* pfxaa = nullptr;
    const char* fxaabyte = "48 83 EC ?? 80 79 ?? ?? 4C 8B D1 74";
    mem::PatternScan(fxaabyte, pfxaa);
    if (pfxaa != nullptr) {
        mem::Patch(std::bit_cast<void*>(pfxaa), mem::ret, sizeof(mem::ret));
    }

    void* pcrashvid = nullptr;
    const char* crashvidbyte = "74 ?? e8 ?? ?? ?? ?? 0f b7 83";
    mem::PatternScan(crashvidbyte, pcrashvid);
    if (pcrashvid != nullptr) {
        mem::Patch(pcrashvid, mem::jmp, sizeof(mem::jmp));
    }

    void* pmemleak2 = nullptr;
    const char* memleak2byte = "74 ?? 48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 41 88 85";
    mem::PatternScan(memleak2byte, pmemleak2);
    if (pmemleak2) {
        mem::Patch(std::bit_cast<void*>(pmemleak2), mem::jmp, sizeof(mem::jmp));
    }

    //Stuttering UI
    void* UIAddr = nullptr;
    const char* uibyte = "0f 84 ?? ?? ?? ?? 45 33 f6 44 39 b0";
    mem::PatternScan(uibyte, UIAddr);
    if (UIAddr != nullptr) {
        mem::Patch(UIAddr, mem::jmpfar, sizeof(mem::jmpfar));
    }
    void* pveh1 = nullptr;
    const char* vehbyte = "75 ?? 48 83 c4 ?? 5b c3 48 8d 8b";
    mem::PatternScan(vehbyte, pveh1);
    if (pveh1 != nullptr) {
        mem::Patch(pveh1, mem::nop_2, sizeof(mem::nop_2));
    }

    void* sleep1 = nullptr;
    const char* sleep1byte = "74 ?? 41 8b cf ff 15";
    mem::PatternScan(sleep1byte, sleep1);
    if (sleep1 != nullptr) {
        mem::Patch(sleep1, mem::jmp, sizeof(mem::jmp));
    }

    void* sleep2 = nullptr;
    const char* sleep2byte = "7e ?? 65 48 8b 14 25";
    mem::PatternScan(sleep2byte, sleep2);
    if (sleep2 != nullptr) {
        mem::Patch(sleep2, mem::jmp, sizeof(mem::jmp));
    }

    void* popentitle = nullptr;
    const char* opentitlebyte = "0f 85 ?? ?? ?? ?? 45 33 c9 4c 8d 05 ?? ?? ?? ?? 48 8d 55";
    mem::PatternScan(opentitlebyte, popentitle);
    if (popentitle != nullptr) {
        mem::Patch(popentitle, mem::jmpfar, sizeof(mem::jmpfar));
    }

    void* pvolumefog = nullptr;
    const char* volumefogbyte = "48 89 5C 24 ?? 48 89 74 24 ?? 48 89 7C 24 ?? 55 48 8D AC 24 ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 85 ?? ?? ?? ?? 48 8B 35";
    mem::PatternScan(volumefogbyte, pvolumefog);
    if (pvolumefog != nullptr) {
        mem::Patch(pvolumefog, mem::ret, sizeof(mem::ret));
    }

    // DN.dmp
    void* pcrash1 = nullptr;
    const char* crash1byte = "75 ?? 48 83 3D ?? ?? ?? ?? ?? 48 0F 43 1D";
    mem::PatternScan(crash1byte, pcrash1);
    if (pcrash1 != nullptr) {
        mem::Patch(pcrash1, mem::jmp, sizeof(mem::jmp));
    }
    // if crash just send it immediately
    void* pcrash2 = nullptr;
    const char* crash2byte = "48 89 74 24 ?? 48 89 7c 24 ?? 41 56 48 83 ec ?? 48 8b 51 ?? 45 33 f6 48 8b 81";
    mem::PatternScan(crash2byte, pcrash2);
    if (pcrash2 != nullptr) {
        mem::Patch(pcrash2, mem::ret, sizeof(mem::ret));
    }

    // allocates memory and loads of resource but getting overwritten with something else? (to be confirm)
    void* pmemleak3 = nullptr;
    const char* memleak3byte = "0f 84 ?? ?? ?? ?? b9 ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 89 44 24 ?? 0f 10 05 ?? ?? ?? ?? 66 0f 7f 44 24";
    mem::PatternScan(memleak3byte, pmemleak3);
    if (pmemleak3 != nullptr) {
        mem::Patch(pmemleak3, mem::jmpfar, sizeof(mem::jmpfar));
    }

    // This just leaks, allocates memory then memmove with nullptr src and 0 size lol (pmemleak4)
    // jae dragonnest_x64.exe+1CC25B
    // mov rcx,rbx
    // call dragonnest_x64.exe+AE9780 // leaks
    // add rbx,18

    void* pmemleak4 = nullptr;
    const char* memleak4byte = "74 ?? 49 be ?? ?? ?? ?? ?? ?? ?? ?? 0f 1f 40";
    mem::PatternScan(memleak4byte, pmemleak4);
    if (pmemleak4 != nullptr) {
        mem::Patch(pmemleak4, mem::jmp, sizeof(mem::jmp));
    }

    void* pmemleak5 = nullptr;
    const char* memleak5byte = "0f 86 ?? ?? ?? ?? b9 ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 89 84 24";
    mem::PatternScan(memleak5byte, pmemleak5);
    if (pmemleak5 != nullptr) {
        mem::Patch(pmemleak5, mem::nop_6, sizeof(mem::nop_6));
    }

    // not so leak, it just resize too much memory than needed
    void* pmemleak6 = nullptr;
    const char* memleak6byte = "41 0F AF C6 48 63 D0";
    mem::PatternScan(memleak6byte, pmemleak6);
    if (pmemleak6 != nullptr) {
        mem::Patch(pmemleak6, mem::nop_4, sizeof(mem::nop_4));
    }
    // fmodex for testing
    // void* pmemleak7 = nullptr;
 //    const char* memleak7byte = "48 89 4C 24 ?? 53 48 83 EC ?? E8 ?? ?? ?? ?? EB ?? 48 8B 5C 24 ?? 80 7B ?? ?? 74 ?? 48 8D 4B ?? FF 15 ?? ?? ?? ?? C6 43 ?? ?? 48 8D 0D ?? ?? ?? ?? FF 15 ?? ?? ?? ?? B8";
 //    mem::PatternScan(memleak7byte, pmemleak7);
 //    if (pmemleak7 != nullptr) {
 //        mem::Patch(pmemleak7, mem::ret, sizeof(mem::ret));
 //    }

    void* pmemleak8 = nullptr;
    const char* memleak8byte = "33 d2 49 8b cc e8 ?? ?? ?? ?? ba";
    mem::PatternScan(memleak8byte, pmemleak8);
    if (pmemleak8 != nullptr) {
        mem::Patch(pmemleak8, mem::nop_219, sizeof(mem::nop_219));
    }

    void* pnetwork = nullptr;
    const char* networkbyte = "41 b9 ?? ?? ?? ?? 48 8d 53";
    mem::PatternScan(networkbyte, pnetwork);
    if (pnetwork != nullptr) {
        uintptr_t var = std::bit_cast<uintptr_t>(pnetwork);
        mem::Patch(pnetwork, mem::network_custom, sizeof(mem::network_custom));
        mem::Patch(std::bit_cast<void*>(var + 0x4E), mem::nop_11, sizeof(mem::nop_11));
        mem::Patch(std::bit_cast<void*>(var + 0x5D), mem::jmpfar, sizeof(mem::jmpfar));
    }
    // experimental
    void* frame1 = nullptr;
    const char* frame1byte = "E8 ?? ?? ?? ?? 48 8B D5 48 8B CF E8 ?? ?? ?? ?? F3 0F 10 8F E8 04 00 00";
    mem::PatternScan(frame1byte, frame1);
    if (frame1 != nullptr) {
        mem::Patch(frame1, mem::nop_5, sizeof(mem::nop_5));
    }

    void* logprint = nullptr;
    const char* logprintbyte = "85 c9 0f 88 ?? ?? ?? ?? 4c 8b dc";
    mem::PatternScan(logprintbyte, logprint);
    if (logprint != nullptr) {
        mem::Patch(logprint, mem::ret, sizeof(mem::ret));
    }

// 41 b9 ?? ?? ?? ?? 48 8d 53 // set to 41 B9 00 00 00 00
// 0x4E //11 nops
// 0x5D //90 E9


    // instruction branching performance using AMD uProf

    // void* pUI1 = nullptr;
    // const char* UIByte1 = "48 3b dd 74 ?? 48 8b 33 48 85 f6";
    // mem::PatternScan(UIByte1, pUI1);
    // if (pUI1 != nullptr) {
    //     mem::Patch(pUI1, mem::nop3_jmp, sizeof(mem::nop3_jmp));
    // }
    // low fps on cash disassembly and colo lobby
    // void* pUI2 = nullptr;
    // const char* UIByte2 = "75 ?? 83 b9 ?? ?? ?? ?? ?? 74 ?? c7 81";
    // mem::PatternScan(UIByte2, pUI2);
    // if (pUI2 != nullptr) {
    //     mem::Patch(pUI2, mem::jmp, sizeof(mem::jmp));
    // }

    // void* pUI3 = nullptr;
    // const char* UIByte3 = "48 89 5c 24 ?? 57 48 81 ec ?? ?? ?? ?? 48 8b d9 48 63 c2";
    // mem::PatternScan(UIByte3, pUI3);
    // if (pUI3 != nullptr) {
    //     mem::Patch(pUI3, mem::UITextPerf, sizeof(mem::UITextPerf));
    // }

// 57 41 55 41 57 48 8d ac 24
//0f 84 ?? ?? ?? ?? b9 ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 89 44 24 ?? 0f 10 05 ?? ?? ?? ?? 66 0f 7f 44 24
//memory leak from colosseum?
// 48 8b cb e8 ?? ?? ?? ?? 48 83 c3 ?? 48 3b df 75 ?? 48 8d 05 // 74 ?? 49 be ?? ?? ?? ?? ?? ?? ?? ?? 0f 1f 40
    // transformation crash while pressing movement keys
    // void* pcrash1 = nullptr;
    // const char* create1byte = "49 8b 4e ?? e8 ?? ?? ?? ?? 3b c3";
    // mem::PatternScan(create1byte, pcrash1);
    // if (pcrash1 != nullptr) {
    //     mem::Patch(pcrash1, mem::nop_17, sizeof(mem::nop_17));
    // }

    // direct input
    void* pinput = nullptr;
    const char* create1byte = "75 ?? 48 8d 15 ?? ?? ?? ?? e9 ?? ?? ?? ?? 80 3d";
    mem::PatternScan(create1byte, pinput);
    if (pinput != nullptr) {
        mem::Patch(pinput, mem::jmp, sizeof(mem::jmp));
    }

    void* pEntity = nullptr;
    const char* moveentitybyte = "0F 57 DB F3 0F 5F DA 4C 8B CA 4C 8B D9";
    mem::PatternScan(moveentitybyte, pEntity);
    if (pEntity) {
        uintptr_t var = std::bit_cast<uintptr_t>(pEntity);
        mem::Patch(std::bit_cast<void*>(var), mem::nop_7, sizeof(mem::nop_7));
        mem::Patch(std::bit_cast<void*>(var + 0x94), mem::move_entity, sizeof(mem::move_entity));
    }

    // idk whats for
    void* ptime = nullptr;
    const char* time = "E8 ?? ?? ?? ?? 48 8B D5 48 8B CF E8 ?? ?? ?? ?? F3 0F 10 8F E8 04 00 00";
    mem::PatternScan(time, ptime);
    if (ptime != nullptr) {
        mem::Patch(ptime, mem::nop_5, sizeof(mem::nop_5));
    }
    void* pfile1 = nullptr;
    const char* filebyte1 = "48 63 DE 48 8B D3 E8 ?? ?? ?? ?? 4C 8B E8";
    mem::PatternScan(filebyte1, pfile1);
    if (pfile1) {
        const unsigned char arr1[] = { 0x4C, 0x8B, 0x65, 0x97, 0x49, 0x83, 0xC4, 0x10, 0x4D, 0x8B, 0xF4, 0x0F, 0x1F, 0x44, 0x00, 0x00, 0x0F, 0x1F, 0x44, 0x00, 0x00, 0x0F, 0x1F, 0x44, 0x00, 0x00, 0x0F, 0x1F, 0x44, 0x00, 0x00, 0x0F, 0x1F, 0x44, 0x00, 0x00 };
        const uintptr_t var = std::bit_cast<uintptr_t>(pfile1);
        mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    } else {
        logger(static_cast<const char*>("pfile1 not found"));
    }
    void* pfile2 = nullptr;
    const char* filebyte2 = "48 63 DE 48 8B D3 E8 ?? ?? ?? ?? 4C 8B F8";
    mem::PatternScan(filebyte2, pfile2);
    if (pfile2) {
        const unsigned char arr1[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00 };
        const uintptr_t var = std::bit_cast<uintptr_t>(pfile2);
        mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    } else {
        logger(static_cast<const char*>("pfile2 not found"));
    }
    void* pfile3 = nullptr;
    const char* filebyte3 = "49 8B D7 E8 ?? ?? ?? ?? 49 8B CE";
    mem::PatternScan(filebyte3, pfile3);
    if (pfile3) {
        const unsigned char arr1[] = { 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00 };
        const uintptr_t var = std::bit_cast<uintptr_t>(pfile3);
        mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    } else {
        logger(static_cast<const char*>("pfile3 not found"));
    }
    void* pfile4 = nullptr;
    const char* filebyte4 = "49 8B D7 E8 ?? ?? ?? ?? B9 58 01 00 00";
    mem::PatternScan(filebyte4, pfile4);
    if (pfile4) {
        const unsigned char arr1[] = { 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00 };
        const uintptr_t var = std::bit_cast<uintptr_t>(pfile4);
        mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    } else {
        logger(static_cast<const char*>("pfile4 not found"));
    }

    void* pshadowformat = nullptr;
    const char* shadowformatbyte = "41 B9 72 00 00 00 44 8B C6 8B D7 48 8B C8 E8 ?? ?? ?? ?? 48 8B 13 48 8B CB FF 52 ?? 48 8B 4B 08 48 8B 43 10 48 89 4C 24 38 48 89 44 24 40 0F 10 44 24 38 41 0F 11 86 F0 00 00 00 49 8B 96 F8 00 00 00 48 85 D2 74 17 49 8B 8E F0 00 00 00 E8 ?? ?? ?? ?? 84 C0 75 07 41 C7 07 FE FE 00 00 49 8B 9E F8 00 00 00 4C 8D 05 ?? ?? ?? ?? BA 33 00 00 00 48 8D 8B A0 00 00 00 E8 ?? ?? ?? ?? 48 C7 83 E0 00 00 00 05 00 00 00 41 8B 56 08 44 8B C2";
    mem::PatternScan(shadowformatbyte, pshadowformat);
    if (pshadowformat) {
        const unsigned char arr1[] = { 0x51 };
        const uintptr_t var = std::bit_cast<uintptr_t>(pshadowformat);
        mem::Patch(std::bit_cast<void*>(var + 0x2), arr1, sizeof(arr1));
    } else {
        logger(static_cast<const char*>("pshadowformat not found"));
    }

    void* pshadowholes = nullptr;
    const char* shadowholebyte = "c7 87 ?? ?? ?? ?? ?? ?? ?? ?? c7 87 ?? ?? ?? ?? ?? ?? ?? ?? 48 83 c4 ?? 5f c3 cc cc cc cc cc cc cc";
    mem::PatternScan(shadowholebyte, pshadowholes);
    if (pshadowholes) {
        const unsigned char arr1[] = { 0x00, 0x00, 0x00, 0x00 };
        const uintptr_t var = std::bit_cast<uintptr_t>(pshadowholes);
        mem::Patch(std::bit_cast<void*>(var + 0x6), arr1, sizeof(arr1));
    } else {
        logger(static_cast<const char*>("pshadowholes not found"));
    }
    void* punusedshadow1 = nullptr;
    const char* unusedshadowbyte1 = "41 ff 50 ?? 48 8b 0d ?? ?? ?? ?? 4c 8d 8c 24";
    mem::PatternScan(unusedshadowbyte1, punusedshadow1);
    if (punusedshadow1) {
        const uintptr_t var = std::bit_cast<uintptr_t>(punusedshadow1);
        mem::Patch(std::bit_cast<void*>(var), mem::nop_4, sizeof(mem::nop_4));
    } else {
        logger(static_cast<const char*>("punusedshadow1 not found"));
    }
    void* punusedshadow2 = nullptr;
    const char* unusedshadowbyte2 = "ff 90 ?? ?? ?? ?? 48 8b 0d ?? ?? ?? ?? 4c 8d 4c 24";
    mem::PatternScan(unusedshadowbyte2, punusedshadow2);
    if (punusedshadow2) {
        const uintptr_t var = std::bit_cast<uintptr_t>(punusedshadow2);
        mem::Patch(std::bit_cast<void*>(var), mem::nop_6, sizeof(mem::nop_6));
    } else {
        logger(static_cast<const char*>("punusedshadow2 not found"));
    }
    // end of misc patches

    // Main thread and render thread hotspots
    // void* pHotspot1 = nullptr;
    // const char* hotspotbyte1 = "74 ?? 0f b6 c1 4c 8d 4c 24";
    // mem::PatternScan(hotspotbyte1, pHotspot1);
    // if (pHotspot1) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot1);
    //     mem::Patch(std::bit_cast<void*>(var), mem::jmp, sizeof(mem::jmp));
    // } else {
    //     logger(static_cast<const char*>("pHotspot1 is not found"));
    // }
    // void* pHotspot2 = nullptr;
    // const char* hotspotbyte2 = "74 ?? 0f 1f 40 ?? 0f 1f 84 00 ?? ?? ?? ?? 48 8d 4b ?? 48 8d 15";
    // mem::PatternScan(hotspotbyte2, pHotspot2);
    // if (pHotspot1) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot2);
    //     mem::Patch(std::bit_cast<void*>(var), mem::jmp, sizeof(mem::jmp));
    // } else {
    //     logger(static_cast<const char*>("pHotspot2 is not found"));
    // }
    // void* pHotspot3 = nullptr;
    // const char* hotspotbyte3 = "7E ?? 48 8B 89 ?? ?? ?? ?? 4C 8D 8B";
    // mem::PatternScan(hotspotbyte3, pHotspot3);
    // if (pHotspot3) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot3);
    //     mem::Patch(std::bit_cast<void*>(var), mem::jmp, sizeof(mem::jmp));
    // } else {
    //     logger(static_cast<const char*>("pHotspot3 is not found"));
    // }
    // void* pHotspot4 = nullptr;
    // const char* hotspotbyte4 = "7e ?? 48 8b 8b ?? ?? ?? ?? 48 8d 83";
    // mem::PatternScan(hotspotbyte4, pHotspot4);
    // if (pHotspot4) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot4);
    //     mem::Patch(std::bit_cast<void*>(var), mem::jmp, sizeof(mem::jmp));
    // } else {
    //     logger(static_cast<const char*>("pHotspot4 is not found"));
    // }
    // void* pHotspot5 = nullptr;
    // const char* hotspotbyte5 = "0f 84 ?? ?? ?? ?? 41 80 e6";
    // mem::PatternScan(hotspotbyte5, pHotspot5);
    // if (pHotspot5) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot5);
    //     mem::Patch(std::bit_cast<void*>(var), mem::jmpfar, sizeof(mem::jmpfar));
    // } else {
    //     logger(static_cast<const char*>("pHotspot5 is not found"));
    // }

    // void* pHotspot6 = nullptr;
    // const char* hotspotbyte6 = "3b c2 73 ?? 48 83 c1 ?? 48 8d 54 24";
    // mem::PatternScan(hotspotbyte6, pHotspot6);
    // if (pHotspot6) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot6);
    //     mem::Patch(std::bit_cast<void*>(var), mem::memcpy_4b, sizeof(mem::memcpy_4b));
    //     mem::Patch(std::bit_cast<void*>(var + 0x8), mem::nop_19, sizeof(mem::nop_19));
    // } else {
    //     logger(static_cast<const char*>("pHotspot6 is not found"));
    // }
    // // check if supported avx2 add avx512
    // if (mem::data.flags[CPU_FEATURE_AVX]) {
    //     void* pHotspot7 = nullptr;
    //        const char* hotspotbyte7 = "44 2B CB 48 8B CB";
    //        mem::PatternScan(hotspotbyte7, pHotspot7);
    //        if (pHotspot7) {
    //            uintptr_t var = std::bit_cast<uintptr_t>(pHotspot7);
    //            mem::Patch(std::bit_cast<void*>(var), mem::memcpy_64b_avx2, sizeof(mem::memcpy_64b_avx2));
    //         mem::Patch(std::bit_cast<void*>(var + 0x1f), mem::nop_3, sizeof(mem::nop_3));
    //        } else {
    //            logger(static_cast<const char*>("pHotspot7 is not found"));
    //        }
    // }

    // // try loop
    // // 48 83 c1 ?? 44 8b c3
    // // check for lowest r8 sz
    // void* pHotspot8 = nullptr;
    // const char* hotspotbyte8 = "e8 ?? ?? ?? ?? 48 8b 7c 24 ?? 40 38 ab";
    // mem::PatternScan(hotspotbyte8, pHotspot8);
    // if (pHotspot8) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot8);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_5, sizeof(mem::nop_5));
    // } else {
    //     logger(static_cast<const char*>("pHotspot8 is not found"));
    // }

    // void* pHotspot9 = nullptr;
    // const char* hotspotbyte9 = "41 b8 ?? ?? ?? ?? 49 8b d1 41 89 47";
    // mem::PatternScan(hotspotbyte9, pHotspot9);
    // if (pHotspot9) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot9);
    //     mem::Patch(std::bit_cast<void*>(var), mem::memcpy_2b_extra, sizeof(mem::memcpy_2b_extra));
    //     mem::Patch(std::bit_cast<void*>(var + 0x10), mem::nop_18, sizeof(mem::nop_18));
    // } else {
    //     logger(static_cast<const char*>("pHotspot9 is not found"));
    // }

    // void* pHotspot10 = nullptr;
    // const char* hotspotbyte10 = "49 8d 57 ?? 48 03 d1 41 b8 ?? ?? ?? ?? 8d 41 ?? 48 8d 8c 24";
    // mem::PatternScan(hotspotbyte10, pHotspot10);
    // if (pHotspot10) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot10);
    //     mem::Patch(std::bit_cast<void*>(var), mem::memcpy_4b_extra, sizeof(mem::memcpy_4b_extra));
    //     mem::Patch(std::bit_cast<void*>(var + 0x13), mem::nop_14, sizeof(mem::nop_14));
    // } else {
    //     logger(static_cast<const char*>("pHotspot10 is not found"));
    // }

    // void* pHotspot11 = nullptr;
    // const char* hotspotbyte11 = "48 8d 53 ?? 41 8b c0";
    // mem::PatternScan(hotspotbyte11, pHotspot11);
    // if (pHotspot11) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot11);
    //     mem::Patch(std::bit_cast<void*>(var), mem::memcpy_4b_extra2, sizeof(mem::memcpy_4b_extra2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x9), mem::nop_17, sizeof(mem::nop_17));
    // } else {
    //     logger(static_cast<const char*>("pHotspot11 is not found"));
    // }

    // // "g_EmissiveTex", "g_DiffuseTex", "g_DiffuseVolumeTex", "g_SpecularTex", "g_NormalTex"
    // void* pHotspot12 = nullptr;
    // const char* hotspotbyte12 = "48 8D 15 ?? ?? ?? ?? 48 8D 4B ?? E8 ?? ?? ?? ?? 85 C0 75 ?? 8B 43 ?? 89 44 24 ?? 48 8D 15 ?? ?? ?? ?? 48 8D 4B ?? E8 ?? ?? ?? ?? 85 C0 75 ?? 8B 43 ?? 89 44 24 ?? 48 8D 15 ?? ?? ?? ?? 48 8D 4B ?? E8 ?? ?? ?? ?? 85 C0 75 ?? 8B 43 ?? 89 44 24 ?? 48 8D 15 ?? ?? ?? ?? 48 8D 4B ?? E8 ?? ?? ?? ?? 85 C0 75 ?? 8B 43";
    // mem::PatternScan(hotspotbyte12, pHotspot12);
    // if (pHotspot12) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot12);
    //     mem::Patch(std::bit_cast<void*>(var), mem::emissive_loop, sizeof(mem::emissive_loop));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1B), mem::diffuse_loop, sizeof(mem::diffuse_loop));
    //     mem::Patch(std::bit_cast<void*>(var + 0x36), mem::diffusevolume_loop, sizeof(mem::diffusevolume_loop));
    //     mem::Patch(std::bit_cast<void*>(var + 0x51), mem::specular_loop, sizeof(mem::specular_loop));
    //     mem::Patch(std::bit_cast<void*>(var + 0x6C), mem::normal_loop, sizeof(mem::normal_loop));
    // } else {
    //     logger(static_cast<const char*>("pHotspot12 is not found"));
    // }

    // // "g_EmissivePower", "g_EmissivePowerRange", "g_EmissiveAniSpeed", "g_EmissiveColor"
    // void* pHotspot13 = nullptr;
    // const char* hotspotbyte13 = "48 8d 15 ?? ?? ?? ?? 48 8d 4b ?? e8 ?? ?? ?? ?? 85 c0 75 ?? f3 0f 10 03 f3 0f 11 44 24 ?? eb ?? 48 8d 15 ?? ?? ?? ?? 48 8d 4b ?? e8 ?? ?? ?? ?? 85 c0 75 ?? f3 0f 10 03 f3 0f 11 44 24 ?? eb ?? 48 8d 15 ?? ?? ?? ?? 48 8d 4b ?? e8 ?? ?? ?? ?? 85 c0 75 ?? f3 0f 10 03";
    // mem::PatternScan(hotspotbyte13, pHotspot13);
    // if (pHotspot13) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot13);
    //     mem::Patch(std::bit_cast<void*>(var), mem::stricmp_shader, sizeof(mem::stricmp_shader));
    // } else {
    //     logger(static_cast<const char*>("pHotspot13 is not found"));
    // }
    // void* pHotspot14 = nullptr;
    // const char* hotspotbyte14 = "0f 84 ?? ?? ?? ?? 66 90 0f 10 03";
    // mem::PatternScan(hotspotbyte14, pHotspot14);
    // if (pHotspot14) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot14);
    //     mem::Patch(std::bit_cast<void*>(var), mem::jmpfar, sizeof(mem::jmpfar));
    // } else {
    //     logger(static_cast<const char*>("pHotspot14 is not found"));
    // }
    // // void* pHotspot15 = nullptr;
    // // const char* hotspotbyte15 = "0F 85 CF 00 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C";
    // // mem::PatternScan(hotspotbyte15, pHotspot15);
    // // if (pHotspot15) {
    // //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot15);
    // //     mem::Patch(std::bit_cast<void*>(var), mem::jmpfar, sizeof(mem::jmpfar));
    // // }
    // // void* pHotspot16 = nullptr;
    // // const char* hotspotbyte16 = "75 2F 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C";
    // // mem::PatternScan(hotspotbyte16, pHotspot16);
    // // if (pHotspot16) {
    // //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot16);
    // //     mem::Patch(std::bit_cast<void*>(var), mem::jmp, sizeof(mem::jmp));
    // // }
    // void* pHotspot17 = nullptr;
    // const char* hotspotbyte17 = "33 D2 41 B8 00 10 00 00 48 8D 8D A0 00 00 00";
    // mem::PatternScan(hotspotbyte17, pHotspot17);
    // if (pHotspot17) {
    //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot17);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_10, sizeof(mem::nop_10));
    //     mem::Patch(std::bit_cast<void*>(var + 0xA), mem::nop_10, sizeof(mem::nop_10));
    // } else {
    //     logger(static_cast<const char*>("pHotspot17 is not found"));
    // }
    // // void* pHotspot18 = nullptr;
    // // const char* hotspotbyte18 = "48 63 C7 48 69 F0 3C 01 00 00 49 03 B5 D0 02 00 00 74 35 48 8D 54 24 60 48 83 7D A0 32 48 0F 47 55 98 48 8B CE E8 ?? ?? ?? ?? 48 85 C0 74 19 BA 5C 00 00 00 48 8B C8 E8 ?? ?? ?? ?? 4C 8B F0 48 85 C0 0F 85 EF 00 00 00 FF C7 41 3B FF 7C B1";
    // // mem::PatternScan(hotspotbyte18, pHotspot18);
    // // if (pHotspot18) {
    // //     const unsigned char strstrloop[] = { 0x4D, 0x8B, 0xAD, 0xD0, 0x02, 0x00, 0x00, 0x44, 0x8B, 0x4C, 0x24, 0x63, 0x49, 0x8B, 0xF5, 0x45, 0x39, 0x4D, 0x14, 0x74, 0x21, 0x45, 0x39, 0x4D, 0x04, 0x74, 0x12, 0x49, 0x81, 0xC5, 0x3C, 0x01, 0x00, 0x00, 0x41, 0x83, 0xEF, 0x01, 0x45, 0x85, 0xFF, 0x75, 0xE1, 0xEB, 0x22, 0x4D, 0x8D, 0x75, 0x08, 0xE9, 0x01, 0x01, 0x00, 0x00, 0x4D, 0x8D, 0x75, 0x19, 0x41, 0x81, 0xF9, 0x6B, 0x5F, 0x6E, 0x70, 0x74, 0x04, 0x49, 0x83, 0xC6, 0x02, 0xE9, 0xEB, 0x00, 0x00, 0x00, 0x0f, 0x1f, 0x00 };

    // //     uintptr_t var = std::bit_cast<uintptr_t>(pHotspot18);
    // //     mem::Patch(std::bit_cast<void*>(var), strstrloop, sizeof(strstrloop));
    // // } else {
    // //     logger(static_cast<const char*>("pHotspot18 is not found"));
    // // }
    // void* pHotspot19 = nullptr;
    // const char* hotspotbyte19 = "48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 85 14 01 00 00";
    // mem::PatternScan(hotspotbyte19, pHotspot19);
    // if (pHotspot19) {
    //     const unsigned char arr[] = { 0x41, 0x81, 0x7F, 0x03, 0x62, 0x6F, 0x78, 0x63 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot19);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(var + 0x9), arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot19 is not found"));
    // }

    // void* pHotspot20 = nullptr;
    // const char* hotspotbyte20 = "48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 10 F3 0F 10 45 E0 F3 0F 11 44 24 60 E9 F4 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 10 F3 0F 10 45 E0 F3 0F 11 44 24 64 E9 D0 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 0F 85 B8 01 00 00 F3 0F 10 45 E0 F3 0F 11 44 24 50";
    // mem::PatternScan(hotspotbyte20, pHotspot20);
    // if (pHotspot20) {
    //     static constexpr unsigned char arr[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x8B, 0x45, 0xA1, 0x3D, 0x53, 0x70, 0x65, 0x63, 0x75, 0x10, 0xF3, 0x0F, 0x10, 0x45, 0xE0, 0xF3, 0x0F, 0x11, 0x44, 0x24, 0x60, 0xE9, 0xF4, 0x01, 0x00, 0x00, 0x66, 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x47, 0x6C, 0x6F, 0x73, 0x75, 0x10, 0xF3, 0x0F, 0x10, 0x45, 0xE0, 0xF3, 0x0F, 0x11, 0x44, 0x24, 0x64, 0xE9, 0xD0, 0x01, 0x00, 0x00, 0x66, 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x53, 0x74, 0x72, 0x65, 0x0F, 0x85, 0xB8, 0x01, 0x00, 0x00 };
    //     mem::Patch(pHotspot20, arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot20 is not found"));
    // }
    // void* pHotspot21 = nullptr;
    // const char* hotspotbyte21 = "48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 85 F2 00 00 00";
    // mem::PatternScan(hotspotbyte21, pHotspot21);
    // if (pHotspot21) {
    //     const unsigned char arr[] = { 0x41, 0x81, 0x7F, 0x01, 0x70, 0x69, 0x6E, 0x65 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot21);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(var + 0x9), arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot21 is not found"));
    // }
    // void* pHotspot22 = nullptr;
    // const char* hotspotbyte22 = "48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 85 4B 02 00 00";
    // mem::PatternScan(hotspotbyte22, pHotspot22);
    // if (pHotspot22) {
    //     const unsigned char arr[] = { 0x41, 0x81, 0x7F, 0x01, 0x6E, 0x74, 0x6F, 0x6F };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot22);
    //     mem::Patch(std::bit_cast<void*>(var), mem::nop_9, sizeof(mem::nop_9));
    //     mem::Patch(std::bit_cast<void*>(var + 0x9), arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot22 is not found"));
    // }
    // void* pHotspot23 = nullptr;
    // const char* hotspotbyte23 = "E8 ?? ?? ?? ?? 85 C0 75 20 F3 0F 10 45 F7 F3 0F 10 4D FB F3 0F 11 45 17 F3 0F 10 45 FF F3 0F 11 45 1F F3 0F 11 4D 1B EB 19 48 8D 15 ?? ?? ?? ?? 48 8D 4D B3 E8 ?? ?? ?? ?? 85 C0 75 05";
    // mem::PatternScan(hotspotbyte23, pHotspot23);
    // if (pHotspot23) {
    //     const unsigned char arr1[] = { 0x81, 0x79, 0x06, 0x65, 0x70, 0x74, 0x68 };
    //     const unsigned char arr2[] = { 0x81, 0x79, 0x06, 0x44, 0x65, 0x70, 0x74 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot23);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x29), mem::nop_11, sizeof(mem::nop_11));
    //     mem::Patch(std::bit_cast<void*>(var + 0x34), arr2, sizeof(arr2));
    // } else {
    //     logger(static_cast<const char*>("pHotspot23 is not found"));
    // }

    // void* pHotspot24 = nullptr;
    // const char* hotspotbyte24 = "48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 D8 6B 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 C1 6B 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 C3 69 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 AC 69 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 85 D5 01 00 00";
    // mem::PatternScan(hotspotbyte24, pHotspot24);
    // if (pHotspot24) {
    //     const unsigned char arr1[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x0C, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x6F, 0x6C, 0x6C, 0x2E };
    //     const unsigned char arr2[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x0D, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x6C, 0x6C, 0x72, 0x69 };
    //     const unsigned char arr3[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x12, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x69, 0x6E, 0x67, 0x2E };
    //     const unsigned char arr4[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x13, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x6E, 0x67, 0x72, 0x69 };
    //     const unsigned char arr5[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x0D, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x76, 0x65, 0x75, 0x76 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot24);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x17), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x2E), arr3, sizeof(arr3));
    //     mem::Patch(std::bit_cast<void*>(var + 0x45), arr4, sizeof(arr4));
    //     mem::Patch(std::bit_cast<void*>(var + 0x5C), arr5, sizeof(arr5));
    // } else {
    //     logger(static_cast<const char*>("pHotspot24 is not found"));
    // }
    // void* pHotspot25 = nullptr;
    // const char* hotspotbyte25 = "48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 85 74 01 00 00";
    // mem::PatternScan(hotspotbyte25, pHotspot25);
    // if (pHotspot25) {
    //     const unsigned char arr[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x09, 0x65, 0x73, 0x70, 0x65 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot25);
    //     mem::Patch(std::bit_cast<void*>(var), arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot25 is not found"));
    // }
    // void* pHotspot26 = nullptr;
    // const char* hotspotbyte26 = "48 8d 15 ?? ?? ?? ?? 48 8d 4d ?? e8 ?? ?? ?? ?? 85 c0 75 ?? 4c 8d 45 ?? 48 8d 55 ?? c6 44 24";
    // mem::PatternScan(hotspotbyte26, pHotspot26);
    // if (pHotspot26) {
    //     const unsigned char arr[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9E, 0x52, 0x69, 0x6D, 0x43 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot26);
    //     mem::Patch(std::bit_cast<void*>(var), arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot26 is not found"));
    // }
    // void* pHotspot27 = nullptr;
    // const char* hotspotbyte27 = "48 8d 57 ?? e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 4d 8b 06 ff c6";
    // mem::PatternScan(hotspotbyte27, pHotspot27);
    // if (pHotspot27) {
    //     const unsigned char arr[] = { 0x0F, 0x1F, 0x40, 0x00, 0x81, 0x7F, 0x16, 0x44, 0x69, 0x66, 0x66 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot27);
    //     mem::Patch(std::bit_cast<void*>(var), arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot27 is not found"));
    // }
    // void* pHotspot28 = nullptr;
    // const char* hotspotbyte28 = "48 8d 57 ?? e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 4d 8b 06 ff c5";
    // mem::PatternScan(hotspotbyte28, pHotspot28);
    // if (pHotspot28) {
    //     const unsigned char arr[] = { 0x0F, 0x1F, 0x40, 0x00, 0x81, 0x7F, 0x16, 0x41, 0x6D, 0x62, 0x69 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot28);
    //     mem::Patch(std::bit_cast<void*>(var), arr, sizeof(arr));
    // } else {
    //     logger(static_cast<const char*>("pHotspot28 is not found"));
    // }
    // void* pHotspot29 = nullptr;
    // const char* hotspotbyte29 = "48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84";
    // mem::PatternScan(hotspotbyte29, pHotspot29);
    // if (pHotspot29) {
    //     const unsigned char arr1[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x0F, 0x6C, 0x6F, 0x72, 0x2E };
    //     const unsigned char arr2[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x0C, 0x69, 0x76, 0x65, 0x63 };
    //     const unsigned char arr3[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x0D, 0x74, 0x65, 0x78, 0x2E };
    //     const unsigned char arr4[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x0C, 0x69, 0x76, 0x65, 0x76 };
    //     const unsigned char arr5[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x02, 0x74, 0x65, 0x72, 0x5F };
    //     const unsigned char arr6[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x02, 0x74, 0x65, 0x72, 0x2E };
    //     const unsigned char arr7[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x3F, 0x62, 0x67, 0x5F, 0x77 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot29);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x17), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x2E), arr3, sizeof(arr3));
    //     mem::Patch(std::bit_cast<void*>(var + 0x45), arr4, sizeof(arr4));
    //     mem::Patch(std::bit_cast<void*>(var + 0x5C), arr5, sizeof(arr5));
    //     mem::Patch(std::bit_cast<void*>(var + 0x73), arr6, sizeof(arr6));
    //     mem::Patch(std::bit_cast<void*>(var + 0x8A), arr7, sizeof(arr7));
    // } else {
    //     logger(static_cast<const char*>("pHotspot29 is not found"));
    // }
    // void* pHotspot30 = nullptr;
    // const char* hotspotbyte30 = "48 8d 15 ?? ?? ?? ?? 48 8b cb e8 ?? ?? ?? ?? 85 c0 74 ?? 48 8d 15 ?? ?? ?? ?? 48 8b cb e8 ?? ?? ?? ?? 85 c0 74 ?? 48 8d 15 ?? ?? ?? ?? 48 8b cb e8 ?? ?? ?? ?? 85 c0 74 ?? 48 8d 15 ?? ?? ?? ?? 48 8b cb e8 ?? ?? ?? ?? 85 c0 75 ?? 89 3d";
    // mem::PatternScan(hotspotbyte30, pHotspot30);
    // if (pHotspot30) {
    //     const unsigned char arr1[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7B, 0x0C, 0x6F, 0x6C, 0x6C, 0x2E };
    //     const unsigned char arr2[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7B, 0x0C, 0x6F, 0x6C, 0x6C, 0x72 };
    //     const unsigned char arr3[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7B, 0x12, 0x69, 0x6E, 0x67, 0x2E };
    //     const unsigned char arr4[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7B, 0x12, 0x69, 0x6E, 0x67, 0x72 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot30);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x13), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x26), arr3, sizeof(arr3));
    //     mem::Patch(std::bit_cast<void*>(var + 0x39), arr4, sizeof(arr4));
    // } else {
    //     logger(static_cast<const char*>("pHotspot30 not found"));
    // }
    // void* pHotspot31 = nullptr;
    // const char* hotspotbyte31 = "48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 85 ?? ?? ?? ?? 0f 28 05 ?? ?? ?? ?? 0f 11 85 ?? ?? ?? ?? 49 8b ce e8 ?? ?? ?? ?? 48 8b d8 49 8b ce e8 ?? ?? ?? ?? 48 8b f8 48 3b d8 0f 84 ?? ?? ?? ?? 0f 1f 80";
    // mem::PatternScan(hotspotbyte31, pHotspot31);
    // if (pHotspot31) {
    //     const unsigned char arr1[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x01, 0x61, 0x69, 0x6E, 0x64 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot31);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    // } else {
    //     logger(static_cast<const char*>("pHotspot31 not found"));
    // }
    // void* pHotspot32 = nullptr;
    // const char* hotspotbyte32 = "48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 85 ?? ?? ?? ?? 49 8b 7e ?? 49 8b 1e 48 3b df 0f 84 ?? ?? ?? ?? 0f 10 13 0f 29 55 ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 66 48 0f 7e d0 48 c1 e8 ?? 83 f8 ?? 75 ?? 48 8d 15 ?? ?? ?? ?? 48 8d 4d ?? e8 ?? ?? ?? ?? 85 c0 75 ?? c6 44 24 ?? ?? c7 44 24 ?? ?? ?? ?? ?? 44 8b 4d ?? 41 b0 ?? 48 8d 15 ?? ?? ?? ?? 48 8b ce e8 ?? ?? ?? ?? eb ?? 83 7d ?? ?? 75 ?? 48 8d 15 ?? ?? ?? ?? 48 8d 4d ?? e8 ?? ?? ?? ?? 85 c0 75 ?? 33 c0";
    // mem::PatternScan(hotspotbyte32, pHotspot32);
    // if (pHotspot32) {
    //     const unsigned char arr1[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x04, 0x6F, 0x78, 0x61, 0x75 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot32);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    // } else {
    //     logger(static_cast<const char*>("pHotspot32 not found"));
    // }
    // void* pHotspot33 = nullptr;
    // const char* hotspotbyte33 = "48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 85 ?? ?? ?? ?? 49 8b ce e8 ?? ?? ?? ?? 48 8b d8 49 8b ce e8 ?? ?? ?? ?? 48 8b f8 48 3b d8 0f 84 ?? ?? ?? ?? 0f 1f 40 ?? 0f 1f 84 00 ?? ?? ?? ?? 0f 10 13 0f 29 55 ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 66 48 0f 7e d0 48 c1 e8 ?? 83 f8 ?? 0f 85";
    // mem::PatternScan(hotspotbyte33, pHotspot33);
    // if (pHotspot33) {
    //     const unsigned char arr1[] = { 0x0F, 0x1F, 0x40, 0x00, 0x41, 0x8B, 0x07, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x63, 0x65, 0x6C, 0x6C };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot33);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    // } else {
    //     logger(static_cast<const char*>("pHotspot33 not found"));
    // }
    // void* pHotspot34 = nullptr;
    // const char* hotspotbyte34 = "48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 85 ?? ?? ?? ?? 49 8b ce e8 ?? ?? ?? ?? 48 8b d8 49 8b ce e8 ?? ?? ?? ?? 48 8b f8 48 3b d8 0f 84 ?? ?? ?? ?? 0f 1f 40 ?? 0f 10 13 0f 29 55 ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 0f 10 43 ?? 0f 29 45 ?? 0f 10 4b ?? 0f 29 4d ?? 66 48 0f 7e d0 48 c1 e8 ?? 83 f8 ?? 0f 85 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 48 8d 4d ?? e8 ?? ?? ?? ?? 85 c0 75 ?? 41 b9";
    // mem::PatternScan(hotspotbyte34, pHotspot34);
    // if (pHotspot34) {
    //     const unsigned char arr1[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x08, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x69, 0x73, 0x70, 0x65 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot34);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    // } else {
    //     logger(static_cast<const char*>("pHotspot34 not found"));
    // }
    // void* pHotspot35 = nullptr;
    // const char* hotspotbyte35 = "48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 CF 4E 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 B8 4E 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 25 4D 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 0E 4D 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 84 F7 4C 00 00 48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0";
    // mem::PatternScan(hotspotbyte35, pHotspot35);
    // if (pHotspot35) {
    //     const unsigned char arr1[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x14, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x63, 0x61, 0x6C, 0x73 };
    //     const unsigned char arr2[] = { 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x63, 0x61, 0x6C, 0x6E };
    //     const unsigned char arr3[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x03, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x74, 0x72, 0x65, 0x65 };
    //     const unsigned char arr4[] = { 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x66, 0x6F, 0x6C, 0x69 };
    //     const unsigned char arr5[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x13, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x74, 0x72, 0x65, 0x65 };
    //     const unsigned char arr6[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x01, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x61, 0x69, 0x6E, 0x66 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot35);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x17), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x2E), arr3, sizeof(arr3));
    //     mem::Patch(std::bit_cast<void*>(var + 0x45), arr4, sizeof(arr4));
    //     mem::Patch(std::bit_cast<void*>(var + 0x5C), arr5, sizeof(arr5));
    //     mem::Patch(std::bit_cast<void*>(var + 0x73), arr6, sizeof(arr6));
    // } else {
    //     logger(static_cast<const char*>("pHotspot35 not found"));
    // }
    // void* pHotspot36 = nullptr;
    // const char* hotspotbyte36 = "48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 29 F3 0F 10 45 E0 F3 0F 11 44 24 30 48 C7 44 24 34 00 00 00 00 89 44 24 3C 4C 8D 44 24 30 48 8D 15 ?? ?? ?? ?? E9 B3 00 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 31 F3 0F 10 45 E0 F3 0F 11 44 24 60 48 C7 44 24 64 00 00 00 00 89 44 24 6C 41 B9 01 00 00 00 44 88 4C 24 20 4C 8D 44 24 60 48 8D 15 ?? ?? ?? ?? EB 79 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0";
    // mem::PatternScan(hotspotbyte36, pHotspot36);
    // if (pHotspot36) {
    //     const unsigned char arr1[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9E, 0x52, 0x69, 0x6D, 0x50 };
    //     const unsigned char arr2[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9C, 0x67, 0x5F, 0x42, 0x75 };
    //     const unsigned char arr3[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA4, 0x77, 0x65, 0x72, 0x00 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot36);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x3D), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x82), arr3, sizeof(arr3));
    // } else {
    //     logger(static_cast<const char*>("pHotspot36 not found"));
    // }
    // void* pHotspot37 = nullptr;
    // const char* hotspotbyte37 = "48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 0D F3 0F 10 45 E0 F3 0F 11 85 20 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 0D F3 0F 10 45 E0 F3 0F 11 85 24 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 0D F3 0F 10 45 E0 F3 0F 11 85 28 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0";
    // mem::PatternScan(hotspotbyte37, pHotspot37);
    // if (pHotspot37) {
    //     const unsigned char arr1[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA6, 0x65, 0x65, 0x64, 0x55 };
    //     const unsigned char arr2[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA6, 0x65, 0x65, 0x64, 0x56 };
    //     const unsigned char arr3[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA1, 0x6F, 0x6C, 0x6C, 0x54 };
    //     const unsigned char arr4[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9C, 0x67, 0x5F, 0x66, 0x46 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot37);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x21), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x42), arr3, sizeof(arr3));
    //     mem::Patch(std::bit_cast<void*>(var + 0x63), arr4, sizeof(arr4));
    // } else {
    //     logger(static_cast<const char*>("pHotspot37 not found"));
    // }
    // void* pHotspot38 = nullptr;
    // const char* hotspotbyte38 = "48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 12 F3 0F 10 45 E0 F3 0F 11 85 10 01 00 00 E9 DA 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 12 F3 0F 10 45 E0 F3 0F 11 85 14 01 00 00 E9 B4 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8D 4D 9C E8 ?? ?? ?? ?? 85 C0 75 12 F3 0F 10 45 E0 F3 0F 11 85 18 01 00 00 E9 8E 01 00 00";
    // mem::PatternScan(hotspotbyte38, pHotspot38);
    // if (pHotspot38) {
    //     const unsigned char arr1[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9D, 0x5F, 0x43, 0x4E, 0x53 };
    //     const unsigned char arr2[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9C, 0x67, 0x5F, 0x4D, 0x44 };
    //     const unsigned char arr3[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9C, 0x67, 0x5F, 0x43, 0x65 };
    //     const unsigned char arr4[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9D, 0x5F, 0x43, 0x4E, 0x42 };
    //     const unsigned char arr5[] = { 0x66, 0x66, 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA3, 0x72, 0x74, 0x53, 0x63 };
    //     const unsigned char arr6[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA3, 0x72, 0x74, 0x53, 0x70 };
    //     const unsigned char arr7[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9C, 0x67, 0x5F, 0x4C, 0x6F };
    //     const unsigned char arr8[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0x9C, 0x67, 0x5F, 0x48, 0x69 };
    //     const unsigned char arr9[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA5, 0x54, 0x65, 0x78, 0x44 };
    //     const unsigned char arr10[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA5, 0x54, 0x65, 0x78, 0x42 };
    //     const unsigned char arr11[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA5, 0x54, 0x65, 0x78, 0x54 };
    //     const unsigned char arr12[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA3, 0x65, 0x6E, 0x74, 0x53 };
    //     const unsigned char arr13[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA3, 0x65, 0x6E, 0x74, 0x4F };
    //     const unsigned char arr14[] = { 0x66, 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x7D, 0xA0, 0x6C, 0x6F, 0x72, 0x50 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot38);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x26), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x4C), arr3, sizeof(arr3));
    //     mem::Patch(std::bit_cast<void*>(var + 0x72), arr4, sizeof(arr4));
    //     mem::Patch(std::bit_cast<void*>(var + 0x98), arr5, sizeof(arr5));
    //     mem::Patch(std::bit_cast<void*>(var + 0xBE), arr6, sizeof(arr6));
    //     mem::Patch(std::bit_cast<void*>(var + 0xE4), arr7, sizeof(arr7));
    //     mem::Patch(std::bit_cast<void*>(var + 0x10A), arr8, sizeof(arr8));
    //     mem::Patch(std::bit_cast<void*>(var + 0x130), arr9, sizeof(arr9));
    //     mem::Patch(std::bit_cast<void*>(var + 0x156), arr10, sizeof(arr10));
    //     mem::Patch(std::bit_cast<void*>(var + 0x17C), arr11, sizeof(arr11));
    //     mem::Patch(std::bit_cast<void*>(var + 0x19F), arr12, sizeof(arr12));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1C0), arr13, sizeof(arr13));
    //     mem::Patch(std::bit_cast<void*>(var + 0x1E1), arr14, sizeof(arr14));
    // } else {
    //     logger(static_cast<const char*>("pHotspot38 not found"));
    // }
    // void* pHotspot39 = nullptr;
    // const char* hotspotbyte39 = "48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 85 ?? ?? ?? ?? 49 8b ce e8 ?? ?? ?? ?? 4c 8b f8 49 8b ce e8 ?? ?? ?? ?? 4c 8b f0 4c 3b f8 0f 84 ?? ?? ?? ?? f3 44 0f 10 05 ?? ?? ?? ?? f3 44 0f 10 1d ?? ?? ?? ?? f3 0f 10 3d ?? ?? ?? ?? f3 44 0f 10 15 ?? ?? ?? ?? 0f 1f 40";
    // mem::PatternScan(hotspotbyte39, pHotspot39);
    // if (pHotspot39) {
    //     const unsigned char arr1[] = { 0x0F, 0x1F, 0x00, 0x41, 0x8B, 0x47, 0x17, 0x0D, 0x20, 0x20, 0x20, 0x20, 0x3D, 0x68, 0x65, 0x61, 0x64 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot39);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    // } else {
    //     logger(static_cast<const char*>("pHotspot39 not found"));
    // }
    // void* pHotspot40 = nullptr;
    // const char* hotspotbyte40 = "48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 84 ?? ?? ?? ?? 48 8d 15 ?? ?? ?? ?? 49 8b cf e8 ?? ?? ?? ?? 85 c0 0f 85 ?? ?? ?? ?? 0f 57 c0 0f 11 85 ?? ?? ?? ?? 0f 28 0d";
    // mem::PatternScan(hotspotbyte40, pHotspot40);
    // if (pHotspot40) {
    //     const unsigned char arr1[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x09, 0x6F, 0x6C, 0x6C, 0x2E };
    //     const unsigned char arr2[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x09, 0x6F, 0x6C, 0x6C, 0x74 };
    //     const unsigned char arr3[] = { 0x66, 0x2E, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x3F, 0x6C, 0x69, 0x6E, 0x65 };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot40);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    //     mem::Patch(std::bit_cast<void*>(var + 0x17), arr2, sizeof(arr2));
    //     mem::Patch(std::bit_cast<void*>(var + 0x2E), arr3, sizeof(arr3));
    // } else {
    //     logger(static_cast<const char*>("pHotspot40 not found"));
    // }
    // void* pHotspot41 = nullptr;
    // const char* hotspotbyte41 = "48 8D 15 ?? ?? ?? ?? 49 8B CF E8 ?? ?? ?? ?? 85 C0 0F 85 8D 01 00 00";
    // mem::PatternScan(hotspotbyte41, pHotspot41);
    // if (pHotspot41) {
    //     const unsigned char arr1[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x1A, 0x70, 0x73, 0x73, 0x2E };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot41);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    // } else {
    //     logger(static_cast<const char*>("pHotspot41 not found"));
    // }
    // void* pHotspot42 = nullptr;
    // const char* hotspotbyte42 = "{PATTERN}";
    // mem::PatternScan(hotspotbyte42, pHotspot42);
    // if (pHotspot42) {
    //     const unsigned char arr1[] = { 0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x81, 0x7F, 0x1A, 0x70, 0x73, 0x73, 0x2E };
    //     const uintptr_t var = std::bit_cast<uintptr_t>(pHotspot42);
    //     mem::Patch(std::bit_cast<void*>(var), arr1, sizeof(arr1));
    // } else {
    //     logger(static_cast<const char*>("pHotspot42 not found"));
    // }
}
//todo: fix crashes with newly added stuff (memset and crtsection)
