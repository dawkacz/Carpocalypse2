#!/bin/sh
# Regenerates asm_pedestrn.c: the original asm of the pedestrian routines of pedestrn.c, for the
# C-vs-asm tests in pedestrn_tests.c.  Needs the original CARMA2_HW.EXE in the repo root plus Python
# with pefile and capstone.  Run from anywhere with Git Bash: sh tests/regen_asm_pedestrn.sh
set -e
cd "$(dirname "$0")/../src/original/game"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py pedestrn.c \
    GetCharacterMoveIdPlusOne DropPointOntoPlane OrientationChanged SetCharacterBoneModel MakeRotationMatrix \
    OrthogonalVector DRVector3SafeCross AssertRootObjectsMatrix ScaleModel ScaleModelXYZ \
    ScalePedPersonality SetBoner SetCharacterBonePositions MorphCharacterBonePositions \
    SetCharacterDirection SetCharacterDirectionAR \
    --closure --exe ../../../CARMA2_HW.EXE \
    --thunk GetRootObject=0 --thunk FUN_004d6c10=3 --thunk ARGetReplayRate=0 \
    --thunk DRMatrix34RotateCos=1 --thunk PipeSinglePedDir=0 \
    --entry GetCharacterMoveIdPlusOne=0 --entry DropPointOntoPlane=1 --entry OrientationChanged=1 \
    --entry SetCharacterBoneModel=2 --entry MakeRotationMatrix=2 --entry OrthogonalVector=1 \
    --entry DRVector3SafeCross=1 --entry AssertRootObjectsMatrix=0 --entry ScaleModel=1 \
    --entry ScaleModelXYZ=3 --entry ScalePedPersonality=2 --entry SetBoner=7 \
    --entry SetCharacterBonePositions=1 --entry MorphCharacterBonePositions=0 \
    --entry SetCharacterDirection=1 --entry SetCharacterDirectionAR=1 \
    -o ../../../tests/asm_pedestrn.c
sed -i 's/\r$//' ../../../tests/asm_pedestrn.c
sed -i '1i /* Original asm of the pedestrian routines, for pedestrn_tests.c. Regenerate: sh tests/regen_asm_pedestrn.sh */\n#if defined(_M_IX86)' ../../../tests/asm_pedestrn.c
echo '#endif' >> ../../../tests/asm_pedestrn.c
