/* Crystallized by softforge_compose pw2_fixedpt (Pure-Softspace N2..N6 | HWM1 composed(HWM1 c=0x5cf1ad45 v=0x2b32619c | HWM1 c=0x7617088f v=0x41389bfd)) */
/* SF_META kind=pw2_fixedpt lo=0 split=32768 hi=65536 max_err=1 s0=exp2q160 s1=exp2q161 */
#ifndef SF_CRYSTAL_exp2q16_H
#define SF_CRYSTAL_exp2q16_H
#include <stdint.h>
#ifdef __CUDACC__
#define exp2q16_HD __host__ __device__ static __forceinline__
#else
#define exp2q16_HD static inline
#endif
#ifdef __CUDACC__
#define exp2q160_HD __host__ __device__ static __forceinline__
#else
#define exp2q160_HD static inline
#endif
exp2q160_HD uint64_t exp2q160_eval_inline(uint64_t x, uint64_t y) {
    (void)y; int64_t xi = (int64_t)x;
    int64_t s = xi;
    int64_t acc = 17845004LL;
    acc = ((acc * s) >> 16u) + 63495467LL;
    acc = ((acc * s) >> 16u) + 186171374LL;
    acc = ((acc * s) >> 16u) + 268433493LL;
    return (uint64_t)((acc + (1LL << 11u)) >> 12u);
}
#ifdef __CUDACC__
#define exp2q161_HD __host__ __device__ static __forceinline__
#else
#define exp2q161_HD static inline
#endif
exp2q161_HD uint64_t exp2q161_eval_inline(uint64_t x, uint64_t y) {
    (void)y; int64_t xi = (int64_t)x;
    int64_t s = xi;
    int64_t acc = 25158834LL;
    acc = ((acc * s) >> 16u) + 52125895LL;
    acc = ((acc * s) >> 16u) + 192277305LL;
    acc = ((acc * s) >> 16u) + 267306846LL;
    return (uint64_t)((acc + (1LL << 11u)) >> 12u);
}
exp2q16_HD uint64_t exp2q16_eval_inline(uint64_t x, uint64_t y) {
    uint64_t a = exp2q160_eval_inline(x, y);
    uint64_t b = exp2q161_eval_inline(x, y);
    uint64_t m = (uint64_t)(((int64_t)x - 32768LL) >> 63u);
    return b ^ ((a ^ b) & m);
}
#endif
