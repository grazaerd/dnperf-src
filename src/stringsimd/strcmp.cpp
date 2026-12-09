#include <immintrin.h>

#include "strcmp.hpp"
#include "../log.hpp"
namespace str_simd {

// https://github.com/technosaurus/BQC?tab=CC0-1.0-1-ov-file

// https://godbolt.org/z/qsvjzT34q
// __attribute__((target("avx,bmi")))

// Log logger("H:\\strcmp.log");

int strcmp_sse2(const char* s0, const char* s1) {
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

}
