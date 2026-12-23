#ifndef HIGHWAYMAN_H
#define HIGHWAYMAN_H

/*
 * highwayman.h — freestanding iso c11 binary transport and tunnel primitive
 *
 * zero-dependency, zero-hot-malloc header implementing:
 *   1. 20 b  hwm_daat20_t         (0xda02, keyed arx mac32, 160/160 bit tamper refusal)
 *   2. 88 b  hwm_sl2_t            ("hwm1", sl(2, z/65521z) det == 1, signed epoch t < 0 rewind)
 *   3. 160 b hwm_oracle160_t      ("hwmo", 16-shard merkle-sha256 + delayed key chain + siphash128)
 *   4. 728 b hwm_ssz2_t           ("ssz2", 16 x 32 b shard roots + embedded 160 b oracle checkpoint)
 *   5. 128 b hwm_fabric_pkt_t     ("hwfb", 16 b prefix + 20 b daat20 + 4 b kind + 88 b hwm_sl2)
 *   6. 16384 b hwm_blackboard256_t (2048 b seqlock/n3a header + 256 x 56 b l1d rcu slots)
 *   7. t-n2 sparse xor delta tunnel, t-n4 coarse-to-fine residual tunnel, roofline bus selector
 *   8. reed-solomon [16,12,5] over gf(256) recovering arbitrary up-to-4 erasures
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#define HWM_STATIC_ASSERT(cond, msg) static_assert((cond), msg)
extern "C" {
#else
#define HWM_STATIC_ASSERT(cond, msg) _Static_assert((cond), msg)
#endif

#ifdef __wasm__
#define HWM_EXPORT __attribute__((visibility("default")))
#else
#define HWM_EXPORT
#endif

/* ============================================================================
 * 1. canonical constants and little-endian frame magics
 * ============================================================================ */

#define HWM_SL2_PRIME            65521u
#define HWM_PASS_H_VACUUM        0x3f800000u

#define HWM_MAGIC_DAAT           0xda02u
#define HWM_MAGIC_HWM1           0x314d5748u /* "HWM1" le */
#define HWM_MAGIC_HWMO           0x4f4d5748u /* "HWMO" le */
#define HWM_MAGIC_SSZ2           0x325a5353u /* "SSZ2" le */
#define HWM_MAGIC_FABRIC         0x42465748u /* "HWFB" le */
#define HWM_MAGIC_BB             0x42425748u /* "HWBB" le */
#define HWM_MAGIC_TN2            0x324e5453u /* "STN2" le */
#define HWM_MAGIC_TN4            0x344e5453u /* "STN4" le */

#define HWM_CAVITIES             16u
#define HWM_SHARDS_PER_CAVITY    16u
#define HWM_BB_SLOTS             256u
#define HWM_RS_DATA_SHARDS       12u
#define HWM_RS_PARITY_SHARDS     4u
#define HWM_RS_TOTAL_SHARDS      16u

#define HWM_N3A_VACUUM           0u
#define HWM_N3A_STEADY           1u
#define HWM_N3A_DELTA            2u
#define HWM_N3A_DIRECT           3u

#define HWM_BODY_RAW             0u
#define HWM_BODY_TN2             1u
#define HWM_BODY_TN4             2u
#define HWM_BODY_RS16            3u

#define HWM_TN4_FLAG_FROZEN      0x0001u
#define HWM_TN4_FLAG_RESIDUAL    0x0002u

/* canonical domain-merkle subtree and exact-byte ack telemetry constants */
#define HWM_MERKLE_MAX_CHILDREN      4096u
#define HWM_MERKLE_MAX_DOMAIN_LEN    128u
#define HWM_MERKLE_MAX_SCOPE_LEN     512u
#define HWM_MERKLE_MAX_NS_LEN        512u

#define HWM_MERKLE_KIND_LEAF         0u
#define HWM_MERKLE_KIND_SUBTREE      1u

#define HWM_MERKLE_OK                0
#define HWM_MERKLE_ERR_ARGS         -1
#define HWM_MERKLE_ERR_DOMAIN       -2
#define HWM_MERKLE_ERR_SCOPE        -3
#define HWM_MERKLE_ERR_CHILDREN     -4
#define HWM_MERKLE_ERR_NS           -5
#define HWM_MERKLE_ERR_KIND         -6
#define HWM_MERKLE_ERR_DUPLICATE_NS -7

