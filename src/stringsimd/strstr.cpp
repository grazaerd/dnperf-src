#include "strstr.hpp"

#include <immintrin.h>

namespace str_simd {
// ida
char *__cdecl strstr_sse2(const char *Str, const char *SubStr) {
    const unsigned char n0 = (unsigned char)*SubStr;
    if (n0 == 0)
        return (char *)Str;

    const __m128i zero = _mm_setzero_si128();
    const __m128i vn0  = _mm_set1_epi8((char)n0);
    const char   *p    = Str;

    for (;;) {
        if (((uintptr_t)p & 0xFFFu) <= 0xFF0u) {
            const __m128i  b    = _mm_loadu_si128((const __m128i *)p);
            const unsigned mask = (unsigned)_mm_movemask_epi8(
                _mm_or_si128(_mm_cmpeq_epi8(b, zero),
                             _mm_cmpeq_epi8(b, vn0)));
            if (mask == 0) {
                p += 16;
                continue;
            }
            p += __builtin_ctz(mask);
        }

        if (*p == 0)
            return NULL;
        if ((unsigned char)*p != n0) {
            ++p;
            continue;
        }


        const char *h = p;
        const char *n = SubStr;

        for (;;) {
            if (((uintptr_t)h & 0xFFFu) <= 0xFF0u &&
                ((uintptr_t)n & 0xFFFu) <= 0xFF0u) {
                const __m128i hb   = _mm_loadu_si128((const __m128i *)h);
                const __m128i nb   = _mm_loadu_si128((const __m128i *)n);
                const __m128i eq   = _mm_cmpeq_epi8(hb, nb);
                const __m128i nz   = _mm_cmpeq_epi8(nb, zero);
                const unsigned cont = (unsigned)_mm_movemask_epi8(_mm_andnot_si128(nz, eq));

                if (cont == 0xFFFFu) {
                    h += 16;
                    n += 16;
                    continue;
                }
                const unsigned off = (unsigned)__builtin_ctz(~cont);
                h += off;
                n += off;
            }

            if (*n == 0)
                return (char *)p;
            if (*h != *n)
                break;
            ++h;
            ++n;
        }

        ++p;
    }
}

}
