#!/usr/bin/env bash
# Boot smoke test: generate the synthetic DATA/ tree, start the game on it and
# check that it is still running (i.e. reached the front end without a fatal
# error) after a few seconds.
#
# Usage: scripts/testdata/smoke_test.sh <carpocalypse2-binary> [seconds] [screenshot.png]
#
# Without a DISPLAY the game runs under xvfb-run. A screenshot needs xwd and
# ImageMagick's convert. Exit status 0 = still alive and no fatal error in
# DIAGNOST.TXT; the work directory is kept on failure for inspection.
set -u

if [ $# -lt 1 ]; then
    sed -n '2,10p' "$0" | sed 's/^# \{0,1\}//'
    exit 2
fi
game=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
secs=${2:-15}
shot=${3:-}
[ -n "$shot" ] && shot=$(cd "$(dirname "$shot")" && pwd)/$(basename "$shot")
here=$(cd "$(dirname "$0")" && pwd)
work=$(mktemp -d "${TMPDIR:-/tmp}/c2smoke.XXXXXX")

python3 "$here/sounds.py" || exit 1
python3 "$here/make_boot_data.py" "$work" || exit 1
cd "$work" || exit 1

# The inner script runs with a display: start the game, wait, optionally grab
# the screen, then report whether the game survived and stop it.
cat > run_inner.sh <<'EOF'
"$GAME" > run.log 2>&1 &
pid=$!
sleep "$SECS"
if [ -n "$SHOT" ]; then
    xwd -root -silent | convert xwd:- "$SHOT"
fi
if kill -0 "$pid" 2>/dev/null; then
    echo alive > status
    kill -INT "$pid"; sleep 1; kill -9 "$pid" 2>/dev/null
else
    wait "$pid"; echo "exited $?" > status
fi
EOF

export GAME="$game" SECS="$secs" SHOT="$shot"
export C2_RENDERER=${C2_RENDERER:-software} SDL_AUDIO_DRIVER=${SDL_AUDIO_DRIVER:-dummy}
export CARPOCALYPSE2_NO_DIALOG=1
if [ -n "${DISPLAY:-}" ]; then
    bash run_inner.sh
else
    xvfb-run -a -s "-screen 0 800x600x24" bash run_inner.sh
fi

status=$(cat status 2>/dev/null || echo "no status")
if [ "$status" = alive ] && ! grep -qE 'FATAL ERROR|BRender FAILURE' DIAGNOST.TXT 2>/dev/null; then
    echo "smoke test passed: game alive after ${secs}s${shot:+, screenshot $shot}"
    cd / && rm -rf "$work"
    exit 0
fi
echo "smoke test FAILED ($status); work dir kept: $work"
grep -E 'FATAL ERROR|BRender FAILURE' -A1 DIAGNOST.TXT 2>/dev/null | tail -4
exit 1
