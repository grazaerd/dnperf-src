#include <bit>
#include <cstdint>
#include <libloaderapi.h>
#include <memory>
#include <cmath>

#include "log.hpp"
#include "mem.hpp"
#include "polyhook2/Detour/x64Detour.hpp"

std::unique_ptr<PLH::x64Detour> g_edgedtr;
uint64_t g_edgecb = 0ull;

std::unique_ptr<PLH::x64Detour> g_texdtr;
uint64_t g_texcb = 0ull;

__attribute__((used)) uint64_t lookat  = 0ull;
__attribute__((used)) uint64_t ortholh = 0ull;
extern "C" __attribute__((used, noinline))
void EdgeSnap(float* view, float* radius, int res, unsigned idx)
{
    static float prev[8];
    float r = *radius;
    if (res <= 0 || !(r > 0.0f) || !isfinite(r)) return;
    idx &= 7;

    // Quantize radius to a relative step of ~1/64..1/128, rounding up, with hysteresis
    int e; frexpf(r, &e);
    float step = ldexpf(1.0f, e - 7);
    float p = prev[idx], rq;
    if (p >= r && (p - r) < step) rq = p;                 // same bucket, ignore noise
    else { rq = ceilf(r / step) * step; prev[idx] = rq; }
    *radius = rq;                                         // ortho now uses the same value

    // Snap light-space x/y translation to the texel grid, in double
    double texel = 2.0 * (double)rq / (double)res;
    view[12] = (float)(floor((double)view[12] / texel + 0.5) * texel);
    view[13] = (float)(floor((double)view[13] / texel + 0.5) * texel);
}
__attribute__((naked, used, noinline))
void edgecal() {
    asm volatile(
        ".intel_syntax noprefix \n\t"
        "mov    [rsp+0x20], rcx \n\t"        // pOut
        "mov    rax, [rip + lookat] \n\t"
        "call   rax \n\t"

        "mov    rcx, [rsp+0x20] \n\t"        // view matrix
        "lea    rdx, [rbp-0x24] \n\t"        // &radius (the slot the ortho call re-reads)
        "mov    r8d, dword ptr [rsi+0x8] \n\t" // shadow res
        "mov    r9, rcx \n\t"
        "lea    rax, [rsi+0x318] \n\t"
        "sub    r9, rax \n\t"
        "shr    r9, 6 \n\t"                  // cascade index
        "call   EdgeSnap \n\t"

        "mov    rax, [rsp+0x20] \n\t"
        "jmp    qword ptr [rip + g_edgecb] \n\t"
        ".att_syntax prefix \n\t"
    );
}


__attribute__((naked, used, noinline))
void texlight() {
    asm volatile(
        ".intel_syntax noprefix \n\t"

        "mov eax, 0x461C4000 \n\t"
        "movd xmm0, eax \n\t"
        "maxss xmm0, xmm1 \n\t"
        "addss xmm0, xmm1 \n\t"
        "minss xmm0, [rsp+0x20] \n\t"
        "movss [rsp+0x20], xmm0 \n\t"
        "mov    rax, [rip + ortholh] \n\t"
        "call   rax \n\t"
        "jmp    qword ptr [rip + g_texcb] \n\t"

        ".att_syntax prefix"
    );
}

namespace sf {
    void hook() {
        auto var = LoadLibrary("d3dx9_31.dll");
        auto ortho = GetProcAddress(var, "D3DXMatrixOrthoLH");
        auto look = GetProcAddress(var, "D3DXMatrixLookAtLH");
        if (ortho != nullptr && look != nullptr) {
            ortholh = std::bit_cast<uint64_t>(ortho);
            lookat = std::bit_cast<uint64_t>(look);
            void* pedge = nullptr;
            const char* edgebyte = "FF 15 ?? ?? ?? ?? F3 0F 10 4D DC";
            mem::PatternScan(edgebyte, pedge);
            if (pedge != nullptr) {
                mem::Patch(pedge, mem::nop_6, sizeof(mem::nop_6));
                g_edgedtr = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(pedge), std::bit_cast<uint64_t>(&edgecal), &g_edgecb);
                g_edgedtr->hook();
            } else {
                logger(static_cast<const char*>("pedge not found"));
            }
            void* ptex = nullptr;
            const char* texbyte = "FF 15 ?? ?? ?? ?? 4C 8D 86 18 04 00 00";
            mem::PatternScan(texbyte, ptex);
            if (ptex != nullptr) {
                mem::Patch(ptex, mem::nop_6, sizeof(mem::nop_6));
                g_texdtr = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ptex), std::bit_cast<uint64_t>(&texlight), &g_texcb);
                g_texdtr->hook();
            } else {
                logger(static_cast<const char*>("ptex not found"));
            }
        }
    }
}
