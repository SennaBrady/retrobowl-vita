#!/usr/bin/env bash
# Build YoYo Loader's dependencies into the project-local softfp VitaSDK.
# Mirrors the upstream CI (yoyoloader_vita/.github/workflows).
set -euo pipefail
# VITASDK must point at a softfp VitaSDK (e.g. unpacked from the atamanenko/vitasdk-softfp Docker image)
: "${VITASDK:?set VITASDK to a softfp VitaSDK}"
export PATH=$VITASDK/bin:$PATH
REPO=$(cd "$(dirname "$0")/.." && pwd)
LOADER=$REPO
SRC=${DEPS_SRC:-$REPO/build/deps-src}
J=$(nproc)
export CMAKE_POLICY_VERSION_MINIMUM=3.5  # CMake 4 dropped <3.5 compat; nested projects read this env var
LIB=$VITASDK/arm-vita-eabi/lib
mkdir -p "$SRC"

cp "$LOADER"/stubs/libkubridge_stub.a "$LOADER"/stubs/libkubridge_stub_weak.a "$LIB"/
cp "$LOADER"/libs/libsndfile.a "$LOADER"/libs/libcurl.a "$LOADER"/libs/libssl.a "$LOADER"/libs/libcrypto.a "$LIB"/

clone() { [ -d "$SRC/$2" ] || git clone --depth 1 ${3:-} "$1" "$SRC/$2"; }
TC="-DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS=-mfloat-abi=softfp"

clone https://github.com/bythos14/kubridge.git kubridge
(cd "$SRC/kubridge" && cmake $TC . && make -j$J install)
# cmake install can skip these as "Up-to-date" after the copy above; the loader needs kuKernelMemProtect from kubridge's own stubs
cp "$SRC"/kubridge/libkubridge_stub.a "$SRC"/kubridge/libkubridge_stub_weak.a "$LIB"/

clone https://github.com/Rinnegatamante/openal-soft.git openal-soft "-b vgl --single-branch"
(mkdir -p "$SRC/openal-soft/build" && cd "$SRC/openal-soft/build" && cmake $TC .. && make -j$J install)

clone https://github.com/bythos14/SceShaccCgExt.git SceShaccCgExt
(mkdir -p "$SRC/SceShaccCgExt/build" && cd "$SRC/SceShaccCgExt/build" && cmake -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake .. && make -j$J install)

clone https://github.com/Rinnegatamante/vitaShaRK.git vitaShaRK
make -C "$SRC/vitaShaRK" -j$J install

clone https://github.com/Rinnegatamante/vitaGL.git vitaGL
# Pinned: vitaGL 20f0123 (2026-10-29) changed vglForceAlloc's signature, which the loader doesn't use yet
(cd "$SRC/vitaGL" && git fetch -q --shallow-since=2026-09-01 && git checkout -q 76f43e6)
make -C "$SRC/vitaGL" clean
make -C "$SRC/vitaGL" DEPTH_STENCIL_HACK=1 SOFTFP_ABI=1 NO_DEBUG=1 SHARED_RENDERTARGETS=1 NO_SPLASHSCREEN=1 ENABLE_LEGACY_PIPELINE=1 -j$J install

clone https://github.com/frangarcj/opensles.git opensles
make -C "$SRC/opensles/libopensles" -j$J install

echo "deps OK"