#define HWM_ACK_OK                   0
#define HWM_ACK_ERR_ARGS            -1
#define HWM_ACK_ERR_EMPTY_EOF       -2
#define HWM_ACK_ERR_LENGTH_MISMATCH -3
#define HWM_ACK_ERR_BYTE_MISMATCH   -4

/* ============================================================================
 * 2. 16-byte reversible pass-h particle and highwayman quartet
 * ============================================================================ */

typedef struct {
    uint32_t lane[4];
} hwm_particle16_t;
HWM_STATIC_ASSERT(sizeof(hwm_particle16_t) == 16, "hwm_particle16_t must be 16 b");

/* frame 1: 20 b daat20 (2 + 1 + 1 + 4 + 4 + 4 + 4 = 20) */
typedef struct {
    uint16_t magic;
    uint8_t  tag;
    uint8_t  arity;
    uint32_t ref_id;
    uint32_t epoch;
    uint32_t payload32;
    uint32_t mac32;
} hwm_daat20_t;
HWM_STATIC_ASSERT(sizeof(hwm_daat20_t) == 20, "hwm_daat20_t must be 20 b");

/* frame 2: 88 b hwm1_sl2 (4 + 4 + 4 + 4 + 4 + 4 + 8 + 8 + 32 + 16 = 88) */
typedef struct {
    uint32_t magic;
    int32_t  signed_epoch;
    uint16_t q;
    uint16_t p;
    uint16_t a;
    uint16_t b;
    uint16_t c;
    uint16_t d;
    uint32_t mac32;
    uint64_t policy_u64;
    uint64_t wave_id;
    uint8_t  state_root[32];
    uint8_t  siphash128[16];
} hwm_sl2_t;
HWM_STATIC_ASSERT(sizeof(hwm_sl2_t) == 88, "hwm_sl2_t must be 88 b");

/* frame 3: 160 b hwm1_oracle160 (4 + 4 + 8 + 32 + 32 + 32 + 32 + 16 = 160) */
typedef struct {
    uint32_t magic;
    uint32_t flags;
    uint64_t epoch;
    uint8_t  dk_chain[32];
    uint8_t  prev_hash[32];
    uint8_t  world_root[32];
    uint8_t  payload_merkle16[32];
    uint8_t  siphash128[16];
} hwm_oracle160_t;
HWM_STATIC_ASSERT(sizeof(hwm_oracle160_t) == 160, "hwm_oracle160_t must be 160 b");

/* frame 4: 728 b ssz2 (4 + 4 + 8 + 8 + 32 + 16 * 32 + 160 = 728) */
typedef struct {
    uint32_t        magic;
    uint32_t        shard_groups;
    uint64_t        epoch;
    uint64_t        active_mask;
    uint8_t         global_root[32];
    uint8_t         shard_roots[HWM_CAVITIES][32];
    hwm_oracle160_t oracle;
} hwm_ssz2_t;
HWM_STATIC_ASSERT(sizeof(hwm_ssz2_t) == 728, "hwm_ssz2_t must be 728 b");

/* fabric header: 128 b (16 + 20 + 4 + 88 = 128) */
typedef struct {
    uint32_t     magic;
    uint32_t     flags;
    uint32_t     body_len;
    uint32_t     seq_no;
    hwm_daat20_t daat;
    uint32_t     body_kind;
    hwm_sl2_t    sl2;
} hwm_fabric_pkt_t;
HWM_STATIC_ASSERT(sizeof(hwm_fabric_pkt_t) == 128, "hwm_fabric_pkt_t header must be 128 b");

/* ============================================================================
 * 3. 16 kib l1d rcu blackboard (2048 + 256 * 56 = 16384 b)
 * ============================================================================ */

typedef struct {
    uint32_t magic;
    uint32_t slot_count;
    uint64_t commander_epoch;
    uint64_t commander_order;
    uint64_t pcie_inner_transfers;
    uint64_t internal_ipc_bytes;
    uint64_t published_writes;
    uint64_t verified_reads;
    uint8_t  bb_root[32];
    uint8_t  n3a_wake_packed[64];
    uint8_t  reserved[872];
    uint32_t slot_seq[HWM_BB_SLOTS];
} hwm_bb_header_t;
HWM_STATIC_ASSERT(sizeof(hwm_bb_header_t) == 2048, "hwm_bb_header_t must be 2048 b");

