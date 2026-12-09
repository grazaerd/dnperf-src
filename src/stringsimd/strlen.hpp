#ifndef STRLEN_HPP
#define STRLEN_HPP

// Copyright (c) 2008-2016, Wojciech Muła
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are
// met:
//
// 1. Redistributions of source code must retain the above copyright
//    notice, this list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright
//    notice, this list of conditions and the following disclaimer in the
//    documentation and/or other materials provided with the distribution.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
// IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
// TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
// PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
// HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
// TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
// PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
// LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
// NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

#include <cstring>
#include <cstdint>
#include <immintrin.h>


namespace str_simd {

inline std::uint64_t sse2_strlen2(const char* s) {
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

inline std::uint64_t strlen_sse4(const char* str) {
    const __m128i zero = _mm_setzero_si128();
    std::uint64_t offset = 0ull;
    while(true) {
        __m128i load = _mm_loadu_si128(reinterpret_cast<const __m128i*>(str + offset));
        std::int32_t val = _mm_cmpistri(zero, load, _SIDD_CMP_EQUAL_EACH);

        if (val != 16) {
            return offset + val;
        }

        offset += 16;
    }

}

__attribute__((target("avx2,bmi")))
inline std::uint64_t avx2_strlen2(const char* s) {
    const __m256i zero = _mm256_setzero_si256();
    const char* ptr = s;

    while (true) {
        __m256i data = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr));
        __m256i cmp = _mm256_cmpeq_epi8(data, zero);

        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(cmp));
        if (mask) {
            return static_cast<std::uint64_t>(ptr - s + __builtin_ctz(mask));
        }

        ptr += 32;
    }
}

inline size_t lstrlenW_sse2(const wchar_t* str) {
    if (str == nullptr || *str == 0) {
        return 0;
    }
    const wchar_t* start = str;

    while (true) {
        __m128i chunk;
        std::memcpy(&chunk, str, sizeof(chunk));

        __m128i zeros = _mm_setzero_si128();
        __m128i cmp = _mm_cmpeq_epi16(chunk, zeros);
        unsigned int mask = static_cast<unsigned int>(_mm_movemask_epi8(cmp));

        if (mask != 0) {
            int index = __builtin_ctz(mask) >> 1;
            return static_cast<size_t>((str - start) + index);
        }
        str += 8;
    }
}

inline std::uint64_t sse2_strnlen(const char* s, std::uint64_t maxlen) {
    const __m128i zero = _mm_setzero_si128();
    const char* ptr = s;
    const char* const end = s + maxlen;

    while (ptr + 16 <= end) {
        __m128i data = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ptr));
        __m128i cmp = _mm_cmpeq_epi8(data, zero);
        uint32_t mask = static_cast<uint32_t>(_mm_movemask_epi8(cmp));
        if (mask) {
            return static_cast<std::uint64_t>(ptr - s + __builtin_ctz(mask));
        }
        ptr += 16;
    }

    return maxlen;
}

}

#endif
