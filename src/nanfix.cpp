#include <bit>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
#include <memory>
#include <intrin.h>

#include "mem.hpp"
#include "polyhook2/Detour/x64Detour.hpp"

namespace nanfix {


struct V3 { float x, y, z; };
static inline V3    operator-(V3 a, V3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
static inline V3    operator+(V3 a, V3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
static inline V3    operator*(V3 a, float s) { return { a.x * s, a.y * s, a.z * s }; }
static inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V3    cross(V3 a, V3 b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static inline float len(V3 a) { return std::sqrt(dot(a, a)); }

static inline bool usable(const float* n)
{
    if (!(std::isfinite(n[0]) && std::isfinite(n[1]) && std::isfinite(n[2]))) return false;
    return (n[0] * n[0] + n[1] * n[1] + n[2] * n[2]) > 1e-12f;
}

template <class F>
static void for_each_tri(const uint16_t* idx, uint32_t n, bool strip, F&& f)
{
    if (!strip) {
        for (uint32_t i = 0; i + 2 < n; i += 3) f(idx[i], idx[i + 1], idx[i + 2]);
        return;
    }
    uint32_t run = 0;
    for (uint32_t i = 0; i < n; ++i) {
        if (idx[i] == 0xFFFF) { run = 0; continue; }
        if (++run >= 3) {
            uint16_t a = idx[i - 2], b = idx[i - 1], c = idx[i];
            if ((run - 3) & 1) std::swap(a, b);
            f(a, b, c);
        }
    }
}

int FixBadNormals(uint8_t* vb, uint32_t stride, uint32_t vtxCount,
                  const uint16_t* idx, uint32_t idxCount, bool strip,
                  uint32_t posOff = 0, uint32_t nrmOff = 12)
{
    if (!vb || !stride || !vtxCount) return 0;

    auto Nrm = [&](uint32_t v) { return reinterpret_cast<float*>(vb + size_t(v) * stride + nrmOff); };
    auto Pos = [&](uint32_t v) { const float* p = reinterpret_cast<const float*>(vb + size_t(v) * stride + posOff);
                                 return V3{ p[0], p[1], p[2] }; };

    std::vector<uint8_t> bad;
    uint32_t nBad = 0;
    for (uint32_t v = 0; v < vtxCount; ++v) {
        if (!usable(Nrm(v))) {
            if (bad.empty()) bad.assign(vtxCount, 0);
            bad[v] = 1; ++nBad;
        }
    }
    if (!nBad) return 0;

    struct Acc { V3 n{ 0, 0, 0 }; V3 ref{ 0, 0, 0 }; };
    std::vector<Acc> acc(vtxCount);

    if (idx && idxCount >= 3) {
        for_each_tri(idx, idxCount, strip, [&](uint32_t a, uint32_t b, uint32_t c) {
            if (a >= vtxCount || b >= vtxCount || c >= vtxCount) return;
            if (!(bad[a] | bad[b] | bad[c])) return;

            const uint32_t v[3] = { a, b, c };
            const V3 p[3] = { Pos(a), Pos(b), Pos(c) };
            const V3 fn = cross(p[1] - p[0], p[2] - p[0]);
            const float fl = len(fn);

            for (int k = 0; k < 3; ++k) {
                if (!bad[v[k]]) continue;
                Acc& A = acc[v[k]];

                for (int m = 0; m < 3; ++m) {
                    if (m == k || bad[v[m]]) continue;
                    if (len(p[m] - p[k]) <= 1e-6f) continue;
                    const float* nn = Nrm(v[m]);
                    A.ref = A.ref + V3{ nn[0], nn[1], nn[2] };
                }
                if (fl > 1e-12f) {
                    const V3 e1 = p[(k + 1) % 3] - p[k], e2 = p[(k + 2) % 3] - p[k];
                    const float c = dot(e1, e2) / (len(e1) * len(e2) + 1e-20f);
                    const float ang = std::acos(std::min(1.0f, std::max(-1.0f, c)));
                    A.n = A.n + fn * (ang / fl);
                }
            }
        });
    }

    int fixed = 0;
    for (uint32_t v = 0; v < vtxCount; ++v) {
        if (!bad[v]) continue;
        V3 n = acc[v].n; const V3 ref = acc[v].ref;
        const float l = len(n), lr = len(ref);
        if (l > 1e-9f) {
            n = n * (1.0f / l);
            if (lr > 1e-9f && dot(n, ref) < 0.0f) n = n * -1.0f;
        } else if (lr > 1e-9f) {
            n = ref * (1.0f / lr);
        } else {
            n = { 0.0f, 1.0f, 0.0f };
        }
        float* o = Nrm(v); o[0] = n.x; o[1] = n.y; o[2] = n.z;
        ++fixed;
    }
    return fixed;
}

int FlipInvertedNormals(uint8_t* vb, uint32_t stride, uint32_t vtxCount,
                        const uint16_t* idx, uint32_t idxCount, bool strip,
                        float threshold = -0.3f, float maxFraction = 0.25f,
                        uint32_t posOff = 0, uint32_t nrmOff = 12)
{
    if (!vb || !stride || !vtxCount || !idx || idxCount < 3) return 0;

    auto Nrm = [&](uint32_t v) { return reinterpret_cast<float*>(vb + size_t(v) * stride + nrmOff); };
    auto Pos = [&](uint32_t v) { const float* p = reinterpret_cast<const float*>(vb + size_t(v) * stride + posOff);
                                 return V3{ p[0], p[1], p[2] }; };

    std::vector<float>    sum(vtxCount, 0.0f);
    std::vector<uint32_t> cnt(vtxCount, 0);

    for_each_tri(idx, idxCount, strip, [&](uint32_t a, uint32_t b, uint32_t c) {
        if (a >= vtxCount || b >= vtxCount || c >= vtxCount) return;
        const V3 p0 = Pos(a);
        V3 fn = cross(Pos(b) - p0, Pos(c) - p0);
        const float fl = len(fn);
        if (fl <= 1e-12f) return;
        fn = fn * (1.0f / fl);
        const uint32_t v[3] = { a, b, c };
        for (int k = 0; k < 3; ++k) {
            const float* n = Nrm(v[k]);
            if (!usable(n)) continue;
            const float nl = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
            sum[v[k]] += dot(V3{ n[0], n[1], n[2] }, fn) / nl;
            ++cnt[v[k]];
        }
    });

    uint32_t considered = 0, inverted = 0;
    for (uint32_t v = 0; v < vtxCount; ++v)
        if (cnt[v]) { ++considered; if (sum[v] / cnt[v] < threshold) ++inverted; }
    if (!inverted || inverted > maxFraction * considered) return 0;

    int flipped = 0;
    for (uint32_t v = 0; v < vtxCount; ++v) {
        if (!cnt[v] || !(sum[v] / cnt[v] < threshold)) continue;
        float* n = Nrm(v); n[0] = -n[0]; n[1] = -n[1]; n[2] = -n[2];
        ++flipped;
    }
    return flipped;
}

using CopyTangentGenerateData_t = int16_t* (__fastcall*)(void* stream, int16_t* outHandle, uint32_t type, int vtxCount, uint8_t* src, int byteSize);
CopyTangentGenerateData_t g_orig = nullptr;

int16_t* __fastcall hookfunc(void* stream, int16_t* outHandle, uint32_t type,
                             int vtxCount, uint8_t* src, int byteSize)
{
    const bool typeOk = type >= 21 && type <= 24;
    const bool sizeOk = src && vtxCount > 0 && byteSize % vtxCount == 0;
    if (typeOk && sizeOk) {
        auto* base = static_cast<uint8_t*>(stream);
        const uint16_t* idx = *reinterpret_cast<const uint16_t**>(base + 56);
        const bool strip    = *(base + 64) != 0;
        const int  idxCnt   = *reinterpret_cast<int*>(base + 68);
        const uint32_t stride = uint32_t(byteSize / vtxCount);

        FixBadNormals(src, stride, uint32_t(vtxCount), idx, idx ? uint32_t(idxCnt) : 0, strip);
        FlipInvertedNormals(src, stride, uint32_t(vtxCount), idx, idx ? uint32_t(idxCnt) : 0, strip);
    }
    return g_orig(stream, outHandle, type, vtxCount, src, byteSize);
}

std::unique_ptr<PLH::x64Detour> g_ptr;
void* g_addr = nullptr;

void hook() {
    const char* tangentgendata = "40 53 55 56 57 41 55 41 56 41 57 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 48 8b b4 24";
    mem::PatternScan(tangentgendata, g_addr);
    if (g_addr != nullptr) {
        g_ptr = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(g_addr), std::bit_cast<uint64_t>(&hookfunc), reinterpret_cast<uint64_t*>(&g_orig));
        g_ptr->hook();
    }

}

}