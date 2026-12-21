/* Crystallized by softforge_compose rsqrt_reduce_newton (Pure-Softspace N2..N6 | HWM1 composed(HWM1 c=0xbe6d5d04 v=0xb1b65b4a | HWM1 c=0x57183c40 v=0x727b8c81)) */
/* SF_META kind=rsqrt_reduce_newton lo=16384 mid=32768 split=46341 hi=65536 max_err=1 s0=rsq0 s1=rsq1 */
#ifndef SF_CRYSTAL_rsqrtq16_H
#define SF_CRYSTAL_rsqrtq16_H
#include <stdint.h>
#ifdef __CUDACC__
#define rsqrtq16_HD __host__ __device__ static __forceinline__
#else
#define rsqrtq16_HD static inline
#endif
#ifdef __CUDACC__
#define rsq0_HD __host__ __device__ static __forceinline__
#else
#define rsq0_HD static inline
#endif
rsq0_HD uint64_t rsq0_eval_inline(uint64_t x, uint64_t y) {
    (void)y; int64_t xi = (int64_t)x;
    int64_t s = xi;
    int64_t acc = -504673612LL;
    acc = ((acc * s) >> 16u) + 1277346528LL;
    acc = ((acc * s) >> 16u) + -1276585240LL;
    acc = ((acc * s) >> 16u) + 761654197LL;
    return (uint64_t)((acc + (1LL << 11u)) >> 12u);
}
#ifdef __CUDACC__
#define rsq1_HD __host__ __device__ static __forceinline__
#else
#define rsq1_HD static inline
#endif
rsq1_HD uint64_t rsq1_eval_inline(uint64_t x, uint64_t y) {
    (void)y; int64_t xi = (int64_t)x;
    int64_t s = xi;
    int64_t acc = -150487189LL;
    acc = ((acc * s) >> 16u) + 538210049LL;
    acc = ((acc * s) >> 16u) + -760047734LL;
    acc = ((acc * s) >> 16u) + 640751745LL;
    return (uint64_t)((acc + (1LL << 11u)) >> 12u);
}
rsqrtq16_HD uint64_t rsqrtq16_eval_inline(uint64_t x, uint64_t y) {
    (void)y;
    int64_t xi = (int64_t)x;
    uint64_t m_lo = (uint64_t)((xi - 32768LL) >> 63u);
    uint64_t u = x + (x & m_lo);
    uint64_t a = rsq0_eval_inline(u, 0ULL);
    uint64_t b = rsq1_eval_inline(u, 0ULL);
    uint64_t m_sp = (uint64_t)(((int64_t)u - 46341LL) >> 63u);
    int64_t ys = (int64_t)(b ^ ((a ^ b) & m_sp));
    int64_t y2 = (ys * ys) >> 8u;
    int64_t uy2 = ((int64_t)u * y2 + 32768LL) >> 16u;
    int64_t yn = (ys * (50331648LL - uy2) + (1LL << 24u)) >> 25u;
    int64_t y_hi = (yn * 92682LL + 32768LL) >> 16u;
    uint64_t out = (uint64_t)yn ^ (((uint64_t)y_hi ^ (uint64_t)yn) & m_lo);
    return out;
}
#endif
