# Documentation

[What's new in 0.5.3](RELEASE-NOTES-0.5.3.md) | [GPU integration](modules/libdense_gpu.md) | [Release plates](../densebench/0.5.3/README.md)

## Release guides

- `INSTALLATION.md` - native install, staging, uninstall, and linker setup.
- `BINDINGS.md` - Python, C++, and Rust integration.
- `PLATFORM-COMPATIBILITY.md` - supported target roles, architectures, and ABI details.
- `ABI-COMPATIBILITY.md` - ABI versioning and borrowed-view rules.
- `BINARY-LAYOUT.md` - repository and installed filesystem layout.
- `BENCHMARK-SCOPE.md` - current benchmark workloads and timing scope.
- `BENCHMARKS-0.4.4.md` - current 0.4.2 versus 0.4.4 release-default comparison.
- `BENCHMARKS-0.4.2.md` - 0.3.8 versus 0.4.2 results and comparison plates.
- `RELEASE-CHECKLIST.md` - publisher-side release verification.
- `SECURITY-AND-SUPPLY-CHAIN.md` - checksums and artifact handling.

- `BENCHMARKS-2026-07-28.md` - historical results and charts.

## Library family

- `architecture.md` - module boundaries and the authority pipeline.
- `mmo-integration.md` - assembling the modules into one server loop.
- `module-dependencies.md` - allowed dependency directions and bridges.
- `simulation-authority.md` - single-writer mutation boundaries.
- `determinism.md` - deterministic tick, checksum, and sanitizer policy.
- `replay-and-audit.md` - record/replay logging and audit tooling.
- `performance-policy.md` - prewarm, retained-memory, and allocation rules.
- `PATHFINDING_POLICY.md` - adopted game-side navigation policy.
- `world-sizing.md` - sizing worlds, regions, and capacity planning.
- `LIBDENSE-SIM.md` - spatial kernel behavior and public invariants.
- `DENSEDB.md` - database, WATCH, and durability behavior.
- `modules/` - per-library reference notes for all seven libraries and experimental libdense_gpu.

## v0.4.8 release candidate

- [Release notes](RELEASE-NOTES-0.4.8.md)
- [libdense_gpu (experimental)](modules/libdense_gpu.md)
- [Release-candidate plates](../densebench/0.4.7/README.md)

## v0.4.5

- [Release notes](RELEASE-NOTES-0.4.5.md)
- [Network modes and headless demos](network-modes-0.4.5.md)
- [Compact wire API](compact-wire.md)
