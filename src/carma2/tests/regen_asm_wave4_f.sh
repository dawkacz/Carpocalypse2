#!/bin/sh
# Regenerates asm_wave4_f_math.c and asm_wave4_f_elem.c: original x86 asm for
# the WS-P3-F Batch 1 benches in math_util_tests.c and world_fx_tests.c.
#
# Needs Python with capstone (and pefile with the exe). With the original CARMA2_HW.EXE in the repo
# root its bytes are used; without it the original constants come from the ORIG_ windows already
# embedded in the committed asm_*.c benches (asm_extract.py --orig-from-benches), and the extractor
# fails (writing nothing) if a routine reads original data outside them. The benches build only in an
# x86 tree (MSVC, or clang -m32 via clang32_benches.sh).
# Run from anywhere with Git Bash or a POSIX sh:
#   sh src/carma2/tests/regen_asm_wave4_f.sh
#
# Every BRender math function here is cdecl in the original (bare `ret`), the common/S3 leaves are
# fastcall (`ret 4n`). The `--entry NAME=N` thunks must therefore NOT all be "call ASM_X; ret": for a
# cdecl callee the thunk has to `add esp, 4n` after the call. asm_extract.py reads the convention from
# the asm's own `ret`s and exits if it contradicts N, so no per-function flag is needed here.
#
# platform/CMakeLists.txt links asm_wave4_f_math.c into c2_math_util_tests
# (defining C2_HAVE_ASM_WAVE4_F_MATH) and asm_wave4_f_elem.c into
# c2_world_fx_tests (defining C2_HAVE_ASM_WAVE4_F_ELEM) only when those files
# exist, so portable 64-bit builds and CI run without CARMA2_HW.EXE.
set -e
REPO_ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
EXTRACT="$REPO_ROOT/.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py"
PYTHON=${PYTHON:-python}
command -v "$PYTHON" >/dev/null 2>&1 || PYTHON=python3
# angles.c indexes the 128-byte Euler axis table at 0x66cba0 (4 bytes per order, three views at +0/+1/+2).
# The exe has it. A harvest only knows the 16 bytes matching_globals.c declares (orders 0-3) and would
# read zeros for every order >= 4, so those benches would fail for no reason in the port: point the asm at
# the port's own OrderAxes instead (same 4-byte layout, order_info). INTENTIONAL DEPARTURE: without the exe
# the bench no longer checks OrderAxes against the original beyond its first four rows.
MATH_EXTRA=""
if [ -f "$REPO_ROOT/CARMA2_HW.EXE" ]; then
    set -- --exe "$REPO_ROOT/CARMA2_HW.EXE"
else
    MATH_EXTRA="--raw 0x66cba0=OrderAxes --raw 0x66cba1=OrderAxes+1 --raw 0x66cba2=OrderAxes+2"
    # asm_pedestrn.c holds zero bytes where its own harvest had no data; they contradict the real bytes
    # in asm_hull.c / asm_trig.c, so it is left out.
    set -- --orig-from-benches "$REPO_ROOT/src/carma2/tests/asm_*.c" --orig-exclude "$REPO_ROOT/src/carma2/tests/asm_pedestrn.c"
fi
# the glob is expanded by the extractor, not the shell; MATH_EXTRA is three words per option on purpose
set -f

"$PYTHON" "$EXTRACT" \
    "$REPO_ROOT/src/brender/core/math/angles.c,$REPO_ROOT/src/brender/core/math/plane.c,$REPO_ROOT/src/brender/core/math/quat.c,$REPO_ROOT/src/brender/core/math/matrix34.c,$REPO_ROOT/src/brender/core/math/vector.c" \
    BrEulerToMatrix34 BrMatrix34ToEuler BrEulerToQuat BrPlaneEquation \
    BrQuatMul BrQuatNormalise BrQuatInvert BrQuatToMatrix34 \
    BrMatrix34Mul BrMatrix34Inverse BrMatrix34LPNormalise BrVector3Normalise \
    "$@" $MATH_EXTRA \
    --entry BrEulerToMatrix34=2 --entry BrMatrix34ToEuler=2 --entry BrEulerToQuat=2 \
    --entry BrPlaneEquation=4 \
    --entry BrQuatMul=3 --entry BrQuatNormalise=2 --entry BrQuatInvert=2 --entry BrQuatToMatrix34=2 \
    --entry BrMatrix34Mul=3 --entry BrMatrix34Inverse=2 --entry BrMatrix34LPNormalise=2 \
    --entry BrVector3Normalise=2 \
    -o "$REPO_ROOT/src/carma2/tests/asm_wave4_f_math.c"
sed -i '1i /* Original asm of WS-P3-F Batch 1 BRender math leaves, for math_util_tests.c. Regenerate: sh src/carma2/tests/regen_asm_wave4_f.sh */\n#if defined(_M_IX86)' "$REPO_ROOT/src/carma2/tests/asm_wave4_f_math.c"
echo '#endif' >> "$REPO_ROOT/src/carma2/tests/asm_wave4_f_math.c"

"$PYTHON" "$EXTRACT" \
    "$REPO_ROOT/src/carma2/common/oil.c,$REPO_ROOT/src/carma2/common/graphics.c,$REPO_ROOT/src/carma2/common/world.c,$REPO_ROOT/src/carma2/common/controls.c,$REPO_ROOT/src/carma2/common/sound.c,$REPO_ROOT/src/carma2/s3/src/sample.c" \
    ResetOilSpills PointInSpill DistanceFromPlane CalcMapCheckpoint \
    LollipopizeActor FindNearestPed FoundSoundSource S3GetDescriptorByID S3CheckWavHeader \
    "$@" \
    --entry ResetOilSpills=0 --entry PointInSpill=0 \
    --entry DistanceFromPlane=4 --entry CalcMapCheckpoint=2 \
    --entry LollipopizeActor=1 --entry FindNearestPed=0 --entry FoundSoundSource=0 \
    --entry S3GetDescriptorByID=0 --entry S3CheckWavHeader=2 \
    -o "$REPO_ROOT/src/carma2/tests/asm_wave4_f_elem.c"
# ResetOilSpills ends its loop at "cmp eax, offset gSFS_shortest_dist": in the exe that global is laid out
# immediately after gOily_spills[32] (32 * 0x54 = 0xa80 bytes). A native link does not place it there, so the
# loop would run off the array and crash. Compare against the real end of the array instead.
# INTENTIONAL DEPARTURE from the original asm, harness only.
sed -i 's/cmp eax, offset gSFS_shortest_dist/cmp eax, offset gOily_spills+0xa80/' "$REPO_ROOT/src/carma2/tests/asm_wave4_f_elem.c"
sed -i '1i /* Original asm of WS-P3-F Batch 1 common/S3 leaves, for world_fx_tests.c. Regenerate: sh src/carma2/tests/regen_asm_wave4_f.sh */\n#if defined(_M_IX86)' "$REPO_ROOT/src/carma2/tests/asm_wave4_f_elem.c"
echo '#endif' >> "$REPO_ROOT/src/carma2/tests/asm_wave4_f_elem.c"
