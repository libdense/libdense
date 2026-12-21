/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x1a31ca0d v=0x24924911) */
#ifndef SF_CRYSTAL_gf256_H
#define SF_CRYSTAL_gf256_H
#include <stdint.h>
#ifdef __CUDACC__
#define gf256_HD __host__ __device__ static __forceinline__
#else
#define gf256_HD static inline
#endif
gf256_HD uint64_t gf256_clmul16(uint64_t a, uint64_t b) {
    uint64_t r = 0ULL;
#define SF_CM(i) r ^= (a << (i)) & (0ULL - ((b >> (i)) & 1ULL))
    SF_CM(0);SF_CM(1);SF_CM(2);SF_CM(3);SF_CM(4);SF_CM(5);SF_CM(6);SF_CM(7);
    SF_CM(8);SF_CM(9);SF_CM(10);SF_CM(11);SF_CM(12);SF_CM(13);SF_CM(14);SF_CM(15);
#undef SF_CM
    return r;
}
gf256_HD uint64_t gf256_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r1 = gf256_clmul16(r0, r1);
    r2 = r1 >> 8u;
    r0 = r1 & 0x00000000000000ffULL;
    r2 = gf256_clmul16(r2, 0x000000000000001bULL);
    r0 = r0 ^ r2;
    r2 = r2 >> 8u;
    r2 = gf256_clmul16(r2, 0x000000000000001bULL);
    r0 = r0 ^ r2;
    return r0 & 0x00000000000000ffULL;
}
#endif
