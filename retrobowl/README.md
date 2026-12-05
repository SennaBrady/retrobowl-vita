# Retro Bowl for PS Vita (bring your own APK)

An unofficial PS Vita port of the Android version of **Retro Bowl** (New Star Games), built on a patched
[YoYo Loader](https://github.com/Rinnegatamante/yoyoloader_vita) by Rinnegatamante.

**No game files are included or distributed.** You need your own legally obtained copy of Retro Bowl
for Android. Please support New Star Games by buying the game.

## Install

1. Install `kubridge.skprx` and `fd_fix.skprx` (under `*KERNEL` in `ux0:tai/config.txt`) and `libshacccg.suprx`.
2. Install `RetroBowl-BYO.vpk` with VitaShell.
3. Copy your own Retro Bowl APK (**armeabi-v7a**, tested with 1.6.28) to `ux0:data/gms/RETROBOWL/game.apk`.
4. Launch. The first boot decodes the game's textures and caches them in `ux0:data/gms/RETROBOWL/assets/`,
   so later boots load them faster. Allow about 150 MB free on ux0:.

## Changes over upstream YoYo Loader

Needed for the newer GameMaker runtime used by Retro Bowl 1.6.x:

- About 90 extra bionic imports (`loader/extra_dynlib.c`): locale `_l` functions, `_chk` functions, rwlock, dirent, statvfs and more.
- Bionic ABI fixes: clock IDs in `clock_gettime`, XSI `strerror_r`, `ETIMEDOUT` from timed waits,
  static init for zero-initialised condition variables, and timed-wait deadlines re-based onto `gettimeofday`.
- One-time hash index of the APK's zip directory, so asset lookups no longer scan the APK (menus went from 5-10 s to instant).
- `LoadTextureFromQOIF` hook with an on-device cache of decoded texture pages.
- The standalone runner falls back to `ux0:data/gms/<TITLEID>/game.apk` when the VPK has no `game.apk`.

## Build

Needs a **softfp** VitaSDK (`VITASDK=/path/to/vitasdk-softfp`), as upstream YoYo Loader does.

```
retrobowl/build_deps.sh     # loader dependencies (kubridge, openal-soft, vitaGL, ...)
retrobowl/build_loader.sh   # launcher + standalone runner
retrobowl/package_byo.sh    # build/RetroBowl-BYO.vpk (refuses to package any game data)
```

Licensed MIT, like upstream. Retro Bowl is © New Star Games; this project is not affiliated with or endorsed by them.
