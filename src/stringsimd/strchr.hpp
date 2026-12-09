#ifndef STRCHR_HPP
#define STRCHR_HPP
#include <immintrin.h>
#include <cstdint>
#include <cstring>
namespace str_simd {

const char* strchr_sse2(const char* str, char ch);
const char* strchr_avx2(const char* str, char ch);
__attribute__((target("avx2,bmi")))
inline char* avx2_strchr_fixed32(const char* str, int c) {
    __m256i vChar = _mm256_set1_epi8((char)c);
    __m256i vZero = _mm256_setzero_si256();

    __m256i data = _mm256_loadu_si256((const __m256i*)str);

    unsigned int zeroMask = _mm256_movemask_epi8(_mm256_cmpeq_epi8(data, vZero));
    unsigned int charMask = _mm256_movemask_epi8(_mm256_cmpeq_epi8(data, vChar));

    if (zeroMask) {
        int zeroPos = __builtin_ctz(zeroMask);
        charMask &= ((1U << zeroPos) - 1) | (1U << zeroPos);
    }

    return charMask ? (char*)(str + __builtin_ctz(charMask)) : NULL;
}
inline char* sse2_strchr_fixed16(const char* str, int c) {
    __m128i data = _mm_loadu_si128(reinterpret_cast<const __m128i*>(str));

    __m128i v_char = _mm_set1_epi8(static_cast<char>(c));

    __m128i match_mask_vec = _mm_cmpeq_epi8(data, v_char);

    __m128i v_zero = _mm_setzero_si128();
    __m128i zero_mask_vec = _mm_cmpeq_epi8(data, v_zero);
    unsigned int match_mask = static_cast<unsigned>(
        _mm_movemask_epi8(match_mask_vec));
    unsigned int zero_mask = static_cast<unsigned>(
        _mm_movemask_epi8(zero_mask_vec));
    int zero_pos = 16;
    if (zero_mask != 0) {
            zero_pos = __builtin_ctz(zero_mask);

    }
    unsigned int final_match_mask = match_mask & ((1U << zero_pos) - 1);

    if (final_match_mask != 0) {
            return const_cast<char*>(str + __builtin_ctz(final_match_mask));
    }

    return nullptr;
}

// strchr_sse42(char const*, int): // sse // avx and avx2 compiled is faster
//         mov     r8, rcx // free
//         movd    xmm0, edx //     1*p23A
//         pxor    xmm1, xmm1 // 1*p015 // 1*FP0123
//         pshufb  xmm0, xmm1 //     1*p15 // 1*FP12
//         pcmpistri       xmm0, xmmword ptr [rcx], 8 // 3*p0
//         movsxd  rax, ecx //     1*p15 // 1*FP12
//         add     rax, r8 // 1*p0156B
//         ret
__attribute__((target("sse4.2")))
inline char* strchr_sse42(const char* str, int c) {
    const __m128i data = _mm_loadu_si128(reinterpret_cast<const __m128i*>(str));
    const __m128i v_char = _mm_set1_epi8(static_cast<char>(c));

    const int result = _mm_cmpistri(v_char, data, _SIDD_CMP_EQUAL_EACH);
    if (result == 16) {
        return 0;
    }
    return (char*)(str + result);
}
}

#endif