typedef struct {
    uint64_t         epoch;
    uint64_t         metric_q16;
    uint64_t         policy_u64;
    uint32_t         cavity_id;
    uint32_t         shard_id;
    uint32_t         n3a_trit;
    uint32_t         flags;
    hwm_particle16_t carrier;
} hwm_bb_slot_t;
HWM_STATIC_ASSERT(sizeof(hwm_bb_slot_t) == 56, "hwm_bb_slot_t must be 56 b");

typedef struct {
    hwm_bb_header_t hdr;
    hwm_bb_slot_t   slots[HWM_BB_SLOTS];
} hwm_blackboard256_t;
HWM_STATIC_ASSERT(sizeof(hwm_blackboard256_t) == 16384, "hwm_blackboard256_t must be 16384 b");

/* ============================================================================
 * 4. t-n2 / t-n4 compressed tunnel framing and roofline bus selector
 * ============================================================================ */

typedef struct {
    uint32_t         idx;
    uint32_t         reserved;
    hwm_particle16_t xor_delta;
} hwm_tn2_entry_t;
HWM_STATIC_ASSERT(sizeof(hwm_tn2_entry_t) == 24, "hwm_tn2_entry_t must be 24 b");

typedef struct {
    uint32_t magic;
    uint32_t flags;
    uint64_t base_epoch;
    uint32_t total_particles;
    uint32_t delta_count;
    uint32_t shard_id;
    uint32_t checksum32;
} hwm_tn2_hdr_t;
HWM_STATIC_ASSERT(sizeof(hwm_tn2_hdr_t) == 32, "hwm_tn2_hdr_t must be 32 b");

typedef struct {
    uint32_t magic;
    uint16_t depth;
    uint16_t flags;
    uint32_t elem_count;
    uint32_t shard_id;
    uint64_t epoch;
    uint32_t coarse_shift;
    uint32_t payload_bytes;
} hwm_tn4_hdr_t;
HWM_STATIC_ASSERT(sizeof(hwm_tn4_hdr_t) == 32, "hwm_tn4_hdr_t must be 32 b");

typedef enum {
    HWM_BUS_STAY_LOCAL = 0,
    HWM_BUS_STAY_LOCAL_CPU = 1,
    HWM_BUS_TUNNEL_TN2 = 2,
    HWM_BUS_TUNNEL_TN4 = 3,
    HWM_BUS_SCALAR_DAAT20 = 4
} hwm_bus_mode_t;

typedef struct {
    uint64_t working_set_bytes;
    uint64_t cpu_l1d_bytes;
    uint64_t cpu_l2_bytes;
    uint64_t gpu_vram_hot_bytes;
    uint32_t batch_size;
    uint64_t cold_weight_bytes;
    double   sparse_dirty_fraction;
    uint32_t is_inner_loop;
    uint32_t scalar_reduction_only;
    uint32_t hierarchical_residual;
} hwm_bus_spec_t;

typedef struct {
    uint32_t mode;
    uint32_t reserved;
    uint64_t pcie_inner_transfers;
    uint64_t pcie_logits_bytes;
    uint64_t intermediate_egress_bytes;
    double   estimated_bus_reduction_x;
} hwm_bus_decision_t;

typedef struct {
    const char *namespace_utf8;
    uint32_t    namespace_len;
    uint32_t    kind;            /* HWM_MERKLE_KIND_LEAF (0) or HWM_MERKLE_KIND_SUBTREE (1) */
    uint8_t     root_sha256[32]; /* raw 32-byte sha-256 digest */
} hwm_merkle_child_t;

