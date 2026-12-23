#ifndef ALG_PADIC3_N3A_H
#define ALG_PADIC3_N3A_H

/*
 * alg_padic3_n3a.h — Pillar 2: Exact 3-Adic Ultrametric Geometry (Z_3 / N3a Balanced Ternary)
 * Provably disjoint-or-nested cavity hierarchy (d(x,z) <= max(d(x,y), d(y,z))) with O(1)
 * prefix-ball clustering, true N3a 0-FLOP vacuum skip, and pulsar 237,600 B pbit L2 slab wiring.
 */

#include <stdint.h>
#include "pbit_core.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ALG_PADIC3_TRITS 20u

/* 20-trit balanced ternary number {-1, 0, +1}^20 packed in 8 B (pos & neg == 0 invariant) */
typedef struct {
    uint32_t pos_mask; /* bit i = 1 iff trit i == +1 */
    uint32_t neg_mask; /* bit i = 1 iff trit i == -1 */
} AlgPadic3Word;

/* Ultrametric cavity ball B(center, level): all words sharing the lowest `level` trits */
typedef struct {
    AlgPadic3Word center;
    uint32_t      level;   /* 0..20: higher level = smaller ball radius 3^(-level) */
    uint32_t      bank_id; /* 0..7 pulsar pbit disjoint bank */
} AlgPadic3Ball;

#ifdef __cplusplus
static_assert(sizeof(AlgPadic3Word) == 8, "AlgPadic3Word must be 8 B");
static_assert(sizeof(AlgPadic3Ball) == 16, "AlgPadic3Ball must be 16 B");
#else
_Static_assert(sizeof(AlgPadic3Word) == 8, "AlgPadic3Word must be 8 B");
_Static_assert(sizeof(AlgPadic3Ball) == 16, "AlgPadic3Ball must be 16 B");
#endif

AlgPadic3Word alg_padic3_from_int64(int64_t v);
int64_t       alg_padic3_to_int64(AlgPadic3Word w);
AlgPadic3Word alg_padic3_add(AlgPadic3Word a, AlgPadic3Word b);
AlgPadic3Word alg_padic3_neg(AlgPadic3Word a);
AlgPadic3Word alg_padic3_sub(AlgPadic3Word a, AlgPadic3Word b);

/* Exact 3-adic valuation v_3(a - b) in 0..20 (20 iff a == b) via O(1) ctz */
uint32_t      alg_padic3_val(AlgPadic3Word a, AlgPadic3Word b);

/* Exact integer ultrametric distance: 0 if equal, else 2^(20 - v_3) (strictly monotone to 3^(-v_3)) */
uint32_t      alg_padic3_dist(AlgPadic3Word a, AlgPadic3Word b);

/* True N3a vacuum predicate: 1 iff pos_mask == 0 && neg_mask == 0 (0-FLOP skip) */
int32_t       alg_padic3_is_vacuum(AlgPadic3Word w);

/* Ultrametric ball relation:
 *   0 = strictly disjoint
 *   1 = A strictly/equally nested inside B (A <= B)
 *   2 = B strictly nested inside A (B < A)
 *  -1 = IMPOSSIBLE partial overlap (proved unreachable!) */
int32_t       alg_padic3_ball_relation(AlgPadic3Ball a, AlgPadic3Ball b);

/* Write/probe a 3-adic cavity directly into pulsar's 237,600 B 8-bank pbit slab */
int32_t       alg_padic3_pbit_store(AlgPadic3Ball ball, uint64_t payload64);
uint64_t      alg_padic3_pbit_load(AlgPadic3Ball ball, uint32_t *n3a_trit_out);

uint64_t      alg_padic3_selfcheck(uint32_t *ultrametric_ok_out,
                                   uint32_t *partial_overlaps_out,
                                   uint32_t *vacuum_skips_out,
                                   uint32_t *pbit_slab_bytes_out);

#ifdef __cplusplus
}
#endif

#endif /* ALG_PADIC3_N3A_H */
