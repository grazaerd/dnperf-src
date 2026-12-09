#include <cstdlib>
#include <windows.h>
#include <sstream>
#include <iomanip>
#include <dbghelp.h>
#include <winnt.h>

#include "log.hpp"

inline void WINAPI CrashLog(EXCEPTION_POINTERS* ep) {
    EXCEPTION_RECORD* er = ep->ExceptionRecord;

    if (er->ExceptionCode == STATUS_ACCESS_VIOLATION ||
        er->ExceptionCode == STATUS_DLL_INIT_FAILED ||
        er->ExceptionCode == STATUS_ILLEGAL_INSTRUCTION ||
        er->ExceptionCode == STATUS_HEAP_CORRUPTION) {

        CONTEXT* ctx = ep->ContextRecord;
        HMODULE hModule = GetModuleHandle(NULL);
        DWORD64 baseAddress = reinterpret_cast<DWORD64>(hModule);
        DWORD64 crashAddress = reinterpret_cast<DWORD64>(er->ExceptionAddress);

        logger(static_cast<const char*>("Thread ID: "), GetCurrentThreadId());
        logger(static_cast<const char*>("Exception code: 0x"), std::hex, er->ExceptionCode);
        logger(static_cast<const char*>("Exception address: 0x"), std::hex, crashAddress);
        logger(static_cast<const char*>("Module base: 0x"), std::hex, baseAddress);
        logger(static_cast<const char*>("Rebased offset: 0x"), std::hex, (crashAddress - baseAddress));

        // 2. Verbose Exception Parameters
        if (er->NumberParameters >= 2 && er->ExceptionCode == STATUS_ACCESS_VIOLATION) {
            ULONG_PTR violationType = er->ExceptionInformation[0];
            ULONG_PTR violationAddress = er->ExceptionInformation[1];
            const char* typeStr = "Unknown";
            if (violationType == 0) typeStr = "Read";
            else if (violationType == 1) typeStr = "Write";
            else if (violationType == 8) typeStr = "Execute (DEP/Null Pointer)";

            std::ostringstream oss;
            oss << static_cast<const char*>("Access Violation: Attempted to ")
                << typeStr << static_cast<const char*>(" at address 0x")
                << std::hex << violationAddress;
            logger(oss.str());
        }

        std::ostringstream regDump;
        regDump << static_cast<const char*>("\nRegisters:\n") << std::hex << std::uppercase
                << "RAX: " << std::setw(16) << std::setfill('0') << ctx->Rax << "  "
                << "RBX: " << std::setw(16) << std::setfill('0') << ctx->Rbx << "  "
                << "RCX: " << std::setw(16) << std::setfill('0') << ctx->Rcx << "  "
                << "RDX: " << std::setw(16) << std::setfill('0') << ctx->Rdx << "\n"
                << "RSI: " << std::setw(16) << std::setfill('0') << ctx->Rsi << "  "
                << "RDI: " << std::setw(16) << std::setfill('0') << ctx->Rdi << "  "
                << "RBP: " << std::setw(16) << std::setfill('0') << ctx->Rbp << "  "
                << "RSP: " << std::setw(16) << std::setfill('0') << ctx->Rsp << "\n"
                << "R8:  " << std::setw(16) << std::setfill('0') << ctx->R8  << "  "
                << "R9:  " << std::setw(16) << std::setfill('0') << ctx->R9  << "  "
                << "R10: " << std::setw(16) << std::setfill('0') << ctx->R10 << "  "
                << "R11: " << std::setw(16) << std::setfill('0') << ctx->R11 << "\n"
                << "R12: " << std::setw(16) << std::setfill('0') << ctx->R12 << "  "
                << "R13: " << std::setw(16) << std::setfill('0') << ctx->R13 << "  "
                << "R14: " << std::setw(16) << std::setfill('0') << ctx->R14 << "  "
                << "R15: " << std::setw(16) << std::setfill('0') << ctx->R15 << "  "
                << "RIP: " << std::setw(16) << std::setfill('0') << ctx->Rip << "  ";
        logger(regDump.str());

        // std::ostringstream xmmDump;
        // xmmDump << static_cast<const char*>("\nXMM registers:\n") << std::hex << std::uppercase
        //         << "XMM0: " << std::setw(32) << std::setfill('0') << ctx->Xmm0.Low << ctx->Xmm0.High << "  ";
        //         // << "XMM1: " << std::setw(16) << std::setfill('0') << ctx->Xmm1 << "  "
        //         // << "XMM2: " << std::setw(16) << std::setfill('0') << ctx->Xmm2 << "  "
        //         // << "XMM3: " << std::setw(16) << std::setfill('0') << ctx->Xmm3 << "\n"
        //         // << "XMM4: " << std::setw(16) << std::setfill('0') << ctx->Xmm4 << "  "
        //         // << "XMM5: " << std::setw(16) << std::setfill('0') << ctx->Xmm5 << "  "
        //         // << "XMM6: " << std::setw(16) << std::setfill('0') << ctx->Xmm6 << "  "
        //         // << "XMM7: " << std::setw(16) << std::setfill('0') << ctx->Xmm7 << "\n"
        //         // << "XMM8:  " << std::setw(16) << std::setfill('0') << ctx->Xmm8  << "  "
        //         // << "XMM9:  " << std::setw(16) << std::setfill('0') << ctx->Xmm9  << "  "
        //         // << "XMM10: " << std::setw(16) << std::setfill('0') << ctx->Xmm10 << "  "
        //         // << "XMM11: " << std::setw(16) << std::setfill('0') << ctx->Xmm11 << "\n"
        //         // << "XMM12: " << std::setw(16) << std::setfill('0') << ctx->Xmm12 << "  "
        //         // << "XMM13: " << std::setw(16) << std::setfill('0') << ctx->Xmm13 << "  "
        //         // << "XMM14: " << std::setw(16) << std::setfill('0') << ctx->Xmm14 << "  "
        //         // << "XMM15: " << std::setw(16) << std::setfill('0') << ctx->Xmm15 << "  "
        // logger(xmmDump.str());

        BYTE buffer[32];
        SIZE_T bytesRead = 0;
        if (crashAddress != 0 && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(crashAddress), buffer, sizeof(buffer), &bytesRead)) {
            std::ostringstream oss;
            oss << static_cast<const char*>("Bytes at exception address: ");
            for (SIZE_T i = 0; i < bytesRead; i++) {
                oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(buffer[i]) << " ";
            }
            logger(oss.str());
        } else {
            logger(static_cast<const char*>("[Error: could not read memory at exception address (likely null pointer or bad memory)]"));
        }

        HANDLE process = GetCurrentProcess();
        HANDLE thread  = GetCurrentThread();
        SymInitialize(process, NULL, TRUE);

        logger(static_cast<const char*>("\nCall stack:"));

        if (ctx->Rip == 0) {
            DWORD64 manualRetAddr = 0;
            if (ReadProcessMemory(process, reinterpret_cast<LPCVOID>(ctx->Rsp), &manualRetAddr, sizeof(manualRetAddr), NULL)) {
                std::ostringstream oss;
                oss << static_cast<const char*>("  [Manual RSP Unwind] Likely caller: 0x") << std::hex << manualRetAddr
                    << static_cast<const char*>(" | offset: 0x") << (manualRetAddr - baseAddress);
                logger(oss.str());
            }
        }

        STACKFRAME64 frame = {};
        DWORD machineType = IMAGE_FILE_MACHINE_AMD64;
        frame.AddrPC.Offset    = ctx->Rip;
        frame.AddrFrame.Offset = ctx->Rbp;
        frame.AddrStack.Offset = ctx->Rsp;
        frame.AddrPC.Mode    = AddrModeFlat;
        frame.AddrFrame.Mode = AddrModeFlat;
        frame.AddrStack.Mode = AddrModeFlat;

        for (int i = 0; i < 32; i++) {
            if (!StackWalk64(machineType, process, thread, &frame, ctx, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL)) {
                break;
            }
            if (frame.AddrPC.Offset == 0 && i > 0) {
                break;
            }

            DWORD64 addr64 = frame.AddrPC.Offset;
            DWORD64 offsetFromBase = addr64 - baseAddress;
            char bufferSym[sizeof(SYMBOL_INFO) + MAX_SYM_NAME] = {};
            PSYMBOL_INFO symInfo = reinterpret_cast<PSYMBOL_INFO>(bufferSym);
            symInfo->SizeOfStruct = sizeof(SYMBOL_INFO);
            symInfo->MaxNameLen = MAX_SYM_NAME;

            std::ostringstream oss;
            DWORD64 displacement = 0;
            if (addr64 != 0 && SymFromAddr(process, addr64, &displacement, symInfo)) {
                oss << static_cast<const char*>("  ") << symInfo->Name
                    << static_cast<const char*>(" [0x") << std::hex << addr64
                    << static_cast<const char*>(" | offset: 0x") << offsetFromBase << static_cast<const char*>("]");
            } else {
                oss << static_cast<const char*>("  [0x") << std::hex << addr64
                    << static_cast<const char*>(" | offset: 0x") << offsetFromBase << static_cast<const char*>("]");
            }
            logger(oss.str());
        }
        SymCleanup(process);
        // _Exit(0);
    }
}
