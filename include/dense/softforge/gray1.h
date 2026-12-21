/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x4191d2a9 v=0xff3f1eae) */
#ifndef SF_CRYSTAL_gray1_H
#define SF_CRYSTAL_gray1_H
#include <stdint.h>
#ifdef __CUDACC__
#define gray1_HD __host__ __device__ static __forceinline__
#else
#define gray1_HD static inline
#endif
gray1_HD uint64_t gray1_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r0 = r0 ^ (r0 >> 1u);
    return r0 & 0xffffffffffffffffULL;
}
#endif
