#!/bin/sh
# Regenerates asm_hud_leaves.c and asm_controls_leaves.c: the original x86 asm of the Tier 3 graphics, HUD,
# font, timer and input leaves, for the C-vs-asm benches in hud_tests.c (test_asm_hud_*) and controls_tests.c
# (test_asm_controls_*).
#
# Needs Python 3 with capstone (and pefile with the exe). With the original CARMA2_HW.EXE in the repo root its
# bytes are used; without it the original constants come from the ORIG_ windows embedded in the committed
# asm_*.c benches (--orig-from-benches), and the extractor fails if a routine reads original data outside them.
# The benches build only in an x86 tree (MSVC build32, or clang -m32 via clang32_benches.sh).
# Run from anywhere with Git Bash or a POSIX sh:
#   sh src/carma2/tests/regen_asm_hud_leaves.sh
#
# Calling conventions: every function here is fastcall in the original (`ret 4n`), so the --entry thunks leave
# the stack to the asm; :callee is spelled out anyway. Non-matching builds compile every callee as cdecl, so the
# C-only callees that take ECX/EDX go through --thunk bridges (DRTextWidth, PDSetPalette, PDFatalError and the
# key-polling helpers that EdgeTriggeryKey only reaches on a stale poll).
set -e
REPO_ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
EXTRACT="$REPO_ROOT/.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py"
PYTHON=${PYTHON:-python}
command -v "$PYTHON" >/dev/null 2>&1 || PYTHON=python3
C="$REPO_ROOT/src/carma2/common"
T="$REPO_ROOT/src/carma2/tests"
if [ -f "$REPO_ROOT/CARMA2_HW.EXE" ]; then
    set -- --exe "$REPO_ROOT/CARMA2_HW.EXE"
else
    # asm_pedestrn.c holds zero bytes where its own harvest had no data; they contradict the real bytes in
    # asm_hull.c / asm_trig.c, so it is left out (as in regen_asm_wave4_f.sh).
    set -- --orig-from-benches "$T/asm_*.c" --orig-exclude "$T/asm_pedestrn.c"
fi
# The source's GetOpponentStatus block runs on past its jump table into the bytes of the next function (as
# _emit). Those bytes are never executed, but they name original globals; point them at a placeholder so the
# harvest does not need them (the tail is cut off again below).
DEAD_TAIL="--raw 0x75d8a0=gHudAsmDeadTail --raw 0x75d8a8=gHudAsmDeadTail --raw 0x75d95c=gHudAsmDeadTail --raw 0x75d988=gHudAsmDeadTail --raw 0x75d990=gHudAsmDeadTail --raw 0x79efb8=gHudAsmDeadTail"
# Two matching-only symbols are native arrays under another name (INTENTIONAL DEPARTURE, harness only):
#   gMatchData_0065699c is gGraf_data + 0xa44, the end of gGraf_data[2] (2 * 0x520 bytes) seen from the "+4" cursor that CalcGrafDataIndex's loop stops at;
#   gMatchData_0068b920 is the row buffer FUN_0047d700 stages through, which the port calls gPixelmap_copy_buffer.
# the glob is expanded by the extractor, not the shell; DEAD_TAIL is split into words on purpose
set -f

"$PYTHON" "$EXTRACT" \
    "$C/displays.c,$C/font.c,$C/grafdata.c,$C/graphics.c,$C/graphics2.c,$C/timer.c" \
    GetOpponentStatus ClearQueuedHeadups UpdateHeadupPositions MungeHeadupWidth NewTextHeadupSlot2 \
    DrawCockpitHands DRTextCleverWidth CalcGrafDataIndex \
    DRPixelmapRectangleMaskedCopy FUN_0047d700 DRPixelmapBlend75Copy SetFadedPalette \
    FUN_0047c670 MungeClipPlane DR16BitPixelmapRotatedAndFeatheredCopy DRPixelmapRotatedAndFeatheredCopy \
    Timers_StartFrame Timers_EndFrame \
    "$@" \
    --thunk DRTextWidth=0 --thunk PDSetPalette=0 --thunk PDFatalError=0 \
    $DEAD_TAIL \
    --raw 0x65699c=gGraf_data+0xa44 --raw 0x68b920=gPixelmap_copy_buffer \
    --entry GetOpponentStatus=0:callee --entry ClearQueuedHeadups=0:callee \
    --entry UpdateHeadupPositions=0:callee --entry MungeHeadupWidth=0:callee \
    --entry NewTextHeadupSlot2=4:callee --entry DrawCockpitHands=0:callee \
    --entry DRTextCleverWidth=0:callee --entry CalcGrafDataIndex=0:callee \
    --entry DRPixelmapRectangleMaskedCopy=6:callee --entry FUN_0047d700=4:callee \
    --entry DRPixelmapBlend75Copy=2:callee --entry SetFadedPalette=0:callee \
    --entry FUN_0047c670=4:callee --entry MungeClipPlane=3:callee \
    --entry DR16BitPixelmapRotatedAndFeatheredCopy=8:callee \
    --entry DRPixelmapRotatedAndFeatheredCopy=8:callee \
    --entry Timers_StartFrame=0:callee --entry Timers_EndFrame=0:callee \
    -o "$T/asm_hud_leaves.c"
