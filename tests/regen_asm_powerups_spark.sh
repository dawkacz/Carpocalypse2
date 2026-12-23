#!/bin/sh
# Regenerates asm_powerups_spark.c: the original asm of small powerups.c / spark.c routines
# (repulse-ray links, respawn queue, APO potential, replay splashes, smoke-column placement, matrix
# velocity extraction, axis-angle rotation, ...), for the C-vs-asm bench test_asm_powerups_spark
# in powerup_spark_tests.c. The callees that only exist as C (EarnCredits, GetTotalTime,
# PercentageChance, IRandomBetween, FastScalarSinAngle/CosAngle) are reached through generated
# fastcall->cdecl bridges (--thunk); the BRender calls bind to the BRender library directly.
# Needs Python with pefile and capstone. The original CARMA2_HW.EXE in the repo root is passed
# to the extractor when present (it resolves operands that point at original data addresses);
# none of these functions needed it at the time of writing, so the script also works without it.
# Run from anywhere with Git Bash: sh tests/regen_asm_powerups_spark.sh
set -e
cd "$(dirname "$0")/../src/original/game"
EXE=../../../CARMA2_HW.EXE
if [ -f "$EXE" ]; then EXE_ARGS="--exe $EXE"; else EXE_ARGS=""; fi
python3 ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py powerups.c,spark.c \
    MayQueuePowerupRespawn RemoveRepulseLinksForCar AddRepulseLink GainAPOPotential \
    IsOnNonCarHalf SetMaterialPrelitCB RecordReplaySplash GetVelocitiesFromMatrices \
    DrMatrix34Rotate AdjustSmokeColumn DoSmokeColumn \
    $EXE_ARGS \
    --thunk EarnCredits=0 --thunk GetTotalTime=0 --thunk PercentageChance=0 --thunk IRandomBetween=0 \
    --thunk FastScalarSinAngle=0 --thunk FastScalarCosAngle=0 \
    --entry MayQueuePowerupRespawn=0 --entry RemoveRepulseLinksForCar=0 --entry AddRepulseLink=5 \
    --entry GainAPOPotential=0 --entry IsOnNonCarHalf=0 --entry SetMaterialPrelitCB=0 \
    --entry RecordReplaySplash=3 --entry GetVelocitiesFromMatrices=3 --entry DrMatrix34Rotate=1 \
    --entry AdjustSmokeColumn=2 --entry DoSmokeColumn=1 \
    -o ../../../tests/asm_powerups_spark.c
# Loop bounds: the original compares against the address of the global that happens to follow each array in
# its image (gMutant_tail_first_collision_info after gRespawn_powerups, gRace_powerup_respawn_bools after
# gRepulse_links, gDust_rotate after gReplay_splashes). Those names are not adjacent in our link, so
# replace the end markers by the real array ends (12 * 100, 0x28 * 6 and 0x30 * 10 bytes on x86).
sed -i \
    -e 's/cmp eax, offset gMutant_tail_first_collision_info/cmp eax, offset gRespawn_powerups + 0x4b0/' \
    -e 's/cmp esi, offset gRace_powerup_respawn_bools/cmp esi, offset gRepulse_links + 0xf0/' \
    -e 's/cmp eax, offset gDust_rotate/cmp eax, offset gReplay_splashes + 0x1e0/' \
    -e '/^extern char gMutant_tail_first_collision_info\[\];\r\?$/d' \
    -e '/^extern char gDust_rotate\[\];\r\?$/d' \
    ../../../tests/asm_powerups_spark.c
sed -i '1i /* Original asm of small powerups.c / spark.c routines, for powerup_spark_tests.c. Regenerate: sh tests/regen_asm_powerups_spark.sh */\n#if defined(_M_IX86)' ../../../tests/asm_powerups_spark.c
echo '#endif' >> ../../../tests/asm_powerups_spark.c
