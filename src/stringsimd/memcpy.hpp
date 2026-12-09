#ifndef MEMCPY_HPP
#define MEMCPY_HPP

#include <cstdint>

namespace str_simd {
    void* _mesa_streaming_load_memcpy(void* __restrict dst, const void* __restrict src, size_t len);
    void *memcpy_avx2(void * __restrict dst, const void * __restrict src, size_t len);
    void* memcpy_movsb(void* dst, const void* src, size_t n);
}

#endif
