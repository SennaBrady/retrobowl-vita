#!/usr/bin/env bash
# Build YoYo Loader (launcher VPK + standalone runner) with the softfp VitaSDK.
# Mirrors the upstream CI, without the video-playback variants.
set -euo pipefail
# VITASDK must point at a softfp VitaSDK (e.g. unpacked from the atamanenko/vitasdk-softfp Docker image)
: "${VITASDK:?set VITASDK to a softfp VitaSDK}"
export PATH=$VITASDK/bin:$PATH
REPO=$(cd "$(dirname "$0")/.." && pwd)
export CMAKE_POLICY_VERSION_MINIMUM=3.5
L=$REPO
OUT=$REPO/build
J=$(nproc)
TC="-DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake"
mkdir -p "$OUT"/loader "$OUT"/standalone

# Game runner used by the launcher (loader.bin; loader2.bin is the same build here)
(cd "$OUT/loader" && cmake $TC -DLOADER=1 "$L" && make -j$J && cp loader2.bin loader.bin)

# Standalone runner, used for a dedicated Retro Bowl bubble
(cd "$OUT/standalone" && cmake $TC -DLOADER=1 -DSTANDALONE=1 "$L" && make -j$J)

# Launcher (game selector) VPK, which bundles loader.bin/loader2.bin from its build dir
mkdir -p "$OUT/launcher"
cp "$OUT/loader/loader.bin" "$OUT/loader/loader2.bin" "$OUT/launcher/"
(cd "$OUT/launcher" && cmake $TC "$L" && make -j$J)
ls -la "$OUT/launcher/YoYoLoader.vpk" "$OUT/standalone/loader2.bin"
