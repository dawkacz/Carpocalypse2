#!/bin/sh
# Regenerates asm_trig.c: the original asm of the fast-trig and DRMatrix rotation functions, for the
# C-vs-asm tests in math_util_tests.c.  Needs the original CARMA2_HW.EXE in the repo root (its
# constant tables are copied into the file) plus Python with pefile and capstone.
# Run from anywhere with Git Bash: sh tests/regen_asm_trig.sh
set -e
cd "$(dirname "$0")/../src/original/game"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py trig.c \
    FastFloatCos FastFloatTan FastScalarCos FastScalarTan FastScalarCosAngle FastScalarTanAngle \
    DRMatrix34RotateX DRMatrix34RotateY DRMatrix34RotateZ DRMatrix34Rotate \
    DRMatrix34PreRotateX DRMatrix34PostRotateX DRMatrix34PreRotateY DRMatrix34PostRotateY \
    DRMatrix34PreRotateZ DRMatrix34PostRotateZ DRMatrix23Rotate DRMatrix23PreRotate DRMatrix23PostRotate \
    DRMatrix34RotateCos \
    --exe ../../../CARMA2_HW.EXE \
    --entry FastFloatCos=0 --entry FastFloatTan=0 --entry FastScalarCos=0 --entry FastScalarTan=0 \
    --entry FastScalarCosAngle=0 --entry FastScalarTanAngle=0 \
    --entry DRMatrix34RotateX=0 --entry DRMatrix34RotateY=0 --entry DRMatrix34RotateZ=0 --entry DRMatrix34Rotate=1 \
    --entry DRMatrix34PreRotateX=0 --entry DRMatrix34PostRotateX=0 --entry DRMatrix34PreRotateY=0 \
    --entry DRMatrix34PostRotateY=0 --entry DRMatrix34PreRotateZ=0 --entry DRMatrix34PostRotateZ=0 \
    --entry DRMatrix23Rotate=0 --entry DRMatrix23PreRotate=0 --entry DRMatrix23PostRotate=0 \
    --entry DRMatrix34RotateCos=1 \
    -o ../../../tests/asm_trig.c
# gTrig_006617d0 is a native float that sits, in the original, inside the sine table (table + 270
# entries); the asm indexes backwards from it.  Point it at the copied table instead
# (0x6617d0 = 0x661938 - 0x168).
sed -i -e 's/offset gTrig_006617d0$/offset ORIG_00661938 + 0x800 - 0x168/' ../../../tests/asm_trig.c
sed -i '1i /* Original asm of the trig functions, for math_util_tests.c. Regenerate: sh tests/regen_asm_trig.sh */\n#if defined(_M_IX86)' ../../../tests/asm_trig.c
echo '#endif' >> ../../../tests/asm_trig.c
