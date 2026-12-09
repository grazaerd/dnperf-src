#include <bit>
#include <cstdint>
#include <windows.h>
#include <minwindef.h>
#include <winbase.h>
#include <bcrypt.h>
#include <handleapi.h>
#include <processthreadsapi.h>

#include <windows.h>
#include "io.hpp"
#include "mem.hpp"

namespace io {

using NtSetInformationProcessFn = NTSTATUS(NTAPI*)(HANDLE process, ULONG infoClass, void* data, ULONG dataSize);
NtSetInformationProcessFn NtSetInformationProcess = nullptr;

void process_privilege() {

    HANDLE hToken;
    TOKEN_PRIVILEGES tp;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken)) { return; }

    if (!LookupPrivilegeValueA(nullptr, "SeIncreaseBasePriorityPrivilege", &tp.Privileges[0].Luid)) { return; }

    tp.PrivilegeCount = 1;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    if (!AdjustTokenPrivileges(hToken, false, &tp, 0, static_cast<PTOKEN_PRIVILEGES>(nullptr), nullptr)) { return; }

    if (!CloseHandle(hToken)) { return; }

}

void set_io_process() {

    const uint32_t ProcessInformationIoPriority = 0x21;
    DWORD high = 3;
    const HMODULE ntdll = LoadLibraryA("ntdll.dll");
    NtSetInformationProcess = std::bit_cast<NtSetInformationProcessFn>(GetProcAddress(ntdll, "NtSetInformationProcess"));
    NtSetInformationProcess(mem::hProcess, ProcessInformationIoPriority, &high, sizeof(high));

}

void initialize() {

    process_privilege();
    set_io_process();

}

}
