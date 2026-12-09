#include <cstdint>
#include <cstring>
#include <immintrin.h>

#include "memcpy.hpp"

namespace str_simd {
#define MIN2(a, b) ((a) < (b) ? (a) : (b))
#define ALIGN(value, alignment) (((value) + ((alignment) - 1)) & ~((alignment) - 1))
__attribute__((target("avx2,bmi")))
void *_mesa_streaming_load_memcpy(void *dst, const void *src, size_t size) {
    void *result = dst;
    unsigned char *d = static_cast<unsigned char *>(dst);
    const unsigned char *s = static_cast<const unsigned char *>(src);
    if (size <= 16) {
        switch (size) {
            case 0: return result;
            case 1: *reinterpret_cast<uint8_t *>(dst) = *reinterpret_cast<const uint8_t *>(src); break;
            case 2: *reinterpret_cast<uint16_t *>(dst) = *reinterpret_cast<const uint16_t *>(src); break;
            case 3:
                *reinterpret_cast<uint16_t *>(dst) = *reinterpret_cast<const uint16_t *>(src);
                d[2] = s[2];
                break;
            case 4: *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src); break;
            case 5:
                *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src);
                d[4] = s[4];
                break;
            case 6:
                *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 4) = *reinterpret_cast<const uint16_t *>(s + 4);
                break;
            case 7:
                *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 4) = *reinterpret_cast<const uint16_t *>(s + 4);
                d[6] = s[6];
                break;
            case 8: *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src); break;
            case 9:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                d[8] = s[8];
                break;
            case 10:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 8) = *reinterpret_cast<const uint16_t *>(s + 8);
                break;
            case 11:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 8) = *reinterpret_cast<const uint16_t *>(s + 8);
                d[10] = s[10];
                break;
            case 12:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                break;
            case 13:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                d[12] = s[12];
                break;
            case 14:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                *reinterpret_cast<uint16_t *>(d + 12) = *reinterpret_cast<const uint16_t *>(s + 12);
                break;
            case 15:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                *reinterpret_cast<uint16_t *>(d + 12) = *reinterpret_cast<const uint16_t *>(s + 12);
                d[14] = s[14];
                break;
            case 16:
                _mm_storeu_si128(reinterpret_cast<__m128i *>(dst), _mm_loadu_si128(reinterpret_cast<const __m128i *>(src)));
                break;
        }
        return result;
    }

    while (((uintptr_t)d & 31) && size) {
        *d++ = *s++;
        --size;
    }

    while (size >= 128) {

        __m256i chunk1 = _mm256_stream_load_si256(reinterpret_cast<const __m256i *>(s));
        __m256i chunk2 = _mm256_stream_load_si256(reinterpret_cast<const __m256i *>(s + 32));
        __m256i chunk3 = _mm256_stream_load_si256(reinterpret_cast<const __m256i *>(s + 64));
        __m256i chunk4 = _mm256_stream_load_si256(reinterpret_cast<const __m256i *>(s + 96));

        _mm256_stream_si256(reinterpret_cast<__m256i *>(d), chunk1);
        _mm256_stream_si256(reinterpret_cast<__m256i *>(d + 32), chunk2);
        _mm256_stream_si256(reinterpret_cast<__m256i *>(d + 64), chunk3);
        _mm256_stream_si256(reinterpret_cast<__m256i *>(d + 96), chunk4);

        d += 128;
        s += 128;
        size -= 128;
    }

    if (size >= 16) {
        __m128i chunk = _mm_loadu_si128(reinterpret_cast<const __m128i *>(s));
        _mm_storeu_si128(reinterpret_cast<__m128i *>(d), chunk);
        d += 16;
        s += 16;
        size -= 16;
    }

    while (size--) {
        *d++ = *s++;
    }

    return result;
}
__attribute__((target("avx")))
void *memcpy_avx2(void * __restrict dst, const void * __restrict src, size_t len) {
    uint8_t *d = (uint8_t*)dst;
    const uint8_t *s = (const uint8_t*)src;
    size_t i;

    // 1) Small copy fallback
    if (len <= 16) {
        switch (len) {
            case 0: return dst;
            case 1: *reinterpret_cast<uint8_t *>(dst) = *reinterpret_cast<const uint8_t *>(src); break;
            case 2: *reinterpret_cast<uint16_t *>(dst) = *reinterpret_cast<const uint16_t *>(src); break;
            case 3:
                *reinterpret_cast<uint16_t *>(dst) = *reinterpret_cast<const uint16_t *>(src);
                d[2] = s[2];
                break;
            case 4: *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src); break;
            case 5:
                *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src);
                d[4] = s[4];
                break;
            case 6:
                *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 4) = *reinterpret_cast<const uint16_t *>(s + 4);
                break;
            case 7:
                *reinterpret_cast<uint32_t *>(dst) = *reinterpret_cast<const uint32_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 4) = *reinterpret_cast<const uint16_t *>(s + 4);
                d[6] = s[6];
                break;
            case 8: *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src); break;
            case 9:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                d[8] = s[8];
                break;
            case 10:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 8) = *reinterpret_cast<const uint16_t *>(s + 8);
                break;
            case 11:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint16_t *>(d + 8) = *reinterpret_cast<const uint16_t *>(s + 8);
                d[10] = s[10];
                break;
            case 12:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                break;
            case 13:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                d[12] = s[12];
                break;
            case 14:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                *reinterpret_cast<uint16_t *>(d + 12) = *reinterpret_cast<const uint16_t *>(s + 12);
                break;
            case 15:
                *reinterpret_cast<uint64_t *>(dst) = *reinterpret_cast<const uint64_t *>(src);
                *reinterpret_cast<uint32_t *>(d + 8) = *reinterpret_cast<const uint32_t *>(s + 8);
                *reinterpret_cast<uint16_t *>(d + 12) = *reinterpret_cast<const uint16_t *>(s + 12);
                d[14] = s[14];
                break;
            case 16:
                _mm_storeu_si128(reinterpret_cast<__m128i *>(dst), _mm_loadu_si128(reinterpret_cast<const __m128i *>(src)));
                break;
        }
        return dst;
    }

    size_t blocks = len / 128;
    for (i = 0; i < blocks; ++i) {
        __m256i m0 = _mm256_loadu_si256((__m256i*)(s +  0));
        __m256i m1 = _mm256_loadu_si256((__m256i*)(s + 32));
        __m256i m2 = _mm256_loadu_si256((__m256i*)(s + 64));
        __m256i m3 = _mm256_loadu_si256((__m256i*)(s + 96));
        _mm256_storeu_si256((__m256i*)(d +  0), m0);
        _mm256_storeu_si256((__m256i*)(d + 32), m1);
        _mm256_storeu_si256((__m256i*)(d + 64), m2);
        _mm256_storeu_si256((__m256i*)(d + 96), m3);
        s += 128;
        d += 128;
    }
    // 4) Tail copy for remaining bytes
    size_t tail = len & 127;
    for (i = 0; i < tail; ++i) d[i] = s[i];
    return dst;
}
void* memcpy_movsb(void* dst, const void* src, size_t n) {

        asm volatile (
            "std\n"          // Set direction flag (decrement addresses)
            "rep movsb\n"
            "cld\n"         // Clear direction flag (restore default)
            : "+S"(dst), "+D"(src), "+c"(n)
            :
            : "memory"
        );

    return dst;
}
}
