# Changelog

## 0.5.3 - 2026-12-02

- Keep points, counts and query results on the GPU. Spatial queries support periodic axes, stable keyed ordering and context growth.
- Speed up dense planar aggregates by reusing exact cell sums. Packed four-channel values go directly into scatter.
- Reject overflowing host streams, report cell-order read failures, and expose the installed GPU library as `Dense::gpu` in CMake.
- Fix delivery ordering, session flush budgets and collision queries for long moves. Update the simulation and delivery SDKs to 0.4.9.

[Release benchmarks](densebench/0.5.3/README.md).

## 0.4.8 - release candidate - 2026-11-18

- Shared replication batches queue in one session lane and flush in bulk copies
  (2,000 clients over a 64x64 world: 298.4 ms to 6.7 ms per tick on my Ryzen 5 5600X).
- Simulation is faster: the M6 benchmarks are 26.8% faster than 0.4.5!
  (Thanks to the Dense-Superoptimizer)
- Collision: out-of-range candidates are rejected before commit and a move that would end inside an obstacle is cancelled.
- Fixes: token-bucket refill and deadlines, the 32-bit legacy frame-size
  check, compact loopback receive and bootstrap replies, the grouped
  predictor's stale-baseline budget, and loopback capacity overflow.
- [WIP] Formal lean verification
- [Experimental] Add opt-in `libdense_gpu` 0.1.7

### `libdense_gpu` 0.1.7
- Only useful for non-networked simulations.
- The OpenGL 4.3 compute backend runs on a GL context your game provides; libdense_gpu never creates one.
- Experimental so the API/ABI may still change.
- NVIDIA 3070 p50:
  (GPU vs 12 CPU threads vs 1 CPU thread)
  1-mllion: 27.9 ms vs 227.1 ms vs 1,029 ms
  10-million: 583.9 ms vs 3,357 ms vs 14,655 ms

## 0.4.5 - 2026-11-02

- Add opt-in compact framing with 6-byte headers for fixed-size messages and
  8-byte headers for variable-size messages.
- Add opt-in grouped state to send one group ID for multiple entity updates.
- Add opt-in two-byte Mithsteel wire profile.
- Add opt-in workers for replication updates across multiple cores. Linux only support currently. (`libdense_delivery`)
- Add opt-in Time Bending / Time Dilation to slow simulation ticks. Think of `Eve Online`.

## 0.4.4 - 2026-10-16

- Prepare eligible homogeneous replication groups once.
- Merge workset lifecycle edits once per recipient.
- Reuse source positions during workset enqueue.
- Share immutable recipient-span backing.
- Lazily index longer current/previous type-mask span lists.
- [WIP] Unreleased: compact audiences, queue/storage variants, block replacements.

## 0.4.2 - 2026-10-13

- Copy whole recipient spans and reuse cached hashes for entity removal and
  recreation, preserving separate LEAVE/ENTER lifetimes.
- Recycle cached difference buffers with bounded second-chance eviction.
- Share identities across exactly equal recipient sets.
- Cache recurring cross-chunk recipient differences and reuse forward/reverse
  transitions after a second observation.
- Apply sparse recipient edits with binary searches and bulk copies.

## 0.4.0 - 2026-10-07

- [Experimental] Add Windows x86-64 compatibility-server support and a
  DenseDB Win32 file backend.
- Reuse UPDATE recipient spans across chunk crossings when no recipients leave.
- Reuse resolved fanout groups for non-consecutive UPDATE bundles and coalesce
  consecutive entries sharing the same recipient run.
- Borrow previous recipient spans when observers arrive without departures;
  skip UPDATE exclusion scans when all current recipients receive ENTER.
- Derive same-chunk ENTER/LEAVE recipients from journaled changes and reuse
  cached spans when the event journal has no net change.

## 0.3.8 - 2026-09-11

- Persist sorted simulation recipient spans across ticks with per-chunk
  invalidation and event-based updates.
