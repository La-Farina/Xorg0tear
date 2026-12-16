#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PREFIX="${PREFIX:-$HOME/.local/opt/xorg0tear}"
WORK="${WORK:-$HOME/.cache/xorg0tear}"
JOBS="${JOBS:-2}"

mkdir -p "$WORK"

REVISION="$(sed -n \
    's/^- Tested Xorg revision: //p' \
    "$ROOT/docs/UPSTREAM.md")"

if [[ ! -d "$WORK/xserver/.git" ]]; then
    git clone \
        https://gitlab.freedesktop.org/xorg/xserver.git \
        "$WORK/xserver"
fi

git -C "$WORK/xserver" checkout --detach "$REVISION"

export CFLAGS="-Os -g0 -ffunction-sections -fdata-sections"
export CXXFLAGS="$CFLAGS"
export LDFLAGS="-Wl,--gc-sections"

if [[ ! -f "$WORK/build/build.ninja" ]]; then
    meson setup "$WORK/build" "$WORK/xserver" \
        --prefix="$PREFIX" \
        --libdir=lib64 \
        --buildtype=minsize \
        -Dstrip=true \
        -Db_lto=true \
        -Db_ndebug=true \
        -Dxorg=true \
        -Dxwayland=false \
        -Dxvfb=false \
        -Dxnest=false \
        -Dglamor=true
fi

ninja -C "$WORK/build" -j"$JOBS"
meson install -C "$WORK/build"

echo "Installed isolated Xorg into $PREFIX"
echo "An ABI-compatible input driver is required."
echo "Do not replace your system Xorg blindly."
