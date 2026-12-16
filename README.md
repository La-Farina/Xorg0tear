# Xorg0tear

Lightweight native X11 tear-free presentation without
an external compositor or additional daemon.

**Version: 0.1.0**

## Overview

Xorg0tear is an experimental integration and optimization
project for native Xorg tear-free presentation.

It uses the upstream Xorg modesetting driver's TearFree
implementation, Glamor and standard DRM/KMS interfaces.

## Features

- Native X11 TearFree integration.
- No external compositor required.
- No additional background daemon.
- Hardware-accelerated rendering.
- Window-manager-independent architecture.
- Standard DRM/KMS interfaces.
- Capability-based diagnostic utilities.
- Optional graphics runtime optimization.

## Benchmarks

Tested on Gentoo Linux with an Apple M2 and AnythingWM.

| Metric | Result |
|---|---:|
| RSS | 43.20 MiB |
| PSS | 36.45 MiB |
| Sampled idle CPU | 0.0% |
| Swap | 0 MiB |
| RSS reduction | 32.33% |

These are measurements of the complete optimized Xorg
process, not a standalone presentation engine.

See [detailed benchmarks](benchmarks/apple-m2.md).

## Build

Requirements include a C compiler, Git, Meson, Ninja,
Xorg development dependencies, Mesa, libdrm and libepoxy.

    git clone https://github.com/La-Farina/Xorg0tear.git
    cd Xorg0tear
    bash scripts/build.sh

The build installs Xorg into an isolated user directory.

## X11 integration

On an Xorg server whose modesetting driver supports
TearFree, use the configuration in config/xorg.conf.

For system-wide integration, an administrator can install
the configuration into /etc/X11/xorg.conf.d/ after
checking compatibility with the existing configuration.

Do not mix Xorg modules with incompatible server ABIs.

The isolated experimental server requires a matching
input driver before it can be used as a desktop session.

## Commands

| Command | Description |
|---|---|
| make | Build available diagnostic utilities |
| bash scripts/build.sh | Build isolated upstream Xorg |
| bash scripts/benchmark.sh | Measure running Xorg |
| bash scripts/benchmark.sh PID | Measure a specific process |

## Compatibility

Currently tested on Apple M2 with Gentoo Linux AArch64.

The architecture uses generic graphics interfaces,
but compatibility with every GPU and driver has not
yet been established.

LLVM-free Mesa is an optional hardware-dependent
optimization, not a universal requirement.

## Roadmap

- Reduce total Xorg memory consumption below 20 MiB.
- Expand hardware compatibility testing.
- Improve allocation profiling.
- Provide distribution-specific integration packages.
- Measure GPU memory and presentation timing.

## License

Xorg0tear's original project code is licensed under
GPL-3.0-only.

Upstream Xorg and Mesa retain their original licenses
and copyright notices.

See docs/UPSTREAM.md.

## Author

La-Farina
