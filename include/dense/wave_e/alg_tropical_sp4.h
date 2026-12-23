#ifndef ALG_TROPICAL_SP4_H
#define ALG_TROPICAL_SP4_H

/*
 * alg_tropical_sp4.h — Pillar 3:
 *   (A) Tropical (min, +) Zero-Hardware-Multiplier Matrix/Viterbi/SAT Engine
 *   (B) Exact-Integer D = -4 Symplectic Sp(4, Z/65521Z) ~= Spin(5) Reversible
 *       Clocks (HWM1-Sp4) & 0-Byte Activation History Layers (RevAct-Sp4).
 */

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ALG_TROP_INF   0x3FFFFFFF
#define ALG_SP4_PRIME  65521u

typedef struct {
    uint16_t m[4][4]; /* 32 B exact Sp(4, Z/65521Z) matrix */
} AlgSp4Mat;

typedef struct {
    uint16_t v[4]; /* (q0, q1, p0, p1) canonical dual phase-space pair */
} AlgSp4Vec;

#ifdef __cplusplus
static_assert(sizeof(AlgSp4Mat) == 32, "AlgSp4Mat must be 32 B");
static_assert(sizeof(AlgSp4Vec) == 8, "AlgSp4Vec must be 8 B");
#else
_Static_assert(sizeof(AlgSp4Mat) == 32, "AlgSp4Mat must be 32 B");
_Static_assert(sizeof(AlgSp4Vec) == 8, "AlgSp4Vec must be 8 B");
#endif

/* Tropical (min, +) zero-multiplier GEMM: C[i,j] = min_k (A[i,k] + B[k,j])
 * Strictly NO multiplication instructions in inner loop (verified via objdump)! */
void      alg_tropical_gemm_i32(const int32_t *restrict A, const int32_t *restrict B, int32_t *restrict C,
                                uint32_t M, uint32_t K, uint32_t N);

/* Exact integer Sp(4, Z/65521Z) (D = -4) primitives */
AlgSp4Mat alg_sp4_id(void);
AlgSp4Mat alg_sp4_shear_upper(uint16_t s00, uint16_t s01, uint16_t s11); /* [[I, S], [0, I]], S = S^T */
AlgSp4Mat alg_sp4_shear_lower(uint16_t t00, uint16_t t01, uint16_t t11); /* [[I, 0], [T, I]], T = T^T */
AlgSp4Mat alg_sp4_mul(AlgSp4Mat a, AlgSp4Mat b);
AlgSp4Mat alg_sp4_inv(AlgSp4Mat a); /* Closed-form exact inverse: M^-1 = -J M^T J (mod 65521) */
int32_t   alg_sp4_is_symplectic(AlgSp4Mat a); /* Exact check: M^T J M == J (mod 65521) */
AlgSp4Vec alg_sp4_apply(AlgSp4Mat m, AlgSp4Vec x);

/* Exact integer symplectic bilinear form omega(u, v) = u0*v2 + u1*v3 - u2*v0 - u3*v1 (mod 65521) */
uint32_t  alg_sp4_omega(AlgSp4Vec u, AlgSp4Vec v);

/* RevAct-Sp4: 1,000-layer deep reversible symplectic neural block (0 B activation history!) */
AlgSp4Vec alg_revact_sp4_forward(AlgSp4Vec x, uint32_t n_layers, uint32_t seed);
AlgSp4Vec alg_revact_sp4_inverse(AlgSp4Vec y, uint32_t n_layers, uint32_t seed);

uint64_t  alg_tropical_sp4_selfcheck(uint32_t *trop_ok_out,
                                     uint32_t *sp4_symp_ok_out,
                                     uint32_t *rev1000_exact_out,
                                     uint32_t *tamper_caught_out);

#ifdef __cplusplus
}
#endif

#endif /* ALG_TROPICAL_SP4_H */
