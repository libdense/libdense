/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x33be7dec v=0xe5418109) */
#ifndef SF_CRYSTAL_satadd_H
#define SF_CRYSTAL_satadd_H
#include <stdint.h>
#ifdef __CUDACC__
#define satadd_HD __host__ __device__ static __forceinline__
#else
#define satadd_HD static inline
#endif
satadd_HD uint64_t satadd_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r2 = r0 + r1;
    r3 = (uint64_t)((int64_t)r1 >> 63u);
    r1 = (uint64_t)((int64_t)r0 >> 63u);
    r0 = r1 + r3;
    r3 = r2 >> 63u;
    r0 = r0 + r3;
    r3 = (uint64_t)((int64_t)r0 >> 8u);
    r0 = r2 | r3;
    return r0 & 0xffffffffffffffffULL;
}
#endif
