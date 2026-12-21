/* Crystallized by softforge_compose pipeline (Pure-Softspace N2..N6 | HWM1 composed(HWM1 c=0xe902d7db v=0x51a8d5be | HWM1 c=0x075ff804 v=0xccfa6ce0 | HWM1 c=0x4dd84d93 v=0xb68e27c8)) */
/* SF_META kind=morton2d stages=ms4,ms2,ms1 */
#ifndef SF_CRYSTAL_morton2d_H
#define SF_CRYSTAL_morton2d_H
#include <stdint.h>
#ifdef __CUDACC__
#define morton2d_HD __host__ __device__ static __forceinline__
#else
#define morton2d_HD static inline
#endif
#ifdef __CUDACC__
#define ms4_HD __host__ __device__ static __forceinline__
#else
#define ms4_HD static inline
#endif
ms4_HD uint64_t ms4_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r0 = r0 & 0x00ff00ff00ff00ffULL;
    r3 = r0 << 4u;
    r0 = r0 | r3;
    return r0 & 0x0000000000000f0fULL;
}
#ifdef __CUDACC__
#define ms2_HD __host__ __device__ static __forceinline__
#else
#define ms2_HD static inline
#endif
ms2_HD uint64_t ms2_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r2 = r0 << 2u;
    r0 = r0 ^ ((r3 ^ r0) & r2);
    return r0 & 0x0000000000003333ULL;
}
#ifdef __CUDACC__
#define ms1_HD __host__ __device__ static __forceinline__
#else
#define ms1_HD static inline
#endif
ms1_HD uint64_t ms1_eval_inline(uint64_t x, uint64_t y) {
    uint64_t r0 = x, r1 = y, r2 = 0ULL, r3 = ~0ULL; (void)r1; (void)r2; (void)r3;
    r1 = r0 + r0;
    r0 = r0 | r1;
    return r0 & 0x0000000000005555ULL;
}
morton2d_HD uint64_t morton2d_spread8(uint64_t v) {
    v = ms4_eval_inline(v, 0ULL);
    v = ms2_eval_inline(v, 0ULL);
    return ms1_eval_inline(v, 0ULL);
}
morton2d_HD uint64_t morton2d_eval_inline(uint64_t x, uint64_t y) {
    return morton2d_spread8(x) | (morton2d_spread8(y) << 1u);
}
#endif