typedef struct {
    int32_t  status;                /* HWM_ACK_OK (0) or negative fail-closed error code */
    uint32_t expected_bytes;        /* expected ack byte length */
    uint32_t received_bytes;        /* observed ack byte length */
    uint32_t matched_prefix_bytes;  /* contiguous matching bytes before first divergence */
    uint32_t first_mismatch_offset; /* byte index of first mismatch (or expected_bytes if ok) */
    uint32_t mismatch_byte_count;   /* total differing byte positions + length delta */
    uint8_t  expected_byte;         /* byte at first_mismatch_offset in expected (0 if oob) */
    uint8_t  received_byte;         /* byte at first_mismatch_offset in received (0 if oob) */
    uint8_t  xor_diff_mask;         /* expected_byte ^ received_byte at first_mismatch_offset */
    uint8_t  partial_corrupt;       /* 1 if received_bytes > 0 && status != HWM_ACK_OK */
    uint8_t  expected_sha256[32];   /* sha-256 of expected ack bytes */
    uint8_t  received_sha256[32];   /* sha-256 of received ack bytes */
} hwm_ack_telemetry_t;
HWM_STATIC_ASSERT(sizeof(hwm_ack_telemetry_t) == 92, "hwm_ack_telemetry_t must be 92 b");

typedef struct {
    uint32_t passed;
    uint32_t daat20_tamper_rejected;
    uint32_t daat20_tamper_tested;
    uint32_t sl2_rewind_errors;
    uint32_t oracle160_tamper_rejected;
    uint32_t oracle160_tamper_tested;
    uint32_t ssz2_errors;
    uint32_t bb_errors;
    uint32_t tn2_errors;
    uint32_t tn4_errors;
    uint32_t bus_errors;
    uint32_t rs_errors;
    uint32_t fabric_errors;
    uint32_t resident_arena_bytes;
    uint32_t selftest_hash;
    uint32_t pcie_inner_transfers;
    uint32_t domain_merkle_errors;
    uint32_t ack_verify_errors;
} hwm_selftest_report_t;
HWM_STATIC_ASSERT(sizeof(hwm_selftest_report_t) == 72, "hwm_selftest_report_t must be 72 b");

/* ============================================================================
 * 5. public freestanding api
 * ============================================================================ */

HWM_EXPORT void     hwm_sha256(const uint8_t *data, size_t len, uint8_t out32[32]);
HWM_EXPORT void     hwm_siphash24_128(const uint8_t key[16], const uint8_t *msg, size_t len, uint8_t out16[16]);
HWM_EXPORT uint32_t hwm_arx_mac32(uint64_t k0, uint64_t k1, uint64_t w0, uint64_t w1);
HWM_EXPORT int      hwm_ct_eq(const uint8_t *a, const uint8_t *b, size_t len);
HWM_EXPORT void     hwm_merkle16_sha256(const uint8_t *payload, size_t len, uint8_t out32[32]);
HWM_EXPORT void     hwm_dk_chain_next(const uint8_t prev32[32], uint8_t out32[32]);

/* frame 1: daat20 */
HWM_EXPORT void hwm_daat20_seal(hwm_daat20_t *d, uint64_t k0, uint64_t k1);
HWM_EXPORT bool hwm_daat20_verify(const hwm_daat20_t *d, uint64_t k0, uint64_t k1);

/* frame 2: hwm1_sl2 */
HWM_EXPORT uint32_t hwm_sl2_det(uint16_t a, uint16_t b, uint16_t c, uint16_t d);
HWM_EXPORT bool     hwm_sl2_seal(hwm_sl2_t *env, const uint8_t sip_key[16], uint64_t k0, uint64_t k1);
HWM_EXPORT bool     hwm_sl2_verify(const hwm_sl2_t *env, const uint8_t sip_key[16], uint64_t k0, uint64_t k1);
HWM_EXPORT bool     hwm_sl2_step(hwm_sl2_t *env, uint32_t steps, const uint8_t sip_key[16], uint64_t k0, uint64_t k1);
HWM_EXPORT bool     hwm_sl2_rewind(hwm_sl2_t *env, uint32_t steps, const uint8_t sip_key[16], uint64_t k0, uint64_t k1);

/* frame 3: hwm1_oracle160 */
HWM_EXPORT void hwm_oracle160_seal(hwm_oracle160_t *o, const uint8_t *payload, size_t payload_len, const uint8_t sip_key[16]);
HWM_EXPORT bool hwm_oracle160_verify(const hwm_oracle160_t *o, const uint8_t *payload, size_t payload_len, const uint8_t sip_key[16]);

/* frame 4: ssz2 */
HWM_EXPORT void hwm_ssz2_seal(hwm_ssz2_t *z, const uint8_t sip_key[16]);
HWM_EXPORT bool hwm_ssz2_verify(const hwm_ssz2_t *z, const uint8_t sip_key[16]);

