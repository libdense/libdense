#ifndef ALG_PGA301_H
#define ALG_PGA301_H

/*
 * alg_pga301.h — Pillar 5: Exact-Integer Projective Geometric Algebra (PGA, R_{3,0,1})
 * 3D Euclidean + One D = -1 Grassmann Null Axis (e_0^2 = 0, e_1^2 = e_2^2 = e_3^2 = +1).
 * 16-component zero-division sandwich product M * x * ~M unifying 3D rotation, translation,
 * reflection, line/plane incidence, and perspective transforms for softshape / denserender.
 */

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 16-blade PGA multivector in Q12 exact integers (64 B = 1 cache line!):
 *   0: 1     | 1: e0   | 2: e1   | 3: e2   | 4: e3
 *   5: e01   | 6: e02  | 7: e03  | 8: e12  | 9: e31  | 10: e23
 *  11: e021  | 12: e013| 13: e032| 14: e123| 15: e0123 */
typedef struct {
    int32_t b[16];
} AlgPga16;

#ifdef __cplusplus
static_assert(sizeof(AlgPga16) == 64, "AlgPga16 must be 64 B");
#else
_Static_assert(sizeof(AlgPga16) == 64, "AlgPga16 must be 64 B");
#endif

AlgPga16 alg_pga_zero(void);
AlgPga16 alg_pga_scalar(int32_t s_q12);
AlgPga16 alg_pga_point(int32_t x_q12, int32_t y_q12, int32_t z_q12); /* e123 + x*e032 + y*e013 + z*e021 */
AlgPga16 alg_pga_translator(int32_t dx_q12, int32_t dy_q12, int32_t dz_q12); /* 1 - 0.5*(dx e01 + dy e02 + dz e03) */
AlgPga16 alg_pga_rotor_z(int32_t c_q12, int32_t s_q12); /* cos(a/2) + sin(a/2)*e12 */

/* Exact zero-division geometric product (scaled by >> 12), reverse ~M, and sandwich M * x * ~M */
AlgPga16 alg_pga_mul(AlgPga16 a, AlgPga16 b);
AlgPga16 alg_pga_rev(AlgPga16 a);
AlgPga16 alg_pga_sandwich(AlgPga16 m, AlgPga16 x);

/* Verify motor non-degeneracy: returns 0 if scalar(M * ~M) == 0 (rejects NC_DegenerateMotor!) */
int32_t  alg_pga_motor_valid(AlgPga16 m);

uint64_t alg_pga301_selfcheck(uint32_t *null_axis_ok_out,
                              uint32_t *sandwich_ok_out,
                              uint32_t *degen_rejected_out);

#ifdef __cplusplus
}
#endif

#endif /* ALG_PGA301_H */
