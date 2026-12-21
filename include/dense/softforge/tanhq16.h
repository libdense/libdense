/* Crystallized by softforge_compose pw2_fixedpt (Pure-Softspace N2..N6 | HWM1 composed(HWM1 c=0xd3d1d99d v=0x11ab5c93 | HWM1 c=0xcdb98f13 v=0xab912b69)) */
/* SF_META kind=pw2_fixedpt lo=0 split=55706 hi=101581 max_err=1 s0=tanhq160 s1=tanhq161 */
#ifndef SF_CRYSTAL_tanhq16_H
#define SF_CRYSTAL_tanhq16_H
#include <stdint.h>
#ifdef __CUDACC__
#define tanhq16_HD __host__ __device__ static __forceinline__
#else
#define tanhq16_HD static inline
#endif
#ifdef __CUDACC__
#define tanhq160_HD __host__ __device__ static __forceinline__
#else
#define tanhq160_HD static inline
#endif
tanhq160_HD uint64_t tanhq160_eval_inline(uint64_t x, uint64_t y) {
    (void)y; int64_t xi = (int64_t)x;
    int64_t s = (xi * xi) >> 16u;
    int64_t acc = -8082593LL;
    acc = ((acc * s) >> 16u) + 32839297LL;
    acc = ((acc * s) >> 16u) + -88945170LL;
    acc = ((acc * s) >> 16u) + 268409819LL;
    return (uint64_t)(((acc * xi) + (1LL << 27u)) >> 28u);
}
#ifdef __CUDACC__
#define tanhq161_HD __host__ __device__ static __forceinline__
#else
#define tanhq161_HD static inline
#endif
tanhq161_HD uint64_t tanhq161_eval_inline(uint64_t x, uint64_t y) {
    (void)y; int64_t xi = (int64_t)x;
    int64_t s = xi;
    int64_t acc = 28612043LL;
    acc = ((acc * s) >> 16u) + -171436976LL;
    acc = ((acc * s) >> 16u) + 369751955LL;
    acc = ((acc * s) >> 16u) + -22489647LL;
    return (uint64_t)((acc + (1LL << 11u)) >> 12u);
}
tanhq16_HD uint64_t tanhq16_eval_inline(uint64_t x, uint64_t y) {
    uint64_t a = tanhq160_eval_inline(x, y);
    uint64_t b = tanhq161_eval_inline(x, y);
    uint64_t m = (uint64_t)(((int64_t)x - 55706LL) >> 63u);
    return b ^ ((a ^ b) & m);
}
#endif
