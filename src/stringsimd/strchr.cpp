#include <bit>
#include <immintrin.h>

#include "strchr.hpp"

namespace str_simd {

const char* strchr_sse2(const char* str, char ch) {
    const __m128i char_vector = _mm_set1_epi8(ch);
    const __m128i zero_vector = _mm_setzero_si128();
    const __m128i* ptr = reinterpret_cast<const __m128i*>(str);
    for (;;) {
        const __m128i chunk = _mm_loadu_si128(ptr++);
        const __m128i cmp = _mm_or_si128(
            _mm_cmpeq_epi8(chunk, char_vector),
            _mm_cmpeq_epi8(chunk, zero_vector));

        unsigned mask = _mm_movemask_epi8(cmp);
        if (mask) {
            int index = __builtin_ctz(mask);
            const char* result = reinterpret_cast<const char*>(ptr-1) + index;
            return *result == ch ? result : nullptr;
        }
    }
}
__attribute__((target("avx2,bmi")))
const char* strchr_avx2(const char* str, char ch) {
    const __m256i char_vector = _mm256_set1_epi8(ch);
    const __m256i zero_vector = _mm256_setzero_si256();
    const __m256i* ptr = std::bit_cast<const __m256i*>(str);

    for (size_t offset = 0; /**/; ptr++, offset += 32) {
        const __m256i chunk = _mm256_loadu_si256(ptr);

        const __m256i cmp = _mm256_or_si256(
                            _mm256_cmpeq_epi8(chunk, char_vector),
                            _mm256_cmpeq_epi8(chunk, zero_vector));
        const unsigned int combined_mask = static_cast<unsigned int>(_mm256_movemask_epi8(cmp));

        if (combined_mask) {
            int index = __builtin_ctz(combined_mask);
            if (str[offset + static_cast<size_t>(index)] == '\0') {
                return nullptr;
            }
            return str + offset + index;
        }
    }
}

}
