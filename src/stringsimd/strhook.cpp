#include <bit>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <emmintrin.h>
#include <libcpuid.h>
#include <smmintrin.h>
#include <vector>
#include <xmmintrin.h>

#include "polyhook2/Detour/x64Detour.hpp"
#include "polyhook2/PE/EatHook.hpp"

#include "strhook.hpp"
#include "strcasecmp.hpp"
#include "strchr.hpp"
#include "strrchr.hpp"
#include "strcmp.hpp"
#include "memcmp.hpp"
#include "../mem.hpp"
#include "../log.hpp"
#include "../pattern.hpp"
#include "strstr.hpp"

void* g_strstr = nullptr;
void* g_strcasecmp = nullptr;
void* g_strchr = nullptr;
void* g_strcmp = nullptr;
void* g_memcmp = nullptr;
void* g_memcpy = nullptr;
void* g_memset = nullptr;
void* g_strcpy = nullptr;
void* g_strrchr = nullptr;

std::vector<PLH::x64Detour*> g_detours;
std::unique_ptr<PLH::EatHook> m_msvcrt_memmove;
std::unique_ptr<PLH::EatHook> m_msvcrt_memcpy;
std::unique_ptr<PLH::EatHook> m_urctbase_memmove;
std::unique_ptr<PLH::EatHook> m_urctbase_memcpy;
std::unique_ptr<PLH::EatHook> m_msvcrt_memset;
std::unique_ptr<PLH::EatHook> m_urctbase_memset;
std::unique_ptr<PLH::EatHook> m_urctbase_memset2;

uint64_t testcb1 = 0ull;
uint64_t testcb2 = 0ull;
uint64_t testcb3 = 0ull;
uint64_t testcb4 = 0ull;
uint64_t testcb5 = 0ull;
uint64_t testcb6 = 0ull;
uint64_t testcb7 = 0ull;
uint64_t g_strstr_cb = 0ULL;
uint64_t g_strcasecmp_cb = 0ULL;
uint64_t g_strchr_cb = 0ULL;
uint64_t g_strrchr_cb = 0ULL;
uint64_t g_strcmp_cb = 0ULL;
uint64_t g_memcmp_cb = 0ULL;
uint64_t g_memcpy_cb = 0ULL;
uint64_t g_memset_cb = 0ULL;
uint64_t g_strcpycb = 0ULL;

HMODULE g_vcrt;
HMODULE g_msvcrt;
HMODULE g_ucrtbase;
HMODULE g_ntdll;

void* g_memmove_addr;
void* g_memset_addr;
void* g_memchr_addr;
void* g_memcpy_addr;

using memcpy_fn = void* (__cdecl*)(void*, const void*, size_t);
memcpy_fn memcpy_vcrt = nullptr;
using memmove_fn = void* (__cdecl*)(void*, const void*, size_t);
using memchr_fn = void* (__cdecl*)(const void *, int , size_t);
memmove_fn memmove_vcrt = (memmove_fn)memcpy_vcrt;
memchr_fn memchr_vcrt = nullptr;



void* __cdecl memmove_wrapper(void* dst, const void* src, size_t num) {
    if (dst == NULL || src == NULL || num == 0) {
        return dst;
    }
    return memcpy_vcrt(dst, src, num);
}
// Log logger4("H:\\memcmp.log");
__attribute((noinline))
void PatternScan2(const std::string& sig, void*& address, HMODULE mod) {
    auto memcpysz = mem::GetModuleSize(mod);
    void* regionStart = std::bit_cast<void*>(mod);
    const std::size_t regionSize = static_cast<std::size_t>(memcpysz);
    address = Pattern16::scan(regionStart, regionSize, sig);
}
const char* const s_rtlcopymem = "RtlCopyMemory";
const char* const s_rtlmovemem = "RtlMoveMemory";
const char* const s_memmove = "memmove";
const char* const s_memcpy = "memcpy";
const char* const s_memset = "memset";
const char* const s_memset2 = "o_memset";