# Timers_StartFrame / Timers_EndFrame end their loop over gTimers[19] (19 * 0x1c bytes) at "the next global in the
# exe's data layout" (gRace_over_reason, gTimers_max_index). A native link places those elsewhere, so the loops
# would run off the array: compare against the real end of the array instead (CalcGrafDataIndex's equivalent,
# gMatchData_0065699c after gGraf_data[2], is mapped with --raw above).
# INTENTIONAL DEPARTURE from the original asm, harness only.
sed -i \
    -e 's/cmp eax, offset gRace_over_reason/cmp eax, offset gTimers+0x214/' \
    -e 's/cmp eax, offset gTimers_max_index/cmp eax, offset gTimers+0x214/' \
    "$T/asm_hud_leaves.c"
# Cut GetOpponentStatus after its 7-entry jump table at +0x104 (0x4af744), written back as plain bytes: the
# extractor decodes the table and the dead tail as instructions, and the tail's absolute calls do not assemble.
"$PYTHON" - "$T/asm_hud_leaves.c" <<'EOF'
import re, sys
path = sys.argv[1]
src = open(path).read()
start = src.index("__declspec(naked) void ASM_GetOpponentStatus(void) {")
end = src.index("\n}\n}\n", start)
body = src[start:end]
pad = "            _emit 0x8d\n            _emit 0x49\n            _emit 0x00\n"
cut = body.index(pad) + len(pad)
table = [0x4af721, 0x4af725, 0x4af72c, 0x4af73a, 0x4af73a, 0x4af73a, 0x4af733]
emits = "".join("            _emit 0x%02x\n" % ((t >> (8 * k)) & 0xff) for t in table for k in range(4))
src = src[:start] + body[:cut] + emits.rstrip("\n") + src[end:]
src = re.sub(r"\nextern char gHudAsmDeadTail\[\];", "", src)
open(path, "w").write(src)
EOF
sed -i '1i /* Original asm of the Tier 3 graphics/HUD/font/timer leaves, for hud_tests.c. Regenerate: sh src/carma2/tests/regen_asm_hud_leaves.sh */\n#if defined(_M_IX86)' "$T/asm_hud_leaves.c"
echo '#endif' >> "$T/asm_hud_leaves.c"

# CyclePollKeys and EdgeTriggeryKey write gJoy_array[i - 143] as gMatchData_0074b384 + 4 * i
# (gJoy_array is at 0x74b5c0 = 0x74b384 + 143 * 4).
"$PYTHON" "$EXTRACT" \
    "$C/input.c,$C/joystick.c" \
    CyclePollKeys EdgeTriggeryKey AdjustHeadupTextBuffer FUN_0045a920 \
    "$@" \
    --thunk PDSetKeyArray=0 --thunk SetJoystickArrays=0 --thunk PDSetKeysFromJoystick=0 \
    --raw 0x74b384=gJoy_array-0x23c \
    --entry CyclePollKeys=0:callee --entry EdgeTriggeryKey=0:callee \
    --entry AdjustHeadupTextBuffer=0:callee --entry FUN_0045a920=1:callee \
    -o "$T/asm_controls_leaves.c"
sed -i '1i /* Original asm of the Tier 3 input/joystick leaves, for controls_tests.c. Regenerate: sh src/carma2/tests/regen_asm_hud_leaves.sh */\n#if defined(_M_IX86)' "$T/asm_controls_leaves.c"
echo '#endif' >> "$T/asm_controls_leaves.c"
