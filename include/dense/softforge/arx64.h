/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x6e1e1463 v=0x14c49ea0) */
#ifndef SF_CRYSTAL_arx64_H
#define SF_CRYSTAL_arx64_H
#include <stdint.h>
#ifdef __CUDACC__
#define arx64_HD __host__ __device__ static __forceinline__
#else
#define arx64_HD static inline
#endif
arx64_HD uint64_t arx64_eval_inline(uint64_t x, uint64_t y) {
    (void)y;
    x ^= x >> 30u; x *= 0xdefd8fed2a199361ULL;
    x ^= x >> 26u; x *= 0x50528cf940eb479dULL;
    return x ^ (x >> 28u);
}
arx64_HD uint64_t arx64_xinv(uint64_t x,uint32_t s){uint64_t r=x;for(uint32_t sh=s;sh<64u&&sh>0u;sh<<=1u)r^=r>>sh;return r;}
arx64_HD uint64_t arx64_inv_inline(uint64_t y){
    y=arx64_xinv(y,28u)*0x461c094d69f476b5ULL;
    y=arx64_xinv(y,26u)*0x322aa68a315c50a1ULL;
    return arx64_xinv(y,30u);
}
#endif
