#!/bin/bash
# The Switch 2 libraries this port links: drako3d and uam2rt (with the patches in switch2/drako) and glslang for the
# console. Run it once; switch2/tools/build.sh finds the result.
#
#   switch2/tools/build-libs.sh [work folder]      default: ~/kaihen-ports
#
# Needs: devkitPro with ounce-devkit in /opt/devkitpro, git, a C/C++ compiler, clang (libclang), cmake, ninja,
# meson >= 1.7, python3 with mako and pyyaml, flex, bison, and rustup (https://rustup.rs) with its cargo on PATH.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
W=${1:-$HOME/kaihen-ports}
JOBS=${JOBS:-$(nproc)}
RUST=1.98.1
export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}
PREFIX=$W/drako-prefix/dk
LIBS=$PREFIX$DEVKITPRO
unset CFLAGS CXXFLAGS LDFLAGS CPPFLAGS
export PATH=$HOME/.cargo/bin:$W/tools-prefix/bin:$DEVKITPRO/tools/bin:$DEVKITPRO/devkitA64/bin:$PATH
for t in git cmake ninja meson python3 flex bison rustup cargo; do
    command -v "$t" >/dev/null || { echo "build-libs: $t not found" >&2; exit 1; }
done
[ -f "$DEVKITPRO/libounce/switch.specs" ] || { echo "build-libs: no libounce in $DEVKITPRO (install ounce-devkit)" >&2; exit 1; }
mkdir -p "$W" "$LIBS/libounce/lib" "$LIBS/libounce/include"

fetch() {  # folder url commit
    [ -d "$W/$1/.git" ] || git clone -q "$2" "$W/$1"
    git -C "$W/$1" checkout -q "$3"
}
patch_once() {  # folder patch
    (cd "$W/$1" && { git apply -R --check "$2" 2>/dev/null || git apply "$2"; })
}

echo "== drakotools"
[ -d "$W/drakotools" ] || git clone -q https://github.com/ouncebrew/drakotools "$W/drakotools"
if [ ! -x "$W/tools-prefix/bin/drakodef" ]; then
    [ -d "$W/drakotools/build" ] || meson setup "$W/drakotools/build" "$W/drakotools" --prefix="$W/tools-prefix"
    ninja -C "$W/drakotools/build" install
fi

echo "== drako3d 0.5.1"
fetch drako3d https://github.com/ouncebrew/drako3d 7ee3311
patch_once drako3d "$ROOT/switch2/drako/drako3d-queue-memory.patch"
make -C "$W/drako3d" -j"$JOBS" lib/libdrako3d.a lib/libdrako3dd.a
cp "$W/drako3d"/lib/libdrako3d.a "$W/drako3d"/lib/libdrako3dd.a "$LIBS/libounce/lib/"
cp "$W/drako3d"/include/* "$LIBS/libounce/include/"

echo "== uam2rt"
fetch uam2 https://github.com/ouncebrew/uam2 5255524
git -C "$W/uam2" submodule update -q --init --recursive
patch_once uam2 "$ROOT/switch2/drako/uam2-raw-handles.patch"
rustup toolchain install "$RUST" --profile minimal --component rust-src
export RUSTUP_TOOLCHAIN=$RUST
command -v bindgen >/dev/null || cargo install bindgen-cli
command -v cbindgen >/dev/null || cargo install cbindgen
(cd "$W/uam2"
 [ -f cross/rust/sysroot/rustc-version ] || ./cross/rust/build-std-sysroot.sh
 [ -d build-switch2 ] || meson setup build-switch2 --cross-file cross/switch2.cross -Druntime=true
 ninja -j"$JOBS" -C build-switch2
 DESTDIR=$PREFIX ninja -C build-switch2 install)

echo "== glslang for the console"
fetch murasama https://github.com/RAM-1EL/murasama 22b6c38
(cd "$W/murasama" && JOBS=$JOBS switch2/shaderkit/build.sh switch2)

for f in "$LIBS/libounce/lib/libdrako3d.a" "$LIBS/portlibs/switch2/lib/libuam2rt.a" \
         "$W/murasama/out/shaderkit-switch2/prefix/lib/libglslang.a"; do
    [ -f "$f" ] || { echo "build-libs: $f was not made" >&2; exit 1; }
done
echo "build-libs: done, in $W"
