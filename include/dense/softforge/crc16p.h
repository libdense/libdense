/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x8477e39e v=0x5fd9f477) */
#ifndef SF_CRYSTAL_crc16p_H
#define SF_CRYSTAL_crc16p_H
#include <stdint.h>
#ifdef __CUDACC__
#define crc16p_HD __host__ __device__ static __forceinline__
#else
#define crc16p_HD static inline
#endif
crc16p_HD uint64_t crc16p_clmul16(uint64_t a, uint64_t b) {
    uint64_t r = 0ULL;
#define SF_CM(i) r ^= (a << (i)) & (0ULL - ((b >> (i)) & 1ULL))
    SF_CM(0);SF_CM(1);SF_CM(2);SF_CM(3);SF_CM(4);SF_CM(5);SF_CM(6);SF_CM(7);
    SF_CM(8);SF_CM(9);SF_CM(10);SF_CM(11);SF_CM(12);SF_CM(13);SF_CM(14);SF_CM(15);
#undef SF_CM
    return r;
}
crc16p_HD uint64_t crc16p_eval_inline(uint64_t x, uint64_t y) {
    uint64_t t = ((x >> 8u) ^ (y & 0xFFULL)) & 0xFFULL;
    uint64_t q = crc16p_clmul16(0x14dULL, t) >> 8u;
    return ((x << 8u) ^ crc16p_clmul16(0x5875ULL, q)) & 0xffffULL;
}
#endif
