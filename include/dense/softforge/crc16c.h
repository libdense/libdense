/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0xdacc5ffa v=0x5ce024d4) */
#ifndef SF_CRYSTAL_crc16c_H
#define SF_CRYSTAL_crc16c_H
#include <stdint.h>
#ifdef __CUDACC__
#define crc16c_HD __host__ __device__ static __forceinline__
#else
#define crc16c_HD static inline
#endif
crc16c_HD uint64_t crc16c_clmul16(uint64_t a, uint64_t b) {
    uint64_t r = 0ULL;
#define SF_CM(i) r ^= (a << (i)) & (0ULL - ((b >> (i)) & 1ULL))
    SF_CM(0);SF_CM(1);SF_CM(2);SF_CM(3);SF_CM(4);SF_CM(5);SF_CM(6);SF_CM(7);
    SF_CM(8);SF_CM(9);SF_CM(10);SF_CM(11);SF_CM(12);SF_CM(13);SF_CM(14);SF_CM(15);
#undef SF_CM
    return r;
}
crc16c_HD uint64_t crc16c_eval_inline(uint64_t x, uint64_t y) {
    uint64_t t = ((x >> 8u) ^ (y & 0xFFULL)) & 0xFFULL;
    uint64_t q = crc16c_clmul16(0x111ULL, t) >> 8u;
    return ((x << 8u) ^ crc16c_clmul16(0x1021ULL, q)) & 0xffffULL;
}
#endif
