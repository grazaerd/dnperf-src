#include <xmmintrin.h>
#include "strcasecmp.hpp"

namespace str_simd {

// https://github.com/technosaurus/BQC?tab=CC0-1.0-1-ov-file

int strcasecmp_sse2v3(const char* s0, const char* s1) {
    const __m128i all0    = _mm_setzero_si128();
    const __m128i allones = _mm_set1_epi8(static_cast<char>(0xFF));
    const __m128i upper_mask = _mm_set1_epi8(static_cast<char>(0xDF));

    const __m128i* lp = reinterpret_cast<const __m128i*>(s0);
    const __m128i* rp = reinterpret_cast<const __m128i*>(s1);

    __m128i l, r;
    unsigned int m;
    size_t i = 0;

    do {
        l = _mm_loadu_si128(lp + i);
        r = _mm_loadu_si128(rp + i);

        const __m128i cl        = _mm_and_si128(l, upper_mask);
        const __m128i cr        = _mm_and_si128(r, upper_mask);
        const __m128i null_mask = _mm_cmpeq_epi8(l, all0);
        const __m128i eq        = _mm_cmpeq_epi8(cl, cr);

        m = static_cast<unsigned int>(
            _mm_movemask_epi8(_mm_or_si128(null_mask, _mm_andnot_si128(eq, allones)))
        );
        ++i;
    } while (!m);

    const int idx = __builtin_ctz(m);
    const unsigned char* p0 = reinterpret_cast<const unsigned char*>(s0) + ((i - 1) * 16);
    const unsigned char* p1 = reinterpret_cast<const unsigned char*>(s1) + ((i - 1) * 16);
    return static_cast<int>(p0[idx]) - static_cast<int>(p1[idx]);
}

}
