#include <unknwn.h>
#include <bit>
#include <stdio.h>
#include <lm.h>
#include "proxy.hpp"

using NetWkstaGetInfo_ptr = NET_API_STATUS(NET_API_FUNCTION*)(LMSTR servername, DWORD level, LPBYTE* bufptr);
using NetApiBufferFree_ptr = NET_API_STATUS(NET_API_FUNCTION*)(LPVOID Buffer);

NetWkstaGetInfo_ptr NetWkstaGetInfo_orig = nullptr;
NetApiBufferFree_ptr NetApiBufferFree_orig = nullptr;

NET_API_STATUS NET_API_FUNCTION NetWkstaGetInfo(LMSTR servername, DWORD level, LPBYTE* bufptr) {
    return NetWkstaGetInfo_orig(servername, level, bufptr);
}

NET_API_STATUS NET_API_FUNCTION NetApiBufferFree(LPVOID Buffer) {
    return NetApiBufferFree_orig(Buffer);
}

HMODULE origModule = nullptr;

//std::wstring
bool Proxy_Attach()
{
    extern HMODULE ourModule;

    WCHAR modulePath[MAX_PATH] = { 0 };
    if (!GetSystemDirectoryW(modulePath, _countof(modulePath))) {
        return false;
    }

    WCHAR ourModulePath[MAX_PATH] = { 0 };
    GetModuleFileNameW(ourModule, ourModulePath, _countof(ourModulePath));

    WCHAR exeName[MAX_PATH] = { 0 };
    WCHAR extName[MAX_PATH] = { 0 };
    _wsplitpath_s(ourModulePath, nullptr, 0, nullptr, 0, exeName, MAX_PATH, extName, MAX_PATH);

    swprintf_s(modulePath, MAX_PATH, L"%ws\\%ws%ws", modulePath, exeName, extName);

    origModule = LoadLibraryW(modulePath);
    if (!origModule) {
        return false;
    }
    NetWkstaGetInfo_orig = std::bit_cast<NetWkstaGetInfo_ptr>(GetProcAddress(origModule, "NetWkstaGetInfo"));
    NetApiBufferFree_orig = std::bit_cast<NetApiBufferFree_ptr>(GetProcAddress(origModule, "NetApiBufferFree"));
    return true;
}

void Proxy_Detach()
{
    if (!origModule) {
        return;
    }

    FreeLibrary(origModule);
    origModule = nullptr;
}
