/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0xeaf51743 v=0xf29d8e3f) */
#ifndef SF_CRYSTAL_savg8_H
#define SF_CRYSTAL_savg8_H
#include <stdint.h>
#ifdef __CUDACC__
#define savg8_HD __host__ __device__ static __forceinline__
#else
#define savg8_HD static inline
#endif
savg8_HD uint64_t savg8_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r2 = r0 & r1;
    r1 = r0 ^ r1;
    r0 = r1 >> 1u;
    r0 = r0 & 0x7f7f7f7f7f7f7f7fULL;
    r0 = r0 + r2;
    return r0 & 0xffffffffffffffffULL;
}
#endif
