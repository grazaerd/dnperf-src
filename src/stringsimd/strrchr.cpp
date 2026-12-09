#include <bit>
#include <immintrin.h>

#include "strrchr.hpp"

namespace str_simd {

// Do not use outside of DN
const char* strrchr_sse2(const char* str, char ch) {
    const __m128i char_vec = _mm_set1_epi8(ch);
    const __m128i zero_vec = _mm_setzero_si128();
    const __m128i* sse_ptr = std::bit_cast<const __m128i*>(str);
    const char* last_match = nullptr;

    while (true) {
        __m128i chunk = _mm_loadu_si128(sse_ptr);
        __m128i eq_char = _mm_cmpeq_epi8(chunk, char_vec);
        __m128i eq_null = _mm_cmpeq_epi8(chunk, zero_vec);

        unsigned null_mask = _mm_movemask_epi8(eq_null);
        unsigned char_mask = _mm_movemask_epi8(eq_char);

        if (null_mask) {
            int null_index = __builtin_ctz(null_mask);
            char_mask &= (1U << null_index) - 1;
        }

        if (char_mask) {
            int index = 31 - __builtin_clz(char_mask);
            last_match = std::bit_cast<const char*>(sse_ptr) + index;
        }

        if (null_mask) break;
        ++sse_ptr;
    }

    return last_match;
}

}
