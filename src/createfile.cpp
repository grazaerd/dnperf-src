#include <windows.h>
#include <memory>
#include <cstdint>
#include <string>

#include "polyhook2/PE/IatHook.hpp"
#include "createfile.hpp"

namespace cf {

    std::unique_ptr<PLH::IatHook> g_filea_hook;
    std::unique_ptr<PLH::IatHook> g_filew_hook;

    uint64_t g_filea_cb = 0ull;
    uint64_t g_filew_cb = 0ull;

    HANDLE hooked_create_file_a(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile) {

        dwFlagsAndAttributes = FILE_FLAG_RANDOM_ACCESS; // most of DN is RANDOM_ACCESS
        return PLH::FnCast(g_filea_cb, &CreateFileA)(lpFileName, dwDesiredAccess, dwShareMode, lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);

    }

    HANDLE hooked_create_file_w(LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile) {

        dwFlagsAndAttributes = FILE_FLAG_RANDOM_ACCESS; // most of DN is RANDOM_ACCESS
        return PLH::FnCast(g_filew_cb, &CreateFileW)(lpFileName, dwDesiredAccess, dwShareMode, lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);

    }

    void hook() {

        g_filea_hook = std::make_unique<PLH::IatHook>(static_cast<std::string>("kernel32.dll"),
                                                static_cast<std::string>("CreateFileA"),
                                                std::bit_cast<uint64_t>(&hooked_create_file_a),
                                                &g_filea_cb,
                                                L"");
        g_filea_hook->hook();

        g_filew_hook = std::make_unique<PLH::IatHook>(static_cast<std::string>("kernel32.dll"),
                                                static_cast<std::string>("CreateFileW"),
                                                std::bit_cast<uint64_t>(&hooked_create_file_w),
                                                &g_filew_cb,
                                                L"");
        g_filew_hook->hook();

    }

}