/* 16 kib l1d rcu blackboard */
HWM_EXPORT void hwm_bb_init(hwm_blackboard256_t *bb);
HWM_EXPORT bool hwm_bb_publish(hwm_blackboard256_t *bb, uint32_t slot_idx,
                               uint64_t epoch, uint64_t metric_q16, uint64_t policy_u64,
                               uint32_t n3a_trit, const hwm_particle16_t *carrier,
                               hwm_daat20_t *daat_out, uint64_t k0, uint64_t k1);
HWM_EXPORT bool hwm_bb_read(const hwm_blackboard256_t *bb, uint32_t slot_idx, hwm_bb_slot_t *out);
HWM_EXPORT uint32_t hwm_bb_wake_trit(const hwm_blackboard256_t *bb, uint32_t slot_idx);
HWM_EXPORT void hwm_bb_fold_ssz2(const hwm_blackboard256_t *bb, hwm_ssz2_t *out, const uint8_t sip_key[16]);

/* t-n2 sparse xor delta tunnel */
HWM_EXPORT size_t hwm_tn2_packet_size(uint32_t delta_count);
HWM_EXPORT bool   hwm_tn2_pack(const hwm_particle16_t *base_slab, const hwm_particle16_t *cur_slab,
                               uint32_t total_particles, uint64_t base_epoch, uint32_t shard_id,
                               uint8_t *out_buf, size_t out_cap, size_t *out_len);
HWM_EXPORT bool   hwm_tn2_unpack(const uint8_t *pkt, size_t pkt_len,
                                 hwm_particle16_t *slab_inout, uint32_t total_particles,
                                 hwm_tn2_hdr_t *hdr_out);

/* t-n4 coarse-to-fine residual tunnel */
HWM_EXPORT size_t hwm_tn4_packet_size(uint16_t depth, uint32_t elem_count, uint32_t coarse_shift);
HWM_EXPORT bool   hwm_tn4_pack(const int32_t *master, uint32_t elem_count,
                               uint16_t depth, uint32_t coarse_shift,
                               uint32_t shard_id, uint64_t epoch,
                               uint8_t *out_buf, size_t out_cap, size_t *out_len);
HWM_EXPORT bool   hwm_tn4_unpack(const uint8_t *pkt, size_t pkt_len,
                                 int32_t *state_inout, uint32_t elem_count,
                                 hwm_tn4_hdr_t *hdr_out);

/* roofline bus selector */
HWM_EXPORT hwm_bus_decision_t hwm_decide_bus(const hwm_bus_spec_t *spec);

/* reed-solomon [16,12,5] erasure coding over gf(256) */
HWM_EXPORT bool hwm_rs_encode16(uint8_t *shards[HWM_RS_TOTAL_SHARDS], size_t shard_len);
HWM_EXPORT bool hwm_rs_heal16(uint8_t *shards[HWM_RS_TOTAL_SHARDS], uint16_t present_mask, size_t shard_len);

/* 128 b fabric packet framing (daat20 + hwm1_sl2 + body) */
HWM_EXPORT bool hwm_fabric_encode(const hwm_sl2_t *sl2_template,
                                  uint32_t seq_no, uint32_t flags, uint32_t body_kind,
                                  const uint8_t *body, uint32_t body_len,
                                  const uint8_t sip_key[16], uint64_t k0, uint64_t k1,
                                  uint8_t *out_buf, size_t out_cap, size_t *out_len);
HWM_EXPORT bool hwm_fabric_decode(const uint8_t *pkt, size_t pkt_len,
                                  const uint8_t sip_key[16], uint64_t k0, uint64_t k1,
                                  hwm_fabric_pkt_t *hdr_out,
                                  const uint8_t **body_out, uint32_t *body_len_out);

/* canonical domain-merkle subtree root and exact-byte ack telemetry */
HWM_EXPORT int32_t hwm_domain_merkle_root(const char *domain_utf8, size_t domain_len,
                                          const char *scope_utf8, size_t scope_len,
                                          const hwm_merkle_child_t *children, uint32_t child_count,
                                          uint8_t out_root32[32]);
HWM_EXPORT int32_t hwm_ack_verify_exact(const uint8_t *expected, size_t expected_len,
                                        const uint8_t *received, size_t received_len,
                                        hwm_ack_telemetry_t *telemetry_out);
