#ifndef MEMCMP_HPP
#define MEMCMP_HPP

#include <immintrin.h>
#include <cstdint>
#include <cstring>

namespace str_simd {

__attribute__((always_inline))
inline int safe_fast_memcmp(const void* s1, const void* s2, size_t n) {
    const uint8_t *p1 = (const uint8_t*)s1, *p2 = (const uint8_t*)s2;

        if (n >= 8) {
            uint64_t a, b;
            __builtin_memcpy(&a, p1, 8); __builtin_memcpy(&b, p2, 8);
            if (a != b) return __builtin_bswap64(a) > __builtin_bswap64(b) ? 1 : -1;

            __builtin_memcpy(&a, p1 + n - 8, 8); __builtin_memcpy(&b, p2 + n - 8, 8);
            return (a == b) ? 0 : (__builtin_bswap64(a) > __builtin_bswap64(b) ? 1 : -1);
        }

        if (n >= 4) {
            uint32_t a, b;
            __builtin_memcpy(&a, p1, 4); __builtin_memcpy(&b, p2, 4);
            if (a != b) return __builtin_bswap32(a) > __builtin_bswap32(b) ? 1 : -1;

            __builtin_memcpy(&a, p1 + n - 4, 4); __builtin_memcpy(&b, p2 + n - 4, 4);
            return (a == b) ? 0 : (__builtin_bswap32(a) > __builtin_bswap32(b) ? 1 : -1);
        }

        if (n >= 2) {
            uint16_t a, b;
            __builtin_memcpy(&a, p1, 2); __builtin_memcpy(&b, p2, 2);
            if (a != b) return __builtin_bswap16(a) > __builtin_bswap16(b) ? 1 : -1;

            __builtin_memcpy(&a, p1 + n - 2, 2); __builtin_memcpy(&b, p2 + n - 2, 2);
            return (a == b) ? 0 : (__builtin_bswap16(a) > __builtin_bswap16(b) ? 1 : -1);
        }

        return n ? (int)*p1 - (int)*p2 : 0;
    }
inline int branchless_memcmp(const void* s1, const void* s2, size_t n) {
    const uint8_t* p1 = (const uint8_t*)s1;
    const uint8_t* p2 = (const uint8_t*)s2;

    uint64_t a1 = __builtin_bswap64(*(const uint64_t*)p1);
    uint64_t b1 = __builtin_bswap64(*(const uint64_t*)p2);

    int shift = (n < 8) ? (8 - n) * 8 : 0;
    a1 >>= shift;
    b1 >>= shift;

    int res1 = (a1 > b1) - (a1 < b1);

    size_t offset2 = (n > 8) ? (n - 8) : 0;
    uint64_t a2 = __builtin_bswap64(*(const uint64_t*)(p1 + offset2));
    uint64_t b2 = __builtin_bswap64(*(const uint64_t*)(p2 + offset2));

    int res2 = (a2 > b2) - (a2 < b2);
    return res1 ? res1 : res2;
}
__attribute__((always_inline))
__attribute__((target("avx2,bmi")))
inline int avx2_memcmp(const void *s1, const void *s2, size_t n) {
    const unsigned char *p1 = (const unsigned char *)s1;
    const unsigned char *p2 = (const unsigned char *)s2;

    while (n >= 32) {
        __m256i v1 = _mm256_loadu_si256((const __m256i *)p1);
        __m256i v2 = _mm256_loadu_si256((const __m256i *)p2);

        __m256i cmp = _mm256_cmpeq_epi8(v1, v2);

        uint32_t mask = _mm256_movemask_epi8(cmp);

        if (mask != 0xFFFFFFFF) {
            uint32_t first_mismatch = __builtin_ctz(~mask);
            auto val = (int)p1[first_mismatch] - (int)p2[first_mismatch];
            return (val > 0) - (val < 0);
        }

        p1 += 32;
        p2 += 32;
        n -= 32;
    }

    if (n >= 16) {
        __m128i v1 = _mm_loadu_si128((const __m128i *)p1);
        __m128i v2 = _mm_loadu_si128((const __m128i *)p2);
        __m128i cmp = _mm_cmpeq_epi8(v1, v2);
        uint32_t mask = _mm_movemask_epi8(cmp);

        if (mask != 0xFFFF) {
            uint32_t first_mismatch = __builtin_ctz(~mask);
            auto val = (int)p1[first_mismatch] - (int)p2[first_mismatch];
            return (val > 0) - (val < 0);
        }
        p1 += 16;
        p2 += 16;
        n -= 16;
    }
    // trailing bytes, if possible find a way to replace it
    return safe_fast_memcmp(p1, p2, n);
}
}

#endif
