#!/bin/sh
# Regenerates asm_ai_leaves.c: the original asm of the opponent-AI path helpers (opponent.c,
# oppoproc.c) and the drone path helpers (drone.c), for the C-vs-asm bench test_asm_ai_leaves in
# ai_tests.c. The callees that only exist as C (route/section accessors, IRandomBetween,
# PDEnterDebugger) are reached through generated fastcall->cdecl bridges (--thunk), so both
# sides run the very same code for them.
# Needs Python with pefile and capstone. The original CARMA2_HW.EXE in the repo root is passed
# to the extractor when present (it resolves operands that point at original data addresses);
# none of these functions needed it at the time of writing, so the script also works without it.
# Run from anywhere with Git Bash: sh tests/regen_asm_ai_leaves.sh
set -e
cd "$(dirname "$0")/../src/original/game"
EXE=../../../CARMA2_HW.EXE
if [ -f "$EXE" ]; then EXE_ARGS="--exe $EXE"; else EXE_ARGS=""; fi
python3 ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py opponent.c,oppoproc.c,drone.c \
    CalcNegativeXVector GetOpponentsSectionStartNodePoint GetOpponentsSectionFinishNodePoint \
    GetOpponentsSectionStartNode TopUpRandomRoute SetMaxSpeedFromSOCs GetStraight CalcCorners \
    CalcSOCs FindNearestGeneralSection CalcRenderBoundsCentre PreprocessDronePaths \
    MakeAISimpleEditSectionHere InitDroneSpec AdvanceDroneSection \
    $EXE_ARGS \
    --thunk GetOpponentsNextSection=0 --thunk GetOpponentsSectionWidth=0 \
    --thunk GetOpponentsSectionMaxSpeed=1 --thunk IRandomBetween=0 --thunk PDEnterDebugger=0 \
    --entry CalcNegativeXVector=2 --entry GetOpponentsSectionStartNodePoint=0 \
    --entry GetOpponentsSectionFinishNodePoint=0 --entry GetOpponentsSectionStartNode=0 \
    --entry TopUpRandomRoute=0 --entry SetMaxSpeedFromSOCs=5 --entry GetStraight=3 \
    --entry CalcCorners=3 --entry CalcSOCs=4 --entry FindNearestGeneralSection=3 \
    --entry CalcRenderBoundsCentre=0 --entry PreprocessDronePaths=0 \
    --entry MakeAISimpleEditSectionHere=5 --entry InitDroneSpec=0 --entry AdvanceDroneSection=0 \
    -o ../../../tests/asm_ai_leaves.c
sed -i '1i /* Original asm of opponent-AI and drone path helpers, for ai_tests.c. Regenerate: sh tests/regen_asm_ai_leaves.sh */\n#if defined(_M_IX86)' ../../../tests/asm_ai_leaves.c
# opponent.c defines this constant as a C object that the original asm reads by name.
sed -i '/^extern char gCamera_to_world\[\];/i extern const double DAT_0058a4a0;' ../../../tests/asm_ai_leaves.c
echo '#endif' >> ../../../tests/asm_ai_leaves.c