HWM_EXPORT uint32_t hwm_merkle_child_sizeof(void);
HWM_EXPORT uint8_t *hwm_wasm_scratch_ptr(void);


/* language-free geometric round-point exchange plate (entrance encoder / exit decoder) */
#define HWM_DOT_GRID          48u
#define HWM_DOT_FINDER_ZONE   7u
#define HWM_DOT_FINDER_COUNT  3u
#define HWM_DOT_DATA_SLOTS    2048u
#define HWM_DOT_MAX_POINTS    2051u
#define HWM_DOT_MAX_PAYLOAD   184u
#define HWM_DOT_SHARD_BYTES   16u
#define HWM_DOT_SHARD_BITS    128u

#define HWM_DOT_R_BIT0_Q16    14418u /* 0.22 * 65536 */
#define HWM_DOT_R_BIT1_Q16    26214u /* 0.40 * 65536 */
#define HWM_DOT_R_SW_Q16      47186u /* 0.72 * 65536 */
#define HWM_DOT_R_NE_Q16      62915u /* 0.96 * 65536 */
#define HWM_DOT_R_NW_Q16      81265u /* 1.24 * 65536 */

#define HWM_DOT_OK            0
#define HWM_DOT_ERR_ARGS      (-1)
#define HWM_DOT_ERR_PAYLOAD   (-2)
#define HWM_DOT_ERR_FINDERS   (-3)
#define HWM_DOT_ERR_GEOMETRY  (-4)
#define HWM_DOT_ERR_ERASURE   (-5)
#define HWM_DOT_ERR_INTEGRITY (-6)

typedef struct {
    int32_t  x_q16;
    int32_t  y_q16;
    uint32_t r_q16;
    uint16_t flags;
    uint16_t shard_id;
} hwm_dot_t;
HWM_STATIC_ASSERT(sizeof(hwm_dot_t) == 16u, "hwm_dot_t must be 16 bytes");

typedef struct {
    uint32_t dot_count;
    uint32_t payload_len;
    uint32_t frame_kind;
    uint32_t erased_shards;
    uint32_t healed_ok;
    uint32_t tag32;
} hwm_dotplate_info_t;
HWM_STATIC_ASSERT(sizeof(hwm_dotplate_info_t) == 24u, "hwm_dotplate_info_t must be 24 bytes");

HWM_EXPORT int32_t    hwm_dotplate_encode(uint16_t frame_kind,
                                          const uint8_t *payload, size_t payload_len,
                                          hwm_dot_t *out_dots, uint32_t out_cap,
                                          uint32_t *out_count);
HWM_EXPORT int32_t    hwm_dotplate_decode(const hwm_dot_t *dots, uint32_t dot_count,
                                          uint8_t *out_payload, size_t out_cap,
                                          hwm_dotplate_info_t *info_out);
HWM_EXPORT hwm_dot_t *hwm_wasm_dot_buf_ptr(void);
HWM_EXPORT uint32_t   hwm_dotplate_selftest(hwm_dotplate_info_t *info_out);

/* resident arena, selftest, and benchmark entrypoints (native + wasm) */
HWM_EXPORT uint32_t               hwm_resident_arena_bytes(void);
HWM_EXPORT hwm_selftest_report_t *hwm_selftest(uint32_t scale_iters);
HWM_EXPORT uint64_t               hwm_bench_frames(uint32_t n_iters);
HWM_EXPORT uint64_t               hwm_slope_window(uint64_t logical_scale, uint32_t window_ops);


/* ============================================================================
 * 10. Form-Locked Geometric Round-Point Exchange ("GRP1")
 *     language enters only at entrance encoder, exits only at document/tool
 *     decoder; transport interface stays locked to concentric round points.
 * ============================================================================ */

#define HWM_MAGIC_FORM_PLATE    0x31505247u /* "GRP1" LE */
#define HWM_FORM_FINDERS        3u
#define HWM_FORM_SECTORS        64u
#define HWM_FORM_RS_DATA        12u
#define HWM_FORM_RS_TOTAL       16u
#define HWM_FORM_MAX_POINTS     192u
#define HWM_FORM_MAX_PAYLOAD    1440u

