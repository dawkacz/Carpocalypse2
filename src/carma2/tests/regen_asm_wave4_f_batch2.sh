#!/bin/sh
# Regenerates asm_wave4_f_s3.c: original x86 asm for the WS-P3-F Batch 2 S3/audio benches in s3_tests.c.
#
# Needs the original CARMA2_HW.EXE in the repo root plus Python with pefile
# and capstone, and builds only in an x86 MSVC tree.
# Run from anywhere with Git Bash:
#   sh src/carma2/tests/regen_asm_wave4_f_batch2.sh
#
# platform/CMakeLists.txt links asm_wave4_f_s3.c into c2_s3_tests (defining C2_HAVE_ASM_WAVE4_F_S3) only when that
# file exists, so portable 64-bit builds and CI run without CARMA2_HW.EXE.
# --entry N is the number of stack-passed dwords (arguments beyond the first two fastcall register arguments).
set -e
REPO_ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
EXTRACT="$REPO_ROOT/.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py"

python "$EXTRACT" \
    "$REPO_ROOT/src/carma2/s3/src/3d.c,$REPO_ROOT/src/carma2/s3/src/audio.c,$REPO_ROOT/src/carma2/common/sound.c" \
    S3CalculatePriority S3GenerateTag S3GetChannelForTag S3CalculateRandomizedFields \
    S3Calculate3D S3UpdateListenerVectors S3IRandomBetween S3IRandomBetweenLog \
    S3SoundBankReaderSkipWhitespace WriteOutSoundSpec \
    --exe "$REPO_ROOT/CARMA2_HW.EXE" \
    --entry S3CalculatePriority=0 --entry S3GenerateTag=0 --entry S3GetChannelForTag=0 \
    --entry S3CalculateRandomizedFields=0 \
    --entry S3Calculate3D=0 --entry S3UpdateListenerVectors=0 \
    --entry S3IRandomBetween=1 --entry S3IRandomBetweenLog=1 \
    --entry S3SoundBankReaderSkipWhitespace=0 --entry WriteOutSoundSpec=0 \
    -o "$REPO_ROOT/src/carma2/tests/asm_wave4_f_s3.c"
sed -i '1i /* Original asm of WS-P3-F Batch 2 S3/audio leaves, for s3_tests.c. Regenerate: sh src/carma2/tests/regen_asm_wave4_f_batch2.sh */\n#if defined(_M_IX86)' "$REPO_ROOT/src/carma2/tests/asm_wave4_f_s3.c"
echo '#endif' >> "$REPO_ROOT/src/carma2/tests/asm_wave4_f_s3.c"
