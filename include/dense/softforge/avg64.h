/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x49e34aad v=0xffa18542) */
#ifndef SF_CRYSTAL_avg64_H
#define SF_CRYSTAL_avg64_H
#include <stdint.h>
#ifdef __CUDACC__
#define avg64_HD __host__ __device__ static __forceinline__
#else
#define avg64_HD static inline
#endif
avg64_HD uint64_t avg64_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r3 = r0 & r1;
    r1 = r0 ^ r1;
    r0 = r1 >> 1u;
    r0 = r0 + r3;
    return r0 & 0xffffffffffffffffULL;
}
#endif
