#include <cstdint>
#include <immintrin.h>

extern "C" size_t __cdecl __wrap_strlen(const char *s){
    const __m128i zero = _mm_setzero_si128();
    const char* ptr = s;

    while (true) {
        const __m128i data = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ptr));
        const __m128i cmp = _mm_cmpeq_epi8(data, zero);

        const uint32_t mask = static_cast<uint32_t>(_mm_movemask_epi8(cmp));
        if (mask) {
            return static_cast<std::uint64_t>(ptr - s + __builtin_ctz(mask));
        }

        ptr += 16;
    }
}

extern "C" int __cdecl __wrap_strcmp(const char *s0, const char *s1) {
    const __m128i* lp = (const __m128i*)s0;
    const __m128i* rp = (const __m128i*)s1;
    const __m128i all0 = _mm_setzero_si128();

    __m128i l, r, eq, nm, continue_mask;
    unsigned int m;
    size_t i = 0;

    do {
        l = _mm_loadu_si128(lp + i);
        r = _mm_loadu_si128(rp + i);

        eq = _mm_cmpeq_epi8(l, r);
        nm = _mm_cmpeq_epi8(l, all0);

        continue_mask = _mm_andnot_si128(nm, eq);

        m = (unsigned int)_mm_movemask_epi8(continue_mask);

        ++i;
    } while (m == 0xFFFF);

    int idx = __builtin_ctz(~m & 0xFFFF);

    const unsigned char* p0 = reinterpret_cast<const unsigned char*>(s0) + ((i - 1) * 16);
    const unsigned char* p1 = reinterpret_cast<const unsigned char*>(s1) + ((i - 1) * 16);

    return static_cast<int>(p0[idx]) - static_cast<int>(p1[idx]);
}

__attribute__((always_inline))
inline int trailing_memcmp(const void* s1, const void* s2, size_t n) {
    const uint8_t *p1 = (const uint8_t*)s1, *p2 = (const uint8_t*)s2;

    if (n >= 8) {
        uint64_t a, b;
        __builtin_memcpy(&a, p1, 8); __builtin_memcpy(&b, p2, 8);
        if (a != b) {
            return __builtin_bswap64(a) > __builtin_bswap64(b) ? 1 : -1;
        }

        __builtin_memcpy(&a, p1 + n - 8, 8); __builtin_memcpy(&b, p2 + n - 8, 8);
        return (a == b) ? 0 : (__builtin_bswap64(a) > __builtin_bswap64(b) ? 1 : -1);
    }

    if (n >= 4) {
        uint32_t a, b;
        __builtin_memcpy(&a, p1, 4); __builtin_memcpy(&b, p2, 4);
        if (a != b) {
            return __builtin_bswap32(a) > __builtin_bswap32(b) ? 1 : -1;
        }

        __builtin_memcpy(&a, p1 + n - 4, 4); __builtin_memcpy(&b, p2 + n - 4, 4);
        return (a == b) ? 0 : (__builtin_bswap32(a) > __builtin_bswap32(b) ? 1 : -1);
    }

    if (n >= 2) {
        uint16_t a, b;
        __builtin_memcpy(&a, p1, 2); __builtin_memcpy(&b, p2, 2);
        if (a != b) {
            return __builtin_bswap16(a) > __builtin_bswap16(b) ? 1 : -1;
        }

        __builtin_memcpy(&a, p1 + n - 2, 2); __builtin_memcpy(&b, p2 + n - 2, 2);
        return (a == b) ? 0 : (__builtin_bswap16(a) > __builtin_bswap16(b) ? 1 : -1);
    }

    return n ? (int)*p1 - (int)*p2 : 0;
}

extern "C" int __cdecl __wrap_memcmp(const void *s1, const void *s2, size_t n) {
    const unsigned char *p1 = (const unsigned char *)s1;
    const unsigned char *p2 = (const unsigned char *)s2;

    while (n >= 16) {
        __m128i v1 = _mm_loadu_si128((const __m128i *)p1);
        __m128i v2 = _mm_loadu_si128((const __m128i *)p2);
        __m128i cmp = _mm_cmpeq_epi8(v1, v2);
        uint32_t mask = _mm_movemask_epi8(cmp);

        if (mask != 0xFFFF) {
            uint32_t first_mismatch = __builtin_ctz(~mask);
            return (int)p1[first_mismatch] - (int)p2[first_mismatch];
        }
        p1 += 16;
        p2 += 16;
        n -= 16;
    }

    return trailing_memcmp(p1, p2, n);
}
