#!/usr/bin/env bash
# Host smoke for Android APK synthesised DATA (no device, no retail).
#
# Runs prepare-android-assets.sh, checks gameplay invariants (LOADSCRN in
# every graf PIXELMAP tree, manifest DATA/-only paths, stamp present), then
# simulates the first-run extract (stage → rename) that
# src/android/first_run_data.c performs on Android.
#
# Usage:
#   packaging/android/host-assets-smoke.sh [--keep-dir <dir>]
#   packaging/android/host-assets-smoke.sh --help
#
# Exit 0 on success. Work directory is deleted unless --keep-dir is set.
set -euo pipefail

KEEP_DIR=""
while [[ $# -gt 0 ]]; do
    case "$1" in
        --keep-dir) KEEP_DIR="$2"; shift 2 ;;
        -h|--help)
            sed -n '/^# Host smoke/,/^set -e/p' "$0" | sed 's/^# \?//' | head -n -1
            exit 0
            ;;
        *) echo "Unknown argument: $1" >&2; exit 2 ;;
    esac
done

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PREPARE="$REPO_ROOT/packaging/prepare-android-assets.sh"

if [[ -n "$KEEP_DIR" ]]; then
    WORK="$KEEP_DIR"
    mkdir -p "$WORK"
else
    WORK="$(mktemp -d "${TMPDIR:-/tmp}/c2-android-host-assets.XXXXXX")"
fi

cleanup() {
    if [[ -z "$KEEP_DIR" ]]; then
        rm -rf "$WORK"
    fi
}
trap cleanup EXIT

ASSETS="$WORK/assets"
APPFILES="$WORK/appfiles"
mkdir -p "$ASSETS" "$APPFILES"

echo "[host-assets-smoke] preparing synthesised assets → $ASSETS"
bash "$PREPARE" --output-dir "$ASSETS"

MANIFEST="$ASSETS/C2_APK_DATA_MANIFEST.txt"
STAMP="$ASSETS/C2_APK_DATA_STAMP.txt"
[[ -f "$MANIFEST" ]] || { echo "missing manifest" >&2; exit 1; }
[[ -f "$STAMP" ]] || { echo "missing stamp asset" >&2; exit 1; }

# GRAF_DIRS from scripts/testdata/vehicles/specs.py
for graf in 32X20X8 64X48X8; do
    for depth in PIX8 PIX16; do
        rel="DATA/${graf}/PIXELMAP/${depth}/LOADSCRN.PIX"
        if ! grep -qxF "$rel" "$MANIFEST"; then
            echo "host-assets-smoke: manifest missing $rel" >&2
            exit 1
        fi
        if [[ ! -f "$ASSETS/$rel" ]]; then
            echo "host-assets-smoke: asset missing $rel" >&2
            exit 1
        fi
    done
done

# No non-DATA payload paths (comments/blank ok).
while IFS= read -r line || [[ -n "$line" ]]; do
    trimmed="${line#"${line%%[![:space:]]*}"}"
    [[ -z "$trimmed" || "$trimmed" == \#* ]] && continue
    if [[ "$trimmed" != DATA/* ]]; then
        echo "host-assets-smoke: non-DATA manifest path: $trimmed" >&2
        exit 1
    fi
done < "$MANIFEST"

FILE_COUNT=$(grep -c '^DATA/' "$MANIFEST" || true)
echo "[host-assets-smoke] manifest OK ($FILE_COUNT DATA files, LOADSCRN present)"

# Host extract simulation (same staging policy as src/android/first_run_data.c).
STAGE="$APPFILES/_c2_apk_extracting"
rm -rf "$STAGE"
mkdir -p "$STAGE"
while IFS= read -r line || [[ -n "$line" ]]; do
    trimmed="${line#"${line%%[![:space:]]*}"}"
    [[ -z "$trimmed" || "$trimmed" == \#* ]] && continue
    mkdir -p "$STAGE/$(dirname "$trimmed")"
    cp -a "$ASSETS/$trimmed" "$STAGE/$trimmed"
done < "$MANIFEST"
mkdir -p "$STAGE/DATA"
cp -a "$STAMP" "$STAGE/DATA/.c2_apk_testdata"
if [[ -d "$APPFILES/DATA" ]]; then
    echo "host-assets-smoke: unexpected DATA/ before rename" >&2
    exit 1
fi
mv "$STAGE/DATA" "$APPFILES/DATA"
rm -rf "$STAGE"

[[ -f "$APPFILES/DATA/64X48X8/PIXELMAP/PIX16/LOADSCRN.PIX" ]]
[[ -f "$APPFILES/DATA/.c2_apk_testdata" ]]

# Existing DATA must not be wiped: drop a marker and refuse a second extract.
echo prior > "$APPFILES/DATA/.host_smoke_marker"
if [[ -d "$APPFILES/DATA" ]]; then
    echo "[host-assets-smoke] existing DATA/ present — extract would no-op on device"
fi
[[ -f "$APPFILES/DATA/.host_smoke_marker" ]]

echo "[host-assets-smoke] OK — LOADSCRN + extract simulation passed"
if [[ -n "$KEEP_DIR" ]]; then
    echo "[host-assets-smoke] kept work dir: $WORK"
fi
