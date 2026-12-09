#include <winsock2.h>
#include <cstdint>
#include "socket.hpp"
#include "mem.hpp"
#include <mstcpip.h>
#include <Ws2tcpip.h>

namespace hksocket {

    using pfn_setsockopt = int(WSAAPI*)(SOCKET, int, int, const char*, int);

    using pfn_connect = int(WSAAPI*)(SOCKET, const sockaddr*, int);

    using pfn_WSAIoctl = int(WSAAPI*)(SOCKET, DWORD, LPVOID, DWORD, LPVOID, DWORD, LPDWORD, LPWSAOVERLAPPED, LPWSAOVERLAPPED_COMPLETION_ROUTINE);

    pfn_setsockopt p_setsockopt = nullptr;
    pfn_connect    p_connect    = nullptr;
    pfn_WSAIoctl   p_WSAIoctl   = nullptr;

    const HMODULE g_ws2_32 = GetModuleHandleA("ws2_32.dll");

    int hooked_setsockopt(SOCKET s, int level, int optname, const char* optval, int optlen) {

        auto val = p_setsockopt(s, SOL_SOCKET, 4097, optval, 4);
        BOOL nodelay = TRUE;

        DWORD ackFrequency = 1;
        DWORD bytes = 0;

        p_setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (char*)&nodelay, sizeof(nodelay));
        p_WSAIoctl(s, SIO_TCP_SET_ACK_FREQUENCY, &ackFrequency, sizeof(ackFrequency), NULL, 0, &bytes, NULL, NULL);

        return val;

    }

    int hooked_connect(SOCKET s, const sockaddr* name, int namelen) {

        BOOL nodelay = TRUE;
        DWORD ackFrequency = 1;
        DWORD bytes = 0;

        p_setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (char*)&nodelay, sizeof(nodelay));
        p_WSAIoctl(s, SIO_TCP_SET_ACK_FREQUENCY, &ackFrequency, sizeof(ackFrequency), NULL, 0, &bytes, NULL, NULL);

        return p_connect(s,name, namelen);

    }

    // check http://techcommunity.microsoft.com/blog/networkingblog/windows-network-performance-suffering-from-bad-buffering/339668
    void hook() {

        p_setsockopt = std::bit_cast<pfn_setsockopt>(GetProcAddress(g_ws2_32, "setsockopt"));

        p_connect = std::bit_cast<pfn_connect>(GetProcAddress(g_ws2_32, "connect"));

        p_WSAIoctl = std::bit_cast<pfn_WSAIoctl>(GetProcAddress(g_ws2_32, "WSAIoctl"));

        const char* bsocket = "ff 15 ?? ?? ?? ?? 83 f8 ?? 0f 84 ?? ?? ?? ?? 48 8d 47";
        void* psocket = nullptr;
        mem::PatternScan(bsocket, psocket);

        if (psocket != nullptr) {
            std::uint64_t var = mem::moduleBase + mem::FindRVA(mem::moduleBase, psocket, 2, 6);
            std::uint64_t* temp = std::bit_cast<std::uint64_t*>(var);
            mem::IatMod(temp, hooked_setsockopt);
        }

        const char* bconn = "FF 15 ?? ?? ?? ?? 48 8B 4B ?? 83 F8";
        void* pconn = nullptr;
        mem::PatternScan(bconn, pconn);

        if (pconn != nullptr) {
            std::uint64_t var = mem::moduleBase + mem::FindRVA(mem::moduleBase, pconn, 2, 6);
            std::uint64_t* temp = std::bit_cast<std::uint64_t*>(var);
            mem::IatMod(temp, hooked_connect);
        }

    }

}