- Store observer coverage nodes in a torus-indexed array and order lifecycle
  and dirty-update records by shared transition classes.
- Borrow subscriber runs in finalized fanout views.
- Preserve tick-start snapshots when allocation fails so finalization can be
  retried.
- Reject anchored coverage outside signed chunk-coordinate bounds before
  committing a move.
- Check event/index capacity limits and empty-buffer handling.
- Include begin-tick work in full-tick benchmark timings and account for the
  event journal and update-sorting buffers in memory totals.
- Update public headers, API snapshots, wrapper versions, and benchmark
  results.

### Current benchmarks

| Workload | 0.2.0 | 0.3.8 | Time reduction |
|---|---:|---:|---:|
| Spawn 1 million entities | 211.787 ms | 173.823 ms | 17.9% |
| Lookup 1 million entities | 20.637 ms | 16.692 ms | 19.1% |
| Move 100,000 entities within cells | 2.536 ms | 2.001 ms | 21.1% |
| Move 100,000 entities across boundaries | 8.461 ms | 6.381 ms | 24.6% |
| First dirty mark, 1 million entities | 33.452 ms | 24.184 ms | 27.7% |
| Shift 10,000 observers across boundaries | 5.140 ms | 2.932 ms | 43.0% |
| Shared fanout plan | 0.055 ms | 0.027 ms | 50.9% |
| 8-way fragmented fanout plan | 0.094 ms | 0.027 ms | 71.3% |
| Network publish + flush | 0.768 ms | 0.709 ms | 7.7% |
| Session flush, 5,000 sessions | 118.68 ns/session | 56.11 ns/session | 52.7% |
| Crowd collision movement | 241 ns/move | 198 ns/move | 17.8% |
| Collision sweep | 772 ns/sweep | 671 ns/sweep | 13.1% |
| Cached navigation | 53.7 us/path | 44.1 us/path | 17.9% |
| AI, 10,000 agents | 0.83 ms | 0.67 ms | 19.3% |

## 0.3.7 - 2026-09-11

- Replace per-observer/entity membership storage with exact chunk/type
  factors and shared transition differences.
- Share ENTER/LEAVE recipient spans and UPDATE exclusions through fanout
  planning. Recipient worksets retain their explicit per-recipient state.

## 0.3.0 - 2026-08-08

- Added supported portable static SDK builds for Linux x86-64, Linux ARM64,
  and Windows x86-64.
- Added Winsock backend and Windows-safe public export.
- Added CI-built CPython 3.11-3.14 wheels for Linux x86-64, Linux ARM64, and
  Windows x86-64.

## 0.2.0 - 2026-07-29

Dense 0.2.0 completes the MMO stack: `libdense_net`, `libdense_sched`,
`libdense_collision`, `libdense_nav`, and `libdense_ai` join `libdense_sim`
and DenseDB as prebuilt libraries, with the private `dense_core` primitives
statically merged into each shipped artifact. The development record for the
release follows.

### libdense_sim

- Dense entity slots with arbitrary 64-bit IDs.
- Sparse cell/chunk spatial membership and centralized crossings.
- Channel-aware dirty tracking.
- Moving observers and persistent spatial subscriptions.
- Exact grouped fanout plans with borrowed views.
- Selective sampled and kinetic motion backends.
- C ABI plus Python, C++, and Rust wrapper sources.

### DenseDB

- Immutable table schemas and structure-of-arrays channel storage.
- Fixed and entity-following WATCH subscriptions.
- Borrowed SNAPSHOT/ENTER/UPDATE/LEAVE streams.
- Tick-commit WAL, atomic snapshots, and recovery.

### Release-candidate hardening

- Frozen public C header baselines and Linux x86-64 ABI layout baseline.
- Stable shared-library SONAMEs.
- Staged install and pkg-config integration tests.
- Deterministic durability parser mutation fuzzing.
- Filesystem failure injection for WAL and checkpoint paths.
- Durable restart/checkpoint soak testing.
- Architecture benchmark regression gates.
