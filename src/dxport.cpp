#include <cfloat>
#include <libcpuid.h>
#include <windows.h>
#include <libloaderapi.h>
#include <minwindef.h>
#include <pmmintrin.h>
#include <xmmintrin.h>
#include <thread>

#include <cstdint>
#include <string>
#include <unordered_map>

#include "Include/d3dx9math.h"
#include "Inc/DirectXMath.h"
#include "polyhook2/PE/IatHook.hpp"
#include "dxport.hpp"
#include "mem.hpp"
#include "Pattern16.h"

namespace dxport {

    struct Vec2 { float x, y; };
    struct Vec3 { float x, y, z; };
    static constexpr float FLT_CHECK = 1.4210855e-14;
    static constexpr float THREE = 3.0f;
    static constexpr float ONEHALF = 1.5f;
    static constexpr const float HALF = 0.5f;

    uint64_t g_matrix_cb = 0ull;
    uint64_t g_matrix_inver_cb = 0ull;
    uint64_t g_vec3_norm_cb = 0ull;
    uint64_t g_vec2_norm_cb = 0ull;
    uint64_t g_vec4_trans_cb = 0ull;

    std::unordered_map<std::string, PLH::IatHook*> g_detours;

    auto g_dx9_31 = "d3dx9_31.dll";
    auto g_dx9_43 = "d3dx9_43.dll";

    __attribute__((target("avx2,fma")))
    __m256_u* matrix_multi_avx2(__m256_u* out, const __m256_u* B, const __m256_u* A) {
        __m256_u a01 = A[0];
        __m256_u a23 = A[1];

        __m128_u a0 = _mm256_castps256_ps128(a01);
        __m128_u a1 = _mm256_extractf128_ps(a01, 1);
        __m128_u a2 = _mm256_castps256_ps128(a23);
        __m128_u a3 = _mm256_extractf128_ps(a23, 1);

        for (int i = 0; i < 2; ++i) {
            __m256_u b_row = B[i];

            __m128_u b0 = _mm256_castps256_ps128(b_row);
            __m128_u b1 = _mm256_extractf128_ps(b_row, 1);

            __m128_u r0 = _mm_fmadd_ps(_mm_shuffle_ps(b0, b0, 0x00), a0,
                        _mm_fmadd_ps(_mm_shuffle_ps(b0, b0, 0x55), a1,
                        _mm_fmadd_ps(_mm_shuffle_ps(b0, b0, 0xAA), a2,
                            _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xFF), a3))));

