#!/usr/bin/env bash
# Package the public "bring your own APK" Retro Bowl bubble.
# Contains ONLY the YoYo Loader runner (MIT) and its generic LiveArea art: no game code or assets.
# The player copies their own armeabi-v7a Retro Bowl APK to ux0:data/gms/RETROBOWL/game.apk.
set -euo pipefail
# VITASDK must point at a softfp VitaSDK (e.g. unpacked from the atamanenko/vitasdk-softfp Docker image)
: "${VITASDK:?set VITASDK to a softfp VitaSDK}"
export PATH=$VITASDK/bin:$PATH
REPO=$(cd "$(dirname "$0")/.." && pwd)
L=$REPO
TITLE_ID=RETROBOWL
NAME="Retro Bowl"
STAGE=$REPO/build/stage-byo
OUT=$REPO/build/RetroBowl-BYO.vpk
mkdir -p "$(dirname "$OUT")"
rm -rf "$STAGE" && mkdir -p "$STAGE"
cp "$REPO/build/standalone/loader2.bin" "$STAGE/eboot.bin"
vita-mksfoex -d ATTRIBUTE2=12 -s TITLE_ID="$TITLE_ID" "$NAME" "$STAGE/param.sfo"
rm -f "$OUT"
vita-pack-vpk -s "$STAGE/param.sfo" -b "$STAGE/eboot.bin" "$OUT" \
  -a "$L/livearea/icon0.png=sce_sys/icon0.png" \
  -a "$L/livearea/bg0.png=sce_sys/livearea/contents/bg.png" \
  -a "$L/livearea/default_gate.png=sce_sys/livearea/contents/startup.png" \
  -a "$L/launcher/builder/assets/template.xml=sce_sys/livearea/contents/template.xml" \
  -a "$L/LICENSE=LICENSE.txt"
rm -rf "$STAGE"
# Guard: refuse to produce a public vpk that carries game data
if unzip -l "$OUT" | grep -Eiq 'game\.apk|\.rgba|libyoyo|game\.droid|assets/'; then
  echo "ERROR: game data found in $OUT" >&2; rm -f "$OUT"; exit 1
fi
unzip -l "$OUT"
sha256sum "$OUT"
