#!/usr/bin/env bash
# Device/emulator sideload smoke for Carpocalypse2 Android APKs.
#
# Automates what adb can verify after a synthesised-DATA APK install. Visual
# gameplay (touch pads, menu taps, LOADSCRN splash) still needs a human eye —
# see "Still manual" below and packaging/android/README.md.
#
# Usage:
#   packaging/android/sideload-smoke.sh --apk <path.apk> [--package com.carpocalypse2.game]
#   packaging/android/sideload-smoke.sh --apk <path.apk> --skip-install   # already installed
#   packaging/android/sideload-smoke.sh --help
#
# Requires: adb, a connected device or emulator matching the APK ABI.
# Does not require retail Carmageddon II data.
set -euo pipefail

APK=""
PACKAGE="com.carpocalypse2.game"
SKIP_INSTALL=0
LAUNCH_WAIT_SECS="${C2_ANDROID_SMOKE_WAIT:-8}"

while [[ $# -gt 0 ]]; do
    case "$1" in
        --apk) APK="$2"; shift 2 ;;
        --package) PACKAGE="$2"; shift 2 ;;
        --skip-install) SKIP_INSTALL=1; shift ;;
        -h|--help)
            sed -n '/^# Device\/emulator/,/^set -e/p' "$0" | sed 's/^# \?//' | head -n -1
            exit 0
            ;;
        *) echo "Unknown argument: $1" >&2; exit 2 ;;
    esac
done

if [[ -z "$APK" && "$SKIP_INSTALL" -eq 0 ]]; then
    echo "sideload-smoke: --apk is required unless --skip-install" >&2
    exit 2
fi

if ! command -v adb >/dev/null 2>&1; then
    echo "sideload-smoke: adb not found on PATH" >&2
    exit 1
fi

DEVICES="$(adb devices | awk 'NR>1 && $2=="device" {print $1}')"
if [[ -z "$DEVICES" ]]; then
    echo "sideload-smoke: no adb device/emulator in 'device' state" >&2
    echo "  connect a phone/emulator, then: adb devices" >&2
    exit 1
fi
DEVICE_COUNT="$(printf '%s\n' "$DEVICES" | wc -l | tr -d ' ')"
if [[ "$DEVICE_COUNT" -ne 1 ]]; then
    echo "sideload-smoke: expected exactly one device, found $DEVICE_COUNT:" >&2
    printf '%s\n' "$DEVICES" >&2
    echo "  set ANDROID_SERIAL to pick one" >&2
    exit 1
fi

ABI="$(adb shell getprop ro.product.cpu.abi | tr -d '\r')"
echo "[sideload-smoke] device ABI=$ABI"

if [[ -n "$APK" ]]; then
    BASE="$(basename "$APK" .apk)"
    DIR="$(cd "$(dirname "$APK")" && pwd)"
    SIGNING="$DIR/${BASE}.signing.txt"
    CERT="$DIR/${BASE}.cert-sha256"
    if [[ -f "$SIGNING" ]]; then
        echo "[sideload-smoke] signing sidecar:"
        sed -n '1,20p' "$SIGNING" | sed 's/^/  /'
    else
        echo "[sideload-smoke] note: no ${BASE}.signing.txt beside APK"
    fi
    if [[ -f "$CERT" ]]; then
        echo "[sideload-smoke] cert-sha256=$(cat "$CERT")"
    fi
    # Soft ABI hint from filename.
    if [[ "$APK" == *arm64-v8a* && "$ABI" != arm64-v8a* ]]; then
        echo "sideload-smoke: warning: APK name suggests arm64-v8a but device is $ABI" >&2
    fi
    if [[ "$APK" == *armeabi-v7a* && "$ABI" != armeabi-v7a* && "$ABI" != arm64-v8a* ]]; then
        echo "sideload-smoke: warning: APK name suggests armeabi-v7a but device is $ABI" >&2
    fi
fi

if [[ "$SKIP_INSTALL" -eq 0 ]]; then
    echo "[sideload-smoke] adb install -r $APK"
    adb install -r "$APK"
fi

if ! adb shell pm path "$PACKAGE" >/dev/null 2>&1; then
    echo "sideload-smoke: package $PACKAGE not installed" >&2
    exit 1
fi
echo "[sideload-smoke] package installed: $(adb shell pm path "$PACKAGE" | tr -d '\r')"

# Clear logcat and launch the main activity (SDLActivity).
adb logcat -c >/dev/null 2>&1 || true
echo "[sideload-smoke] launching $PACKAGE / waiting ${LAUNCH_WAIT_SECS}s"
adb shell am start -n "${PACKAGE}/org.libsdl.app.SDLActivity" >/dev/null
sleep "$LAUNCH_WAIT_SECS"

# App files dir: synthesised DATA extract lands here on first launch.
FILES_DIR="/sdcard/Android/data/${PACKAGE}/files"
# Fall back to run-as for devices that hide the external Android/data tree.
HAS_DATA=0
if adb shell "test -d ${FILES_DIR}/DATA" 2>/dev/null; then
    HAS_DATA=1
elif adb shell "run-as ${PACKAGE} test -d files/DATA" 2>/dev/null; then
    HAS_DATA=1
    FILES_DIR="(run-as ${PACKAGE})/files"
fi

if [[ "$HAS_DATA" -eq 1 ]]; then
    echo "[sideload-smoke] DATA/ present under app files ($FILES_DIR)"
else
    echo "[sideload-smoke] WARNING: could not see DATA/ yet (scoped storage or extract still running)" >&2
    echo "  re-check manually after another launch, or inspect logcat for 'bundled DATA:'" >&2
fi

# Prefer LOADSCRN check when the path is readable.
LOADSCRN_REL="DATA/64X48X8/PIXELMAP/PIX16/LOADSCRN.PIX"
if adb shell "test -f /sdcard/Android/data/${PACKAGE}/files/${LOADSCRN_REL}" 2>/dev/null; then
    echo "[sideload-smoke] LOADSCRN.PIX present after extract"
elif adb shell "run-as ${PACKAGE} test -f files/${LOADSCRN_REL}" 2>/dev/null; then
    echo "[sideload-smoke] LOADSCRN.PIX present after extract (run-as)"
else
    echo "[sideload-smoke] note: LOADSCRN.PIX not visible via adb (may still exist; check logcat)"
fi

if adb logcat -d 2>/dev/null | grep -E 'bundled DATA:|FATAL|AndroidRuntime' | tail -n 30 | grep -q .; then
    echo "[sideload-smoke] recent logcat (bundled DATA / fatal):"
    adb logcat -d 2>/dev/null | grep -E 'bundled DATA:|FATAL|AndroidRuntime' | tail -n 30 | sed 's/^/  /'
fi

cat <<'EOF'

[sideload-smoke] automated checks finished.

Still manual (human / visual):
  1. Front-end menus respond to taps (mouse/click path) and slider drags.
  2. During a race, virtual pads steer / accel / brake; centre taps still pointer.
  3. LOADSCRN splash is visible when starting a race (StartLoadingScreen).
  4. Landscape lock; debug↔release signing switch still needs uninstall.
  5. Optional: C2_TOUCH_CONTROLS=0 disables pads; physical gamepad still works.

Host-only (no device): packaging/android/host-assets-smoke.sh
Unit / ctest: controls_tests (touch + manifest) + android_apk_assets_tests
EOF
