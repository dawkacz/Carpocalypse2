#!/bin/sh
# Regenerates asm_utility_leaves.c: the original asm of the utility.c leaves benched by test_asm_utility_leaves
# in math_util_tests.c (DRScalarToU16, CompressMatrix34, ExpandMatrix34, DRPlaneEquation, DistanceFromFace(ND),
# GetTotalTime, FindExceptionInList, MungeMetaCharacters, Colour24BitTo16Bit).
# Needs the original CARMA2_HW.EXE in the repo root (its constant tables are copied into the file) plus Python with
# pefile and capstone, and builds only in an x86 MSVC tree. Run from anywhere with Git Bash:
#   sh tests/regen_asm_utility_leaves.sh
# tests/CMakeLists.txt links the file into c2_math_util_tests (and defines C2_HAVE_ASM_UTILITY_LEAVES) only
# when it exists, so the suite still builds everywhere without it.
# MungeCommas is deliberately left out: its asm addresses the result buffer and the "%i" format by raw exe address.
set -e
cd "$(dirname "$0")/../src/original/game"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py utility.c \
    DRScalarToU16 CompressMatrix34 ExpandMatrix34 DRPlaneEquation DistanceFromFace DistanceFromFaceND \
    GetTotalTime FindExceptionInList MungeMetaCharacters Colour24BitTo16Bit \
    --exe ../../../CARMA2_HW.EXE \
    --entry DRScalarToU16=3 --entry CompressMatrix34=1 --entry ExpandMatrix34=1 --entry DRPlaneEquation=1 \
    --entry DistanceFromFace=0 --entry DistanceFromFaceND=1 --entry GetTotalTime=0 --entry FindExceptionInList=0 \
    --entry MungeMetaCharacters=1 --entry Colour24BitTo16Bit=0 \
    -o ../../../tests/asm_utility_leaves.c
sed -i '1i /* Original asm of the utility.c leaves, for math_util_tests.c. Regenerate: sh tests/regen_asm_utility_leaves.sh */\n#if defined(_M_IX86)' ../../../tests/asm_utility_leaves.c
echo '#endif' >> ../../../tests/asm_utility_leaves.c
