# Release Manifest

Family release `0.5.3`

Component versions:

```text
libdense_sim, libdense_delivery:                   0.4.9
libdense_net:                                      0.3.5
libdense_collision, nav, sched, ai, DenseDB:       0.3.0
libdense_gpu (experimental):                       0.2.3
Python, C++, and Rust wrapper packages:            0.4.9
```

## Native artifacts

The release includes Linux x86-64 native libraries and Python wheels alongside
public headers, documentation, and wrapper source.

Nine libraries, each shipped as a versioned shared object with relative
SONAME links plus a self-contained static archive:

```text
lib/linux-x86_64/libdense_sim.so.0.4.9        libdense_sim.a
lib/linux-x86_64/libdense_net.so.0.3.5        libdense_net.a
lib/linux-x86_64/libdense_sched.so.0.3.0      libdense_sched.a
lib/linux-x86_64/libdense_collision.so.0.3.0  libdense_collision.a
lib/linux-x86_64/libdense_nav.so.0.3.0        libdense_nav.a
lib/linux-x86_64/libdense_ai.so.0.3.0         libdense_ai.a
lib/linux-x86_64/libdensedb.so.0.3.0          libdensedb.a
lib/linux-x86_64/libdense_delivery.so.0.4.9   libdense_delivery.a
lib/linux-x86_64/libdense_gpu.so.0.2.3        libdense_gpu.a      (experimental)
```

Every shared library keeps SONAME major `0`. Unversioned and SONAME links are
relative links to the corresponding component-versioned file.
The private `dense_core` shared-primitive archive is statically merged into
each artifact with hidden visibility and is not shipped separately.
libdense_gpu depends only on libc and links neither OpenGL nor SDL.

Linux ARM64 and experimental Windows x86-64 SDKs require separate builds and
are not included in this Linux x86-64 bundle.

## Public headers

```text
include/dense/dense_delivery.h
include/dense/dense_delivery_sim.h
include/dense/dense_sim.h
include/dense/dense_net.h
include/dense/dense_net_sim_bridge.h
include/dense/dense_net_wire.h
include/dense/dense_net_grouped.h
include/dense/dense_sched.h
include/dense/dense_sched_time.h
include/dense/dense_collision.h
include/dense/dense_nav.h
include/dense/dense_nav_collision_bridge.h
include/dense/dense_ai.h
include/dense/densedb.h
include/dense/dense_gpu.h            (experimental)
```

## Bindings

- CPython source and four CPython 3.11-3.14 wheels for `dense_sim` on Linux x86-64;
- header-only C++20 wrapper source;
- dependency-free Rust wrapper source.

The optional CMake target is `Dense::gpu`. Language bindings cover libdense_sim.

## Release records

```text
release/abi/        exported-symbol lists and Linux ABI layout baselines
release/api/        frozen API snapshots plus the dense_sim 0.3.0 baseline
release/benchmarks/ historical 0.4.2 versus 0.4.4 comparisons and historical results
release/validation/ the checks recorded for each published bundle
densebench/0.4.4/   0.4.2 versus 0.4.4 comparison plates
densebench/0.5.3/   GPU spatial ticks and dense-life plates, PDF and raw timing tables
densebench/0.4.7/   release-candidate plates of the 0.4.7 run (0.4.5 against 0.4.7)
```

`release/abi/libdense_gpu.exports` records this build's exports; the module
is experimental and outside the frozen API baselines.

## Explicit exclusions

The release does not contain core implementation `.c` files, private core
headers, core object files, the private `dense_core` archive, core test or
benchmark source, Lean models, video workflows, internal phase notes,
development reports, game assets, or development Git metadata. Binding
source under `bindings/` is intentionally included.

## Headless demonstrations

`bin/linux-x86_64/` contains Arena and Driving servers and bots. They are
prebuilt single-process applications using the selected SDK. Demo implementation
source, research candidates and game assets are excluded.

Optional worker SDK: libdense_delivery static/shared libraries, two public headers,
pkg-config metadata and installable CMake targets. Relay implementation is excluded.

Time Bending / Time Dilation: dense_sched_time.h, seven public functions in libdense_sched, and the public integration guide.
