#include <cstdint>
#include <memory>

#include "processenv.h"
#include "polyhook2/PE/IatHook.hpp"
#include "stringsimd/strcmp.hpp"
#include "stringsimd/strlen.hpp"

namespace env {

    std::unique_ptr<PLH::IatHook> g_getenv;
    uint64_t g_getenv_cb = 0ull;

    DWORD hooked_getenv_var_a(LPCSTR lpName, LPSTR lpBuffer, DWORD nSize) {
        const char* value = nullptr;

        if (str_simd::strcmp_sse2(lpName, "mimalloc_allow_decommit") == 0) {
            value = "1";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_page_reset") == 0) {
            value = "1";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_abandoned_page_decommit") == 0) {
            value = "1";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_decommit_delay") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_reset_delay") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_segment_decommit_delay") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_decommit_extend_delay") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_eager_commit") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_reserve_os_memory") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_large_os_pages") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_reserve_huge_os_pages") == 0) {
            value = "0";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_use_numa_nodes") == 0) {
            value = "1";
        } else if (str_simd::strcmp_sse2(lpName, "mimalloc_max_segment_reclaim") == 0) {
            value = "100";
        }

        if (value) {
            const DWORD length = static_cast<DWORD>(str_simd::sse2_strlen2(value));
            if (nSize <= length) {
                return length + 1;
            }

            memcpy(lpBuffer, value, length + 1);
            return length;
        }

        return PLH::FnCast(g_getenv_cb, &GetEnvironmentVariableA)(lpName, lpBuffer, nSize);
    }

    void hook() {

        g_getenv = std::make_unique<PLH::IatHook>(static_cast<std::string>("kernel32.dll"),
                                            static_cast<std::string>("GetEnvironmentVariableA"),
                                            std::bit_cast<uint64_t>(&hooked_getenv_var_a),
                                            &g_getenv_cb,
                                            L"");
        g_getenv->hook();

    }

}
