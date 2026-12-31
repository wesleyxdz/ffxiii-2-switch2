#!/bin/bash
# FINAL FANTASY XIII-2 for the Switch 2, from your own game files to the folder for the SD card.
#
#   switch2/tools/build.sh <game folder> [libraries' work folder]
#
# <game folder>: the disc's contents with the title update's files in it (default.xex, default.xexp, z0070.xex ...).
# The second argument is build-libs.sh's work folder (default: ~/kaihen-ports). JOBS=n sets the compile jobs: allow
# about 1 GB of memory for each. Run it again after a failure: finished steps are skipped.
# The result is out/sd/switch/fnxf_xiii-2, without the game's own files.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
GAME=$(cd "${1:?usage: $0 <game folder> [libraries work folder]}" && pwd)
W=${2:-$HOME/kaihen-ports}
JOBS=${JOBS:-6}
export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}
LIBS=$W/drako-prefix/dk$DEVKITPRO
GLSLANG=$W/murasama/out/shaderkit-switch2/prefix
CC_HOST=${CC_HOST:-clang-20}
CXX_HOST=${CXX_HOST:-clang++-20}
unset CFLAGS CXXFLAGS LDFLAGS CPPFLAGS
for t in "$CC_HOST" "$CXX_HOST" cmake ninja python3; do
    command -v "$t" >/dev/null || { echo "build: $t not found" >&2; exit 1; }
done
for f in "$DEVKITPRO/libounce/switch.specs" "$DEVKITPRO/tools/bin/elf2nro" "$DEVKITPRO/portlibs/switch/lib/libz.a"; do
    [ -f "$f" ] || { echo "build: no $f: install devkitPro with ounce-devkit first" >&2; exit 1; }
done
for f in "$LIBS/libounce/lib/libdrako3d.a" "$LIBS/portlibs/switch2/lib/libuam2rt.a" "$GLSLANG/lib/libglslang.a"; do
    [ -f "$f" ] || { echo "build: no $f: run switch2/tools/build-libs.sh first" >&2; exit 1; }
done

python3 "$ROOT/tools/kit_check.py"
. "$ROOT/kit.txt"

echo "== game files"
for m in default z0070 z0130 z0160 z0161; do
    for e in xex xexp; do
        [ -f "$GAME/$m.$e" ] || { echo "build: no $m.$e in $GAME" >&2; exit 1; }
        want=$(awk -v f="$m.$e" '$2 == f {print $1}' "$ROOT/assets/fnxf_xiii_2_hashes.txt")
        have=$(md5sum "$GAME/$m.$e" | cut -d' ' -f1)
        [ "$want" = "$have" ] || { echo "build: $m.$e is not the expected version (MD5 $have, expected $want)" >&2; exit 1; }
        cp -p "$GAME/$m.$e" "$ROOT/app/assets/"
    done
done

ln -sfn "$LIBS/libounce/include/drako3d.h" "$ROOT/switch2/drako/drako3d.h"
ln -sfn "$LIBS/libounce/include/drako3d.hpp" "$ROOT/switch2/drako/drako3d.hpp"
ln -sfn "$LIBS/portlibs/switch2/include/uam2rt.h" "$ROOT/switch2/drako/uam2rt.h"

cd "$ROOT"
echo "== code generation"
env CC="$CC_HOST" CXX="$CXX_HOST" python3 build_switch.py --codegen-only --batched -j "$JOBS"
if ! python3 tools/kit_check.py --code app/generated; then
    echo "== code generation again, from nothing (an earlier or a stopped build left other code)"
    env CC="$CC_HOST" CXX="$CXX_HOST" python3 build_switch.py --codegen-only --batched --regen -j "$JOBS"
    python3 tools/kit_check.py --code app/generated
fi
echo "== the recorded profile (pgo/): what the compiler makes fast"
GCOV=$DEVKITPRO/devkitA64/bin/aarch64-none-elf-gcov-tool
rm -rf out/pgo-gcda
python3 tools/pgo_unpack.py pgo out/pgo-gcda --gcov-tool "$GCOV"
PROFILE_ID=$(cat "pgo/$PROFILE.fxpg" "pgo/$PROFILE.prepass.fxpg" pgo/functions.txt.gz | sha1sum | cut -c1-16)
echo "== build"
cmake -S app -B out/nx2 -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="$ROOT/switch2/cmake/switch2-devkitA64.cmake" -DREXSDK_DIR="$ROOT/sdk" \
    -DREX_OUTPUT_DIR="$ROOT/out/nx2/sdk-lib" -DFF13_DRAKO3D_ROOT="$LIBS" -DFF13_DRAKO_GLSLANG="$GLSLANG" \
    -DFNXF_XIII_2_LTO=OFF -DFNXF_XIII_2_PGO=use -DFNXF_XIII_2_PGO_DIR="$ROOT/out/pgo-gcda" -DFNXF_XIII_2_PGO_PROFILE_ID="$PROFILE_ID"
ninja -C out/nx2 -j "$JOBS" 2>&1 | tee out/nx2-build.log
python3 tools/kit_check.py --log out/nx2-build.log

SD=$ROOT/out/sd/switch/fnxf_xiii-2
mkdir -p "$SD/assets" "$SD/shaders" "$SD/lang" "$SD/dlcs"
cp out/nx2/fnxf_xiii_2.nro "$SD/fnxf_xiii-2.nro"
cp shaders/*_release.txt "$SD/shaders/"
for z in lang/*.zip; do [ -f "$z" ] && cp "$z" "$SD/lang/" || true; done
cp assets/fnxf_xiii_2_hashes.txt "$SD/assets/"
echo "build: done. Copy the contents of $GAME into $SD/assets, then out/sd/switch to the root of the SD card."
