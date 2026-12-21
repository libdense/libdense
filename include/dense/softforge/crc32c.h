/* Crystallized by softforge (Pure-Softspace/Softerspace N2/N3a/N3b/N4/N5/N6 | HWM1 c=0x215aafb5 v=0x53d64534) */
#ifndef SF_CRYSTAL_crc32c_H
#define SF_CRYSTAL_crc32c_H
#include <stdint.h>
#ifdef __CUDACC__
#define crc32c_HD __host__ __device__ static __forceinline__
#else
#define crc32c_HD static inline
#endif
crc32c_HD uint64_t crc32c_clmul16(uint64_t a, uint64_t b) {
    uint64_t r = 0ULL;
#define SF_CM(i) r ^= (a << (i)) & (0ULL - ((b >> (i)) & 1ULL))
    SF_CM(0);SF_CM(1);SF_CM(2);SF_CM(3);SF_CM(4);SF_CM(5);SF_CM(6);SF_CM(7);
    SF_CM(8);SF_CM(9);SF_CM(10);SF_CM(11);SF_CM(12);SF_CM(13);SF_CM(14);SF_CM(15);
#undef SF_CM
    return r;
}
crc32c_HD uint64_t crc32c_eval_inline(uint64_t x, uint64_t y) {
    uint64_t t = ((x >> 24u) ^ (y & 0xFFULL)) & 0xFFULL;
    uint64_t q = crc32c_clmul16(0x11fULL, t) >> 8u;
    return ((x << 8u) ^ crc32c_clmul16(0x1edc6f41ULL, q)) & 0xffffffffULL;
}
#endif
