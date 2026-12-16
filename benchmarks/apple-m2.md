# Apple M2 benchmark

Tested on Gentoo Linux AArch64, Apple M2,
AnythingWM, Xorg and Mesa 26.2.7.

| Metric | Original | Optimized |
|---|---:|---:|
| RSS | 63.84 MiB | 43.20 MiB |
| PSS | 36.70 MiB | 36.45 MiB |
| Swap | 0 MiB | 0 MiB |
| Sampled idle CPU | — | 0.0% |

RSS reduction: 32.33%.

## TearFree comparison

| Metric | Enabled | Disabled |
|---|---:|---:|
| RSS | 43.14 MiB | 43.14 MiB |
| PSS | 36.39 MiB | 36.40 MiB |

No measurable increase in process RSS or PSS
was observed in this comparison.

These measurements describe the entire Xorg process.
GPU buffer allocations are not fully represented.

The optimized session used an isolated LLVM-free Mesa
build and experimental allocator settings.

The 20 MiB RSS target has not been achieved.