void load_dll() {
    if (mem::data.flags[CPU_FEATURE_AVX]) {
           LoadLibraryA("vcruntime140.dll");
    g_vcrt = GetModuleHandleA("vcruntime140.dll");
    g_msvcrt = GetModuleHandleA("msvcrt.dll");
    g_ucrtbase = GetModuleHandleA("ucrtbase.dll");
    g_ntdll = GetModuleHandleA("ntdll.dll");
    if (g_vcrt) {
        g_memmove_addr = std::bit_cast<void*>(GetProcAddress(g_vcrt, s_memmove));

        // no need to check zen arch since its zen 3+ bug and it has ermsb
                 PatternScan2(memcpy_vcrun, g_memcpy_addr, g_vcrt);
        if (mem::data.vendor == VENDOR_AMD) {
                   if (g_memcpy_addr != nullptr) {
                       std::uintptr_t pMemcpy = std::bit_cast<std::uintptr_t>(g_memcpy_addr);
                       mem::Patch(std::bit_cast<void*>(pMemcpy + 0x151), mem::nop_22, sizeof(mem::nop_22));
                   }
        }

        memcpy_vcrt = reinterpret_cast<memcpy_fn>(g_memcpy_addr);

        g_memset_addr = std::bit_cast<void*>(GetProcAddress(g_vcrt, "memset"));
        g_memchr_addr = std::bit_cast<void*>(GetProcAddress(g_vcrt, "memchr"));
               memmove_vcrt = std::bit_cast<memmove_fn>(g_memmove_addr);
               memchr_vcrt = std::bit_cast<memchr_fn>(g_memchr_addr);
               m_msvcrt_memmove = std::make_unique<PLH::EatHook>(s_memmove, g_msvcrt, *std::bit_cast<uint64_t*>(&memmove_vcrt), std::bit_cast<uint64_t*>(&testcb1));
               m_msvcrt_memmove->hook();
               m_msvcrt_memcpy = std::make_unique<PLH::EatHook>(s_memcpy, g_msvcrt, *std::bit_cast<uint64_t*>(&memmove_vcrt), std::bit_cast<uint64_t*>(&testcb2));
               m_msvcrt_memcpy->hook();
               m_urctbase_memmove = std::make_unique<PLH::EatHook>(s_memmove, g_ucrtbase, *std::bit_cast<uint64_t*>(&memmove_vcrt), std::bit_cast<uint64_t*>(&testcb3));
               m_urctbase_memmove->hook();
               m_urctbase_memcpy = std::make_unique<PLH::EatHook>(s_memcpy, g_ucrtbase, *std::bit_cast<uint64_t*>(&memmove_vcrt), std::bit_cast<uint64_t*>(&testcb4));
               m_urctbase_memcpy->hook();
               m_msvcrt_memset = std::make_unique<PLH::EatHook>(s_memset, g_msvcrt, *std::bit_cast<uint64_t*>(&g_memset_addr), std::bit_cast<uint64_t*>(&testcb5));
               m_msvcrt_memset->hook();
               m_urctbase_memset = std::make_unique<PLH::EatHook>(s_memset, g_ucrtbase, *std::bit_cast<uint64_t*>(&g_memset_addr), std::bit_cast<uint64_t*>(&testcb6));
               m_urctbase_memset->hook();
               m_urctbase_memset2 = std::make_unique<PLH::EatHook>(s_memset2, g_ucrtbase, *std::bit_cast<uint64_t*>(&g_memset_addr), std::bit_cast<uint64_t*>(&testcb7));
               m_urctbase_memset2->hook();
    }

    }

}

errno_t __cdecl memstrcpy_s(char *  dest, rsize_t destsz, const char * src) {
    if (dest == NULL) {
        return EINVAL;
    }
    if (destsz == 0 || destsz > (static_cast<size_t>(-1)) >> 1) {
        return ERANGE;
    }
    if (src == NULL) {
        dest[0] = '\0';
        return EINVAL;
    }
    const char* null_terminator_pos = static_cast<const char*>(memchr_vcrt(src, '\0', destsz));
    if (null_terminator_pos != NULL) {
        const rsize_t src_len_with_null = static_cast<rsize_t>(null_terminator_pos - src) + 1;
        memcpy_vcrt(dest, src, src_len_with_null);
        return 0;
    } else {
        dest[0] = '\0';
        return ERANGE;
    }
}

