# libdense_gpu release plates

[Transfer cost](01-transfer-cost.png) | [Tick time](02-tick-time.png) | [Cell reuse](03-cell-reuse.png) | [Per-tick measurements](gpu-ticks.csv)

## What the versions represent

The original 0.4.7 release cut preceded the experimental GPU module. The baseline is the final GPU build with family VERSION 0.4.7 and ITERATION 0.4.7.11 (module 0.1.6). The release arm uses family 0.5.3 (module 0.2.3). Each executable links its own version's static library and public header.

## What one tick does

A shader writes moving x/y positions. Both arms know the population and start after position generation finishes. Four signed value channels per point have the same fixed values in each arm. All points participate in an aggregate at radius 3,072 and a 12-nearest query at radius 1,536. Both arms pass result buffers to the same GPU consumer and wait for completion.

The 0.4.7 GPU module accepts host point streams. The application reads back packed positions (8 bytes per point). Binning uploads a 16-byte point record, a 4-byte seek mask and 16 bytes of values (36 bytes per point). Values already have a host copy. Both versions consume query results directly on the GPU. In 0.5.3 the resident bin accepts the application's existing buffers. Measured API traffic for the timed work falls from 44 bytes per point to zero. Driver-internal traffic, physical bus traffic, setup and verification are outside these counts.

## Timing and verification

Linux x86-64, GCC 14.2, optimized C11 builds, headless EGL, Mesa 25.0.7 llvmpipe (LLVM 19.1.7). llvmpipe executes these shaders on the CPU. A hardware OpenGL driver can produce different timings.

Each workload has three independent pairs. Pair order is old/new, new/old, old/new. One warmup tick per process is discarded. Moving crowds start in an 8 by 8 grid and cross cell boundaries. The large crowd has 16 timed ticks per run, the million-point lattice has 12, and the other workloads have 24. Sparse and dense lattices use 0.24 and 1.0 points per square diameter respectively.

Each p50 is the median of the three run medians. For p95 each run uses the nearest-rank percentile, followed by the median across runs. After timing, the harness reads a digest for each point. These digests fold every aggregate word, neighbor count and neighbor index into a rolling tick checksum. Both releases matched at every recorded tick and in every pair. All 600 timed ticks appear in the CSV.

The completed-tick comparison includes both the input-path and kernel changes. It measures their combined effect. Per-kernel savings are not isolated here.