            __m128_u r1 = _mm_fmadd_ps(_mm_shuffle_ps(b1, b1, 0x00), a0,
                        _mm_fmadd_ps(_mm_shuffle_ps(b1, b1, 0x55), a1,
                        _mm_fmadd_ps(_mm_shuffle_ps(b1, b1, 0xAA), a2,
                            _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xFF), a3))));

            out[i] = _mm256_insertf128_ps(_mm256_castps128_ps256(r0), r1, 1);
        }

        return out;
    }

    __attribute__((target("avx512f")))
    float* matrix_multi_avx512(float* out, const float* B, const float* A) {
        __m128 a_row0 = _mm_loadu_ps(&A[0]);
        __m128 a_row1 = _mm_loadu_ps(&A[4]);
        __m128 a_row2 = _mm_loadu_ps(&A[8]);
        __m128 a_row3 = _mm_loadu_ps(&A[12]);

        __m512 a_splat0 = _mm512_broadcast_f32x4(a_row0);
        __m512 a_splat1 = _mm512_broadcast_f32x4(a_row1);
        __m512 a_splat2 = _mm512_broadcast_f32x4(a_row2);
        __m512 a_splat3 = _mm512_broadcast_f32x4(a_row3);

        __m512 b_matrix = _mm512_loadu_ps(B);

        __m512 b_bcast_col0 = _mm512_shuffle_ps(b_matrix, b_matrix, _MM_SHUFFLE(0, 0, 0, 0));
        __m512 b_bcast_col1 = _mm512_shuffle_ps(b_matrix, b_matrix, _MM_SHUFFLE(1, 1, 1, 1));
        __m512 b_bcast_col2 = _mm512_shuffle_ps(b_matrix, b_matrix, _MM_SHUFFLE(2, 2, 2, 2));
        __m512 b_bcast_col3 = _mm512_shuffle_ps(b_matrix, b_matrix, _MM_SHUFFLE(3, 3, 3, 3));

        __m512 res = _mm512_mul_ps(b_bcast_col0, a_splat0);
        res = _mm512_fmadd_ps(b_bcast_col1, a_splat1, res);
        res = _mm512_fmadd_ps(b_bcast_col2, a_splat2, res);
        res = _mm512_fmadd_ps(b_bcast_col3, a_splat3, res);
        _mm512_storeu_ps(out, res);
        return out;
    }

    Vec3* vec3_norm_branchless(Vec3* out, const Vec3* in) {
        #pragma float_control(precise, off)
        const float x = in->x;
        const float y = in->y;
        const float z = in->z;

        const float length_sq = x * x + y * y + z * z;

        const float rsqrt_approx = _mm_cvtss_f32(_mm_rsqrt_ss(_mm_set_ss(length_sq)));

        const float rsqrt_refined_unmasked = rsqrt_approx * (ONEHALF - HALF * length_sq * rsqrt_approx * rsqrt_approx);

        const float mask = (length_sq < FLT_CHECK) ? 1.0f : 0.0f;

        const float rsqrt_refined = rsqrt_refined_unmasked * (1.0f - mask);

        out->x = x * rsqrt_refined;
        out->y = y * rsqrt_refined;
        out->z = z * rsqrt_refined;

        return out;
    }

    __attribute__((target("avx,fma")))
    Vec3* vec3_normalize_avx(Vec3* out, const Vec3* in) {
        #pragma float_control(precise, off)
        const float x = in->x;
        const float y = in->y;
        const float z = in->z;

        const float length_sq = x * x + y * y + z * z;

        const float rsqrt_approx = _mm_cvtss_f32(_mm_rsqrt_ss(_mm_set_ss(length_sq)));

        const float rsqrt_refined_unmasked = rsqrt_approx * (ONEHALF - HALF * length_sq * rsqrt_approx * rsqrt_approx);

        const float mask = (length_sq < FLT_CHECK) ? 1.0f : 0.0f;

        const float rsqrt_refined = rsqrt_refined_unmasked * (1.0f - mask);

        out->x = x * rsqrt_refined;
        out->y = y * rsqrt_refined;
        out->z = z * rsqrt_refined;

        return out;
    }

    // https://godbolt.org/z/xdW6fWYhh
    __attribute__((target("fma")))
    float* vec4_trans(float* out, const float* vec, const float* mat) {
        __m128 v = _mm_loadu_ps(vec);

        __m128 m0 = _mm_loadu_ps(mat);
        __m128 m1 = _mm_loadu_ps(mat + 4);
        __m128 m2 = _mm_loadu_ps(mat + 8);
        __m128 m3 = _mm_loadu_ps(mat + 12);

        __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
        __m128 w = _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3));
        __m128 r = _mm_fmadd_ps(x, m0, _mm_mul_ps(y, m1));
        r = _mm_fmadd_ps(z, m2, r);
        r = _mm_fmadd_ps(w, m3, r);

        _mm_storeu_ps(out, r);
        return out;
    }

    D3DXVECTOR3* vec3_trans_normal(D3DXVECTOR3 *a1, const D3DXVECTOR3 *a2, const D3DXMATRIX *a3) {
        const float *v = (const float*)a2;
        const float *m = (const float*)a3;
        float *out = (float*)a1;

        const float x = v[0];
        const float y = v[1];
        const float z = v[2];

        out[0] = x * m[0]  + y * m[4]  + z * m[8];
        out[1] = x * m[1]  + y * m[5]  + z * m[9];
        out[2] = x * m[2]  + y * m[6]  + z * m[10];

        return a1;
    }

    // https://godbolt.org/z/d8f85bch1

    D3DXMATRIX* WINAPI matrix_inverse(D3DXMATRIX *pOut, FLOAT *pDeterminant, CONST D3DXMATRIX *pM) {
        const DirectX::XMMATRIX out = DirectX::XMMatrixInverse(nullptr, DirectX::XMMATRIX(static_cast<const float*>(*pM)));
        *pOut = *reinterpret_cast<const D3DXMATRIX*>(&out);
        return pOut;
    }

    Vec2* vec2_normalize(Vec2* a1, const Vec2* a2) {
        const __m128 FLT_CHECK_M128 = _mm_set_ss(1.4210855e-14f);
        const __m128 THREE_M128 = _mm_set_ss(3.0f);
        const __m128 HALF_M128 = _mm_set_ss(0.5f);

        __m128 vec = _mm_castsi128_ps(_mm_loadl_epi64((const __m128i*)a2));

        __m128 sq = _mm_mul_ps(vec, vec);

        __m128 y_sq = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 length_sq_m128 = _mm_add_ss(sq, y_sq);

        __m128 rsqrt_approx_m128 = _mm_rsqrt_ss(length_sq_m128);

        __m128 three_half_m128 = _mm_mul_ss(THREE_M128, HALF_M128);
        __m128 rsqrt_approx_sq_m128 = _mm_mul_ss(rsqrt_approx_m128, rsqrt_approx_m128);
        __m128 term_to_subtract_m128 = _mm_mul_ss(HALF_M128, _mm_mul_ss(length_sq_m128, rsqrt_approx_sq_m128));
        __m128 parenthesized_term_m128 = _mm_sub_ss(three_half_m128, term_to_subtract_m128);
        __m128 rsqrt_refined_unmasked_m128 = _mm_mul_ss(rsqrt_approx_m128, parenthesized_term_m128);

        __m128 mask_m128 = _mm_cmplt_ss(length_sq_m128, FLT_CHECK_M128);
        __m128 rsqrt_refined_m128 = _mm_andnot_ps(mask_m128, rsqrt_refined_unmasked_m128);

        __m128 factor = _mm_shuffle_ps(rsqrt_refined_m128, rsqrt_refined_m128, _MM_SHUFFLE(0, 0, 0, 0));

        __m128 normalized = _mm_mul_ps(vec, factor);

        _mm_storel_pi((__m64*)a1, normalized);

        return a1;
    }

    Vec2* vec2_normalize_avx(Vec2* out, const Vec2* v) {
        __m128 xy = _mm_castsi128_ps(
            _mm_loadl_epi64((const __m128i*)v)
        );

        __m128 sq = _mm_mul_ps(xy, xy);

        __m128 len2 = _mm_add_ss(sq, _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(1,1,1,1)));

        __m128 rsqrt = _mm_rsqrt_ss(len2);

        rsqrt = _mm_mul_ss(
            rsqrt,
            _mm_sub_ss(
                _mm_set_ss(1.5f),
                _mm_mul_ss(_mm_set_ss(0.5f),
                        _mm_mul_ss(len2, _mm_mul_ss(rsqrt, rsqrt)))
            )
        );

        __m128 result = _mm_mul_ps(xy, _mm_shuffle_ps(rsqrt, rsqrt, 0));

        _mm_storel_pi((__m64*)out, result);
        return out;
    }

    void iat_hook(const std::string& dll, const std::string& api, const uint64_t fnhook, std::uint64_t* CB) {
        g_detours[api] = new PLH::IatHook(dll, api, fnhook, CB, L"");
        g_detours[api]->hook();
    }

    void unhook() {
        for(const auto& p : g_detours) {
            p.second->unHook();
            delete p.second;
        }
        g_detours.clear();
    }

    HMODULE d3dx = nullptr;
    MODULEINFO modx;
    void PatternScan4(const std::string& sig, void*& address) {
        void* regionStart = std::bit_cast<void*>(d3dx);
        const std::size_t regionSize = static_cast<std::size_t>(modx.SizeOfImage);
        address = Pattern16::scan(regionStart, regionSize, sig);
    }

    void hook() {
        d3dx = GetModuleHandleA("d3dx9_31.dll");
        if (mem::data.flags[CPU_FEATURE_AVX2]) {
            iat_hook(static_cast<std::string>(g_dx9_31), static_cast<std::string>("D3DXMatrixMultiply"), std::bit_cast<uint64_t>(&dxport::matrix_multi_avx2), &g_matrix_cb);
            iat_hook(static_cast<std::string>(g_dx9_43), static_cast<std::string>("D3DXMatrixMultiply"), std::bit_cast<uint64_t>(&dxport::matrix_multi_avx2), &g_matrix_cb);
        }

        if (mem::data.flags[CPU_FEATURE_AVX512F]) {
            iat_hook(static_cast<std::string>(g_dx9_31), static_cast<std::string>("D3DXMatrixMultiply"), std::bit_cast<uint64_t>(&dxport::matrix_multi_avx512), &g_matrix_cb);
            iat_hook(static_cast<std::string>(g_dx9_43), static_cast<std::string>("D3DXMatrixMultiply"), std::bit_cast<uint64_t>(&dxport::matrix_multi_avx512), &g_matrix_cb);
        }

        if (!mem::data.flags[CPU_FEATURE_AVX]) {
            iat_hook(static_cast<std::string>(g_dx9_31), static_cast<std::string>("D3DXVec3Normalize"), std::bit_cast<uint64_t>(&dxport::vec3_norm_branchless), &g_vec3_norm_cb);
            iat_hook(static_cast<std::string>(g_dx9_43), static_cast<std::string>("D3DXVec3Normalize"), std::bit_cast<uint64_t>(&dxport::vec3_norm_branchless), &g_vec3_norm_cb);
        } else {
            iat_hook(static_cast<std::string>(g_dx9_31), static_cast<std::string>("D3DXVec3Normalize"), std::bit_cast<uint64_t>(&dxport::vec3_normalize_avx), &g_vec3_norm_cb);
            iat_hook(static_cast<std::string>(g_dx9_43), static_cast<std::string>("D3DXVec3Normalize"), std::bit_cast<uint64_t>(&dxport::vec3_normalize_avx), &g_vec3_norm_cb);
        }

        iat_hook(static_cast<std::string>(g_dx9_31), static_cast<std::string>("vec2_normalize"), std::bit_cast<uint64_t>(&dxport::vec2_normalize), &g_vec2_norm_cb);
        iat_hook(static_cast<std::string>(g_dx9_43), static_cast<std::string>("vec2_normalize"), std::bit_cast<uint64_t>(&dxport::vec2_normalize), &g_vec2_norm_cb);

        if (mem::data.flags[CPU_FEATURE_FMA3]) {
            iat_hook(static_cast<std::string>(g_dx9_31), static_cast<std::string>("vec4_trans"), std::bit_cast<uint64_t>(&dxport::vec4_trans), &g_vec4_trans_cb);
            iat_hook(static_cast<std::string>(g_dx9_43), static_cast<std::string>("vec4_trans"), std::bit_cast<uint64_t>(&dxport::vec4_trans), &g_vec4_trans_cb);
        }

        std::thread t([]() {
        Sleep(1000);
        if (d3dx) {
            if (!K32GetModuleInformation(
                    GetCurrentProcess(),
                    d3dx,
                    &modx,
                    sizeof(modx)))
                return;

            void* match = nullptr;
            const char* var = "FF 15 ?? ?? ?? ?? 44 8B DE";
            PatternScan4(var, match);

            if (!match)
                return;

            uintptr_t instr = (uintptr_t)match;

            int32_t rel = *(int32_t*)(instr + 2);

            void** iatEntry = (void**)(instr + 6 + rel);
            // bug no effect on some area
            if (iatEntry)
            {
                if (mem::data.flags[CPU_FEATURE_AVX]) {
                    mem::IatMod(
                        (std::uint64_t*)iatEntry,
                        dxport::vec3_normalize_avx);
                }
            }
            var = "FF 15 ?? ?? ?? ?? F3 0F 10 2F F3 0F 10 4B";
            PatternScan4(var, match);

            if (!match)
                return;

            instr = (uintptr_t)match;

            rel = *(int32_t*)(instr + 2);

            iatEntry = (void**)(instr + 6 + rel);

            if (iatEntry)
            {
                if (mem::data.flags[CPU_FEATURE_AVX2]) {
                    mem::IatMod((std::uint64_t*)iatEntry, dxport::matrix_multi_avx2);
                }
            }
        }
    });
        t.detach();
        //majesty bug
        // iat_hook(static_cast<std::string>(g_dx9_31), static_cast<std::string>("matrix_inverse"), std::bit_cast<uint64_t>(&dxport::matrix_inverse), &g_MatrixTransformCB);
        // iat_hook(static_cast<std::string>(g_dx9_43), static_cast<std::string>("matrix_inverse"), std::bit_cast<uint64_t>(&dxport::matrix_inverse), &g_MatrixTransformCB);

    }

}
