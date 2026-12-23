#ifndef ALG_HYPERBOLIC_PSL2_H
#define ALG_HYPERBOLIC_PSL2_H

/*
 * alg_hyperbolic_psl2.h — Pillar 1: Exact-Integer Hyperbolic Geometry (H^2 / H^3)
 * built directly on pulsar's HWM1-SL2 prime modulus (PSL(2, Z/65521Z)).
 * Zero floats, zero FMA, zero hot malloc, freestanding ISO C11 / 0-import WASM.
 */

#include <stdint.h>
#include "highwayman.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ALG_PSL2_PRIME 65521u /* HWM_SL2_PRIME exact match */

typedef struct {
    uint16_t a;
    uint16_t b;
    uint16_t c;
    uint16_t d;
} AlgPsl2Mat;

#ifdef __cplusplus
static_assert(sizeof(AlgPsl2Mat) == 8, "AlgPsl2Mat must be 8 B");
#else
_Static_assert(sizeof(AlgPsl2Mat) == 8, "AlgPsl2Mat must be 8 B");
#endif

AlgPsl2Mat alg_psl2_id(void);
AlgPsl2Mat alg_psl2_gen_L(void); /* [[1, 1], [0, 1]] left Farey/hyperbolic branch */
AlgPsl2Mat alg_psl2_gen_R(void); /* [[1, 0], [1, 1]] right Farey/hyperbolic branch */
AlgPsl2Mat alg_psl2_mul(AlgPsl2Mat x, AlgPsl2Mat y);
AlgPsl2Mat alg_psl2_inv(AlgPsl2Mat m);
uint32_t   alg_psl2_det(AlgPsl2Mat m);

/* Encode a binary tree path (depth <= 24, bit k = 0 -> L, 1 -> R) in O(depth) register ops */
AlgPsl2Mat alg_psl2_tree_encode(uint32_t path_bits, uint32_t depth);

/* Exact hyperbolic tree distance via LCA depth (exact in H^2 Farey tree, 0 distortion!) */
uint32_t   alg_psl2_tree_dist(uint32_t path_a, uint32_t depth_a, uint32_t path_b, uint32_t depth_b);

/* Seal an AlgPsl2Mat hyperbolic state directly into a pulsar 88 B HWM1-SL2 frame */
void       alg_psl2_seal_hwm1(AlgPsl2Mat m, int32_t epoch, uint64_t policy,
                              const uint8_t state_root[32], hwm_sl2_t *out_frame);

/* Selfcheck returning bit-exact 64-bit parity digest (0 = failed) */
uint64_t   alg_psl2_selfcheck(uint32_t *det_ok_out, uint32_t *inv_ok_out, uint32_t *hwm1_ok_out);

#ifdef __cplusplus
}
#endif

#endif /* ALG_HYPERBOLIC_PSL2_H */
