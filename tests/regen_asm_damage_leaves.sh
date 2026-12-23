#!/bin/sh
# Regenerates asm_damage_leaves.c: the original asm of small car.c / crush.c / crush1.c / flap.c / smashing.c
# routines, for damage_tests.c (damage_leaf_benches.inc).
# Run from anywhere with Git Bash: sh tests/regen_asm_damage_leaves.sh
#
# The matching-only constants the asm reads (gMatchDouble_*, gMatchFloat_*) are not in the game's C: their
# bytes are copied from game/matching_globals.c (a byte-exact image of the original) into the generated file.
#
# DoFragMovement is only the shared tail of FUN_004eff30 (it cannot be entered on its own), so it is
# extracted for FUN_004eff30's jumps but benched through FUN_004eff30.
set -e
cd "$(dirname "$0")/../src/original/game"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py crush.c,flap.c,crush1.c,car.c,smashing.c \
    ControlCar1 ControlCar2 ControlCar3 ControlCar4 ControlCar5 CalcEngineForce \
    GetCarOverallBoundsMinY SetCarSuspGiveAndHeight CalcGraphicalWheelStuff \
    FindNearestVertex FUN_004f3740 GetAverageCrushLevel SoftnessOfNearestPointCB RemoveCarFromCrushLists \
    QuantizeWithinBounds ARApplyFlap FUN_00433b90 ComputeSplitEdgeIntersections \
    DoFragMovement MungeSmashEdgeTriggers FUN_004eff30 \
    --entry ControlCar1=1 --entry ControlCar2=1 --entry ControlCar3=1 --entry ControlCar4=1 --entry ControlCar5=1 \
    --entry CalcEngineForce=1 --entry GetCarOverallBoundsMinY=0 --entry SetCarSuspGiveAndHeight=5 --entry CalcGraphicalWheelStuff=0 \
    --entry FindNearestVertex=0 --entry FUN_004f3740=2 --entry GetAverageCrushLevel=0 \
    --entry SoftnessOfNearestPointCB=1 --entry RemoveCarFromCrushLists=0 \
    --entry QuantizeWithinBounds=3 --entry ARApplyFlap=0 --entry FUN_00433b90=0 \
    --entry ComputeSplitEdgeIntersections=4 --entry MungeSmashEdgeTriggers=0 --entry FUN_004eff30=1:callee \
    -o ../../../tests/asm_damage_leaves.c
# The extractor writes CRLF; keep the repository's LF.
sed -i 's/\r$//' ../../../tests/asm_damage_leaves.c
# Replace the "extern char gMatch...[]" declarations by the original's bytes (game/matching_globals.c).
python - ../../../tests/asm_damage_leaves.c matching_globals.c <<'PY'
import re, sys
asm_path, globals_path = sys.argv[1], sys.argv[2]
blobs = dict((m.group(1), m.group(0)) for m in re.finditer(
    r'const unsigned char (gMatch\w+)\[\d+\] = \{[^}]*\};', open(globals_path).read()))
def define(m):
    return blobs[m.group(1)]
text = re.sub(r'^extern char (gMatch\w+)\[\];', define, open(asm_path).read(), flags=re.M)
open(asm_path, 'w', newline='\n').write(text)
PY
# FUN_00433b90 stores the original address of JitModelUpdate (0x431590) as a plain number in
# model->custom: store the native one, like the C does. The jmp to PipeSingleGraphicalWheelStuff
# (CalcGraphicalWheelStuff's tail call) is not thunked by the extractor, so declare it too. The original
# passes the car in ecx; the native function is cdecl, so the tail jump becomes a bridged call.
# FUN_004eff30 falls through into DoFragMovement in the original; the linker may place it elsewhere.
sed -i -e 's/\], 0x431590$/], offset JitModelUpdate/' \
       -e '/^ *L004f00c8:$/{n;s/^\( *\)fstp st(0)$/&\n\1jmp ASM_DoFragMovement/;}' \
       -e 's/^\( *\)jmp PipeSingleGraphicalWheelStuff$/\1push ecx\n\1call PipeSingleGraphicalWheelStuff\n\1add esp, 4\n\1ret/' \
       -e 's/^void ASM_ControlCar1(void);/void JitModelUpdate(void);\nvoid PipeSingleGraphicalWheelStuff(void);\nvoid ASM_ControlCar1(void);/' \
       ../../../tests/asm_damage_leaves.c
sed -i '1i /* Original asm of small car/crush/flap/smashing routines, for damage_tests.c. Regenerate: sh tests/regen_asm_damage_leaves.sh */\n#if defined(_M_IX86)' ../../../tests/asm_damage_leaves.c
echo '#endif' >> ../../../tests/asm_damage_leaves.c