// void show_function_address() {
//     // 1. Get the address of the function
//     // We use a union or a reinterpret_cast to bypass strict pointer-to-object rules
//     void* funcAddr = reinterpret_cast<void*>(custom_nt_memcpy);

//     // 2. Format the address into a hex string
//     std::wstringstream ss;
//     ss << L"The address of custom_nt_memcpy is: 0x"
//        << std::hex << std::uppercase << std::setw(sizeof(void*) * 2) << std::setfill(L'0')
//        << reinterpret_cast<uintptr_t>(funcAddr);

//     // 3. Display in MessageBox
//     MessageBoxW(NULL, ss.str().c_str(), L"Function Pointer Info", MB_OK | MB_ICONINFORMATION);
// }

namespace strsimd_hook {

    void hook(void* address, void* fnhook, std::uint64_t* callback) {
        PLH::x64Detour* detour = new PLH::x64Detour(std::bit_cast<std::uint64_t>(address), std::bit_cast<std::uint64_t>(fnhook), callback);
        detour->hook();
        g_detours.emplace_back(detour);
    }

    void address() {
        const char* const bstrstr = "48 89 5c 24 ?? 48 89 74 24 ?? 57 48 83 ec ?? 40 8a 3a";
        const char* const bstrcasecmp = "e8 ?? ?? ?? ?? 85 c0 0f 94 05";
        const char* const bstrchr = "48 83 ec ?? 0f b6 c2 4c 8b c1";
        const char* const bstrcmp = "48 2b d1 f6 c1";
        const char* const bmemcmp = "48 2b d1 49 83 f8";
        const char* const bmemcpy = "4c 8b d9 4c 8b d2 49 83 f8";
        const char* const bmemset = "4c 8b d9 0f b6 d2";
        const char* const bstrcpy = "40 53 48 83 ec ?? 33 db 48 85 c9 74 ?? 48 85 d2 74 ?? 4d 85 c0 75 ?? 88 19";
        const char* const bstrchr2 = "48 83 ec ?? 45 33 c0 4c 8b c9"; //strrchr

        mem::PatternScan(bstrstr, g_strstr);
        mem::PatternScan(bstrcasecmp, g_strcasecmp);
        g_strcasecmp = std::bit_cast<void*>(mem::GetCallAddress(std::bit_cast<std::int64_t>(g_strcasecmp)));
        mem::PatternScan(bstrchr, g_strchr);
        mem::PatternScan(bstrcmp, g_strcmp);
        mem::PatternScan(bmemcmp, g_memcmp);
        mem::PatternScan(bmemcpy, g_memcpy);
        mem::PatternScan(bmemset, g_memset);
        mem::PatternScan(bstrcpy, g_strcpy);
        mem::PatternScan(bstrchr2, g_strrchr);
    }

    void initialize() {
        address();
        load_dll();
        // show_function_address();
        hook(g_strstr, std::bit_cast<void*>(&str_simd::strstr_sse2), &g_strstr_cb);
        // std::uint64_t size = mem::MeasureFunctionSize((const std::uint8_t*)strstr_sse42);
        // mem::Patch(g_strstr, (void*)strstr_sse42, size);
        hook(g_strchr, std::bit_cast<void*>(&str_simd::strchr_sse42), &g_strchr_cb);
        // hook(g_strrchr, std::bit_cast<void*>(&str_simd::strrchr_sse2), &g_strrchr_cb);
        hook(g_strcmp, std::bit_cast<void*>(&str_simd::strcmp_sse2), &g_strcmp_cb);

        hook(g_strcasecmp, std::bit_cast<void*>(&str_simd::strcasecmp_sse2v3), &g_strcasecmp_cb);
        if (mem::data.flags[CPU_FEATURE_AVX2]) {
            hook(g_memcmp, std::bit_cast<void*>(&str_simd::avx2_memcmp), &g_memcmp_cb);
        }
        if (memcpy_vcrt != nullptr) {
            hook(g_strcpy, std::bit_cast<void*>(&memstrcpy_s), &g_strcpycb);
        }
        if (g_vcrt) {
            hook(g_memset, g_memset_addr, &g_memset_cb);
            hook(g_memcpy, std::bit_cast<void*>(&memmove_wrapper), &g_memcpy_cb);
        }

    }
}
