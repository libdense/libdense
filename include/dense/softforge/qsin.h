/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x58c9f0a3 v=0x1d70e897) */
#ifndef SF_CRYSTAL_qsin_H
#define SF_CRYSTAL_qsin_H
#include <stdint.h>
#ifdef __CUDACC__
#define qsin_HD __host__ __device__ static __forceinline__
#else
#define qsin_HD static inline
#endif
qsin_HD uint64_t qsin_eval_inline(uint64_t x, uint64_t y) {
    (void)y; int64_t xi = (int64_t)x;
    int64_t s = (xi * xi) >> 16u;
    int64_t acc = -49144LL;
    acc = ((acc * s) >> 16u) + 2228803LL;
    acc = ((acc * s) >> 16u) + -44732671LL;
    acc = ((acc * s) >> 16u) + 268433482LL;
    return (uint64_t)(((acc * xi) + (1LL << 27u)) >> 28u);
}
#endif
