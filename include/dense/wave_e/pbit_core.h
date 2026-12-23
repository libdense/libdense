#ifndef PBIT_CORE_H
#define PBIT_CORE_H

/*
 * pbit_core.h — public freestanding iso c11 declarations for vendored src/pbit_core.c
 * (synced with colonytech/pbit@1a8b045: 4d skilling-hilbert, sss-500 etf/feistel,
 *  26-bit standalone pass h integrity, undo-overflow guard, and 237,600 b l2 slab)
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t lane[4];
} PbitParticle16;

typedef struct {
    uint64_t bank_id;
    uint64_t coord;
    uint64_t hilbert48;
    uint64_t zeckendorf_lo;
    uint64_t zeckendorf_hi;
    uint64_t payload64;
    uint32_t qx, qy, qz;
    uint32_t n3a_trit;
    uint32_t parity_ok;
    uint32_t vacuum_inv_ok;
    double   trig_cos;
    double   trig_sin;
    PbitParticle16 carrier;
} PbitProbeResult;

typedef struct {
    uint32_t passed;
    uint32_t hilbert_errors;
    uint32_t zeckendorf_errors;
    uint32_t parity_errors;
    uint32_t vacuum_inv_errors;
    uint32_t rewind_errors;
    uint32_t tamper_detected;
    uint32_t tamper_tested;
    uint32_t selftest_hash;
    uint32_t resident_slab_bytes;
    uint64_t logical_pbits;
} PbitSelftestReport;

typedef struct {
    uint32_t magic;
    uint32_t flags;
    uint64_t bank_id;
    uint64_t start_coord;
    uint64_t count;
    uint64_t daat_seal[4];
} PbitHwm1Frame64;

uint64_t            pbit_hilbert48_encode(uint32_t qx, uint32_t qy, uint32_t qz);
void                pbit_hilbert48_decode(uint64_t key48, uint32_t *qx, uint32_t *qy, uint32_t *qz);
void                pbit_init(uint64_t num_pbits, uint64_t seed_key);
uint32_t            pbit_resident_slab_bytes(void);
uint32_t            pbit_vault_count(void);
uint32_t            pbit_undo_depth(void);
uint32_t            pbit_undo_overflow_count(void);
uint64_t            pbit_seal_word(uint32_t idx);
int32_t             pbit_verify_vault(void);
int32_t             pbit_write(uint64_t bank_id, uint64_t coord, uint64_t payload64, uint32_t n3a_trit);
int32_t             pbit_rewind(uint32_t steps);
PbitProbeResult    *pbit_probe(uint64_t bank_id, uint64_t coord);
uint64_t            pbit_probe_fast(uint64_t bank_id, uint64_t coord, uint32_t *n3a_out);
uint64_t            pbit_probe_batch(uint64_t bank_id, uint64_t start_coord, uint32_t count, uint64_t *payloads_out, uint32_t *n3a_out);
void                pbit_hwm1_seal_frame(uint64_t bank_id, uint64_t start_coord, uint64_t count, uint64_t acc_hash, PbitHwm1Frame64 *out);
uint64_t            pbit_bench_probes(uint64_t num_pbits, uint32_t n_ops);
uint64_t            pbit_bench_fast_probes(uint64_t num_pbits, uint32_t n_ops);
PbitSelftestReport *pbit_selftest(uint64_t num_pbits);

#ifdef __cplusplus
}
#endif

#endif /* PBIT_CORE_H */
