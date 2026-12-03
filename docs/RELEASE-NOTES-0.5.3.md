# libdense 0.5.3

The Linux x86-64 SDK ships the experimental GPU module 0.2.3. Applications can bin OpenGL point streams, submit aggregate or nearest-neighbor queries, and consume the results in their own shaders. GPU-produced population counts, periodic boundaries and keyed tie-breaking are supported. The default CPU backend uses the same integer query rules.

Dense planar aggregates reuse per-cell bounds and exact sums. Points in boundary cells still receive individual distance tests. Interleaved four-channel values can feed scatter directly. The release plates show completed spatial ticks and whole dense-life ticks on Mesa llvmpipe.

## Upgrading

Use the 0.2.3 GPU header and library together. Applications using the 0.5.0 resident API automatically select the eligible paths. Impossible host-stream byte spans return `DG_ERR_INVALID_ARGUMENT`. A failed cell-order read returns `DG_ERR_BACKEND_FAILURE`. The installed CMake package exposes `Dense::gpu`.

The simulation library, delivery library and language wrappers are version 0.4.9. All nine shared libraries retain SONAME major 0. The source integration harness now records the 0.5.3 family fingerprint in replay headers.

[GPU guide](modules/libdense_gpu.md) | [Measurements and dense plates](../densebench/0.5.3/README.md) | [Installation](INSTALLATION.md)