typedef struct {
    uint16_t ring;       /* [0..1]   concentric ring (0 = canonical finder circles, 1.. = field points) */
    uint16_t sector;     /* [2..3]   angular sector 0..63 on the ring */
    uint16_t radius_q;   /* [4..5]   discrete fibonacci radius (3, 5, 8, 13, 21) */
    uint16_t phase_q;    /* [6..7]   quantized phase coordinate in z / 65521 z */
    uint32_t field_w0;   /* [8..11]  folded cavity field word 0 (zero plaintext on wire) */
    uint32_t field_w1;   /* [12..15] folded cavity field word 1 (zero plaintext on wire) */
} hwm_round_point_t;
HWM_STATIC_ASSERT(sizeof(hwm_round_point_t) == 16, "hwm_round_point_t must be 16 B");

typedef struct {
    uint32_t     magic;         /* [0..3]    "GRP1" */
    uint16_t     point_count;   /* [4..5]    total geometric round points (finders + data + rs parity) */
    uint16_t     ring_count;    /* [6..7]    concentric rings occupied */
    uint32_t     payload_bytes; /* [8..11]   exact original boundary byte count */
    uint32_t     form_flags;    /* [12..15]  bit0 = rs_16_12_5_protected, bit1 = n2_field_masked */
    hwm_daat20_t daat;          /* [16..35]  20 B fast wire seal over geometric point series */
    uint32_t     pad_align;     /* [36..39]  explicit 8-byte alignment for hwm_sl2_t */
    hwm_sl2_t    sl2;           /* [40..127] 88 B reversible sl(2, z/65521z) lattice header */
} hwm_form_plate_hdr_t;
HWM_STATIC_ASSERT(sizeof(hwm_form_plate_hdr_t) == 128, "hwm_form_plate_hdr_t must be 128 B");

typedef struct {
    uint32_t valid;             /* 1 = valid geometric form unfolded cleanly; 0 = refused fail-closed */
    uint32_t point_count;       /* verified round points processed */
    uint32_t ring_count;        /* concentric rings verified */
    uint32_t payload_bytes;     /* sealed boundary payload byte count */
    uint32_t finders_verified;  /* 3 = all three concentric finder circles matched */
    uint32_t rs_healed_shards;  /* erased geometric shards healed via rs [16,12,5] */
    uint64_t field_digest;      /* 64-bit unfolded cavity field digest */
    uint64_t cavity_rewind_ok;  /* 1 = exact reversible cavity unwind verified */
    uint64_t raw_lang_refused;  /* 1 = non-form raw language rejected fail-closed */
} hwm_form_unfold_report_t;
HWM_STATIC_ASSERT(sizeof(hwm_form_unfold_report_t) == 48, "hwm_form_unfold_report_t must be 48 B");

/* entrance boundary encoder (language -> geometric round points, zero plaintext on wire) */
HWM_EXPORT bool hwm_form_encode_entrance(const uint8_t *lang_in, size_t lang_len,
                                         const hwm_sl2_t *sl2_seed,
                                         const uint8_t sip_key[16], uint64_t k0, uint64_t k1,
                                         uint8_t *out_plate, size_t out_cap, size_t *out_len);

/* form-locked interface (rejects raw language; verifies round points & unfolds reversible cavity field) */
HWM_EXPORT bool hwm_form_verify_unfold(const uint8_t *plate, size_t plate_len,
                                       const uint8_t sip_key[16], uint64_t k0, uint64_t k1,
                                       hwm_particle16_t *cavity_state_inout,
                                       hwm_form_unfold_report_t *report_out);

/* exit boundary decoder at document or tool (heals up to 4 erased rs blocks & recovers exact language) */
HWM_EXPORT bool hwm_form_decode_exit(const uint8_t *plate, size_t plate_len,
                                     uint16_t present_rs_mask,
                                     const uint8_t sip_key[16], uint64_t k0, uint64_t k1,
                                     uint8_t *lang_out, size_t lang_cap, size_t *lang_len_out,
                                     hwm_form_unfold_report_t *report_out);

/* deterministic bit-exact form-locked exchange selftest (-O0 == -O3 == 0-import wasm) */
HWM_EXPORT uint64_t hwm_form_selftest(hwm_form_unfold_report_t *report_out);

#ifdef __cplusplus
}
#endif

#endif /* HIGHWAYMAN_H */
