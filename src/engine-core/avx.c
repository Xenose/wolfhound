#include<wh-core/avx.h>

static void _default_avx_u_store_i8(i8* dst, const i8* src, size_t count);

// Function pointers
static void (*_avx_u_store_i8)(i8* dst, const i8* src, size_t count) = &_default_avx_u_store_i8;

// Default non avx functions
static void _default_avx_u_store_i8(i8* dst, const i8* src, size_t count) {
    for (size_t i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// public wrapper functions
void wh_avx_u_store_i8(i8* dst, const i8* src, size_t count) {
    _avx_u_store_i8(dst, src, count);
}

void wh_avx_init(wh_avx_e requested_avx_level) {
}
