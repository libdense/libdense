#ifndef ALG_SUPERCAVITY8_GOLAY24_H
#define ALG_SUPERCAVITY8_GOLAY24_H

/*
 * alg_supercavity8_golay24.h — Pillar 4:
 *   (A) L2-Resident Compute-by-Projection Zero-Weight-Table (+8 | -8) Super-Cavity Heads:
 *       Exact integer 8D Octonion Spin(8) Triality (V_8, S_8^+, S_8^-) paired with -8D Sp(8)
 *       symplectic residual + N3a vacuum skip + N2 sparse XOR deltas (64 B-256 B master!).
 *   (B) Exact 24D Extended Binary Golay [24, 12, 8] In-Register ECC (corrects 100% of 1..3-bit errors!).
 *   (C) Constructive D=16 Hurwitz Sedenion Zero-Divisor Negative Control guard.
 */

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int64_t e[8]; /* Exact integer Octonion (D = +8) */
} AlgOct8;

/* 64 B Master Manifold Descriptor generating 65,536 Q/K/V embeddings in registers (0 B table!) */
typedef struct {
    int16_t  base_q12[8];   /* 16 B master Octonion seed */
    int16_t  tri_q12[8];    /* 16 B Spin(8) Triality coupling */
    int16_t  sp8_diag[8];   /* 16 B -8D Sp(8) symplectic dual weights */
    uint32_t n2_xor_seed;   /*  4 B sparse N2 XOR delta seed */
    uint32_t vac_thresh;    /*  4 B N3a vacuum-skip threshold */
    uint32_t key_id;        /*  4 B manifold identity */
    uint32_t mac32;         /*  4 B Pass-H ARX MAC32 */
} AlgSuperManifold64;

#ifdef __cplusplus
static_assert(sizeof(AlgSuperManifold64) == 64, "AlgSuperManifold64 must be 64 B");
#else
_Static_assert(sizeof(AlgSuperManifold64) == 64, "AlgSuperManifold64 must be 64 B");
#endif

/* Exact integer Octonion multiplication (Degen 8-square: N(a*b) == N(a)*N(b)) */
AlgOct8  alg_oct_mul(AlgOct8 a, AlgOct8 b);
int64_t  alg_oct_norm2(AlgOct8 a);

/* Constructive D = 16 Hurwitz Sedenion zero-divisor negative control (returns 1 iff N(a*b)==0) */
int32_t  alg_verify_sedenion_zd_d16(void);

/* Compute-by-Projection: synthesize 8D Triality (Q, K, V) in registers for token_id in 0..65535 */
void     alg_super8_project_qkv(const AlgSuperManifold64 *m, uint32_t token_id,
                                int16_t q_out[8], int16_t k_out[8], int16_t v_out[8],
                                uint32_t *n3a_vac_skip_out);

/* Exact 24D Extended Binary Golay [24, 12, 8] in-register encoder & 3-error algebraic decoder */
uint32_t alg_golay24_encode(uint16_t data12);
int32_t  alg_golay24_decode(uint32_t cw24, uint16_t *data12_out, uint32_t *errors_fixed_out);

uint64_t alg_supercavity8_selfcheck(uint32_t *oct_norm_ok_out,
                                    uint32_t *sed_zd_ok_out,
                                    uint32_t *golay_all3_ok_out,
                                    uint32_t *vac_skip_pct_out);

#ifdef __cplusplus
}
#endif

#endif /* ALG_SUPERCAVITY8_GOLAY24_H */
