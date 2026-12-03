# Release validation for 0.5.3

The Linux x86-64 bundle contains nine native libraries, fifteen public C headers, four headless demos and four CPython wheels. The GPU guide, release plates and raw timing tables are included in the documentation.

Run `./verify-release.sh` from an extracted archive to check ELF identities, SONAME links, exports, wheel contents, public API snapshots, the payload inventory and SHA-256 checksums. Extract on Linux with a tool that preserves symlinks, such as `unzip`.

The release validation record is under `release/validation/0.5.3.md`. The current GPU measurements use software rendering. A physical-GPU benchmark and publication are separate steps.
