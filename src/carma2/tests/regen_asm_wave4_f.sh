#!/bin/sh
# Regenerates asm_wave4_f_math.c and asm_wave4_f_elem.c: original x86 asm for
# the WS-P3-F Batch 1 benches in math_util_tests.c and world_fx_tests.c.
#
# Needs the original CARMA2_HW.EXE in the repo root plus Python with pefile
# and capstone, and builds only in an x86 MSVC tree.
# Run from anywhere with Git Bash:
#   sh src/carma2/tests/regen_asm_wave4_f.sh
#
# platform/CMakeLists.txt links asm_wave4_f_math.c into c2_math_util_tests
# (defining C2_HAVE_ASM_WAVE4_F_MATH) and asm_wave4_f_elem.c into
# c2_world_fx_tests (defining C2_HAVE_ASM_WAVE4_F_ELEM) only when those files
# exist, so portable 64-bit builds and CI run without CARMA2_HW.EXE.
set -e
REPO_ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
EXTRACT="$REPO_ROOT/.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py"

python "$EXTRACT" \
    "$REPO_ROOT/src/brender/core/math/angles.c,$REPO_ROOT/src/brender/core/math/plane.c,$REPO_ROOT/src/brender/core/math/quat.c,$REPO_ROOT/src/brender/core/math/matrix34.c,$REPO_ROOT/src/brender/core/math/vector.c" \
    BrEulerToMatrix34 BrMatrix34ToEuler BrEulerToQuat BrPlaneEquation \
    BrQuatMul BrQuatNormalise BrQuatInvert BrQuatToMatrix34 \
    BrMatrix34Mul BrMatrix34Inverse BrMatrix34LPNormalise BrVector3Normalise \
    --exe "$REPO_ROOT/CARMA2_HW.EXE" \
    --entry BrEulerToMatrix34=2 --entry BrMatrix34ToEuler=2 --entry BrEulerToQuat=2 \
    --entry BrPlaneEquation=4 \
    --entry BrQuatMul=3 --entry BrQuatNormalise=2 --entry BrQuatInvert=2 --entry BrQuatToMatrix34=2 \
    --entry BrMatrix34Mul=3 --entry BrMatrix34Inverse=2 --entry BrMatrix34LPNormalise=2 \
    --entry BrVector3Normalise=2 \
    -o "$REPO_ROOT/src/carma2/tests/asm_wave4_f_math.c"
sed -i '1i /* Original asm of WS-P3-F Batch 1 BRender math leaves, for math_util_tests.c. Regenerate: sh src/carma2/tests/regen_asm_wave4_f.sh */\n#if defined(_M_IX86)' "$REPO_ROOT/src/carma2/tests/asm_wave4_f_math.c"
echo '#endif' >> "$REPO_ROOT/src/carma2/tests/asm_wave4_f_math.c"

python "$EXTRACT" \
    "$REPO_ROOT/src/carma2/common/oil.c,$REPO_ROOT/src/carma2/common/graphics.c,$REPO_ROOT/src/carma2/common/world.c,$REPO_ROOT/src/carma2/common/controls.c,$REPO_ROOT/src/carma2/common/sound.c,$REPO_ROOT/src/carma2/s3/src/sample.c" \
    ResetOilSpills PointInSpill DistanceFromPlane CalcMapCheckpoint \
    LollipopizeActor FindNearestPed FoundSoundSource S3GetDescriptorByID S3CheckWavHeader \
    --exe "$REPO_ROOT/CARMA2_HW.EXE" \
    --entry ResetOilSpills=0 --entry PointInSpill=0 \
    --entry DistanceFromPlane=4 --entry CalcMapCheckpoint=2 \
    --entry LollipopizeActor=1 --entry FindNearestPed=0 --entry FoundSoundSource=0 \
    --entry S3GetDescriptorByID=0 --entry S3CheckWavHeader=2 \
    -o "$REPO_ROOT/src/carma2/tests/asm_wave4_f_elem.c"
sed -i '1i /* Original asm of WS-P3-F Batch 1 common/S3 leaves, for world_fx_tests.c. Regenerate: sh src/carma2/tests/regen_asm_wave4_f.sh */\n#if defined(_M_IX86)' "$REPO_ROOT/src/carma2/tests/asm_wave4_f_elem.c"
echo '#endif' >> "$REPO_ROOT/src/carma2/tests/asm_wave4_f_elem.c"
