#!/bin/sh
# Regenerates asm_damage.c: the original asm of the car-damage functions, for damage_tests.c.
# Run from anywhere with Git Bash: sh tests/regen_asm_damage.sh
set -e
cd "$(dirname "$0")/../src/original/game"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py crush.c,flap.c,crush1.c,car.c \
    MungeDetachLists DoDetaching DamageCarInDirection CrushCar CrushCarActorCbfn \
    FUN_00432b80 FUN_004321d0 FUN_004ee290 DistSq PointEdgeDistSq PointRectDistSq PointTriangleDistSq OutsideEdgeLine \
    FlapBit DoFlapping DoFullyDetaching FullyDetachSnappedBits BitObjectIsSufficientlyOutsideCarObjectToDetach DoBending \
    FUN_0041deb0 FUN_0042d400 FUN_00434f60 FUN_00435110 FUN_00435550 \
    FUN_0042e2e0 SplitPolyhedronByPlane FUN_004f39a0 FUN_004f4c70 \
    --entry MungeDetachLists=0 --entry DoDetaching=0 --entry DamageCarInDirection=2 --entry CrushCar=1 \
    --entry CrushCarActorCbfn=1 --entry FUN_004ee290=8 --entry FUN_004321d0=4 --entry FUN_00432b80=9 \
    --entry FlapBit=1 --entry DoFlapping=0 --entry DoFullyDetaching=0 --entry FullyDetachSnappedBits=1 \
    --entry BitObjectIsSufficientlyOutsideCarObjectToDetach=0 --entry DoBending=0 \
    --entry FUN_0041deb0=5 --entry FUN_0042d400=3 --entry FUN_00434f60=0 --entry FUN_00435110=0 --entry FUN_00435550=6 \
    --entry FUN_0042e2e0=1 --entry FUN_004f39a0=6 --entry FUN_004f4c70=2 --thunk FUN_004f0d50=4 \
    --thunk DRActorEnumRecurse=1 --thunk FUN_0042f5d0=3 --thunk FUN_0042f170=1 --thunk CloseDownPowerUpsForCar=0 \
    --thunk FUN_004f5a60=0 --thunk FUN_004c86b0=0 --thunk PHILSendDetachBit=0 --thunk DRBoundsCopy=0 \
    --thunk UpdateCollisionObject=0 --thunk GetCarOverallBoundsMinY=0 --thunk PHILRemoveFromParentChain=0 \
    --thunk PHILDetachObjectState=0 --thunk PhysicsAddObject=0 --thunk PHILQueueDetachBit=2 --thunk KnackerThisCar=0 \
    --thunk ApplyRandomDamageToCar=1 --thunk FUN_004c86f0=1 --thunk ComputeSplitEdgeIntersections=4 \
    --thunk FillInShape=0 --thunk FUN_004f36c0=1 \
    --thunk DoDamage=1 --thunk PercentageChance=0 --thunk DRActorEnumRecurseWithSnart=2 \
    --thunk ARStartPipingSession=0 --thunk AREndPipingSession=0 \
    --thunk CrushShapeBendFactor=2 --thunk CrushShapeFindAxis=0 --thunk CrushShapeFinishVertex=1 \
    --thunk CrushShapeMorphVertex=5 --thunk DRVector3TestForNan=0 --thunk PDEnterDebugger=0 \
    --thunk DrMatrix34ApplyLPInverse=1 --thunk TooFarToCrush=2 --thunk FUN_004ee250=7 \
    --thunk SetBitForDetachment=2 --thunk FUN_004c6e40=1 --thunk PipeSingleFlap=0 \
    --thunk DetachBit=1 --thunk SemiDetachBit=6 --thunk SendDetachBit=0 --thunk SendSemiDetachBit=2 \
    --thunk AddFlapToPipingSession=0 --thunk StopFlapping=0 --thunk PipeSingleDSModel=0 \
    --thunk FullyDetachBit=0 --thunk SendFullyDetachBit=0 --thunk PDGetTotalTime=0 \
    --thunk ScaleCollisionImpulses=4 --thunk BendCar=5 --thunk DRS3StartSound3D=6 --thunk IRandomBetween=0 \
    --thunk SetCrush=5 --thunk TwoCarsHitEachOther=0 --thunk DoPratcamHit=0 --thunk PipeSingleCarIncident=1 \
    --thunk CarInContactWithFox=0 --thunk NetPlayerFromCar=0 --thunk DRActorEnumRecurseWithTranslation=2 \
    --raw 0x58fbcc=gTest_nan_text \
    -o ../../../tests/asm_damage.c
# Callbacks handed to the native enumerator are called as native (cdecl) functions: keep the C ones
# there (CrushCarActorCbfn and FlapBit are tested on their own).
# SRandomBetween takes only floats, so the original pushes them and expects the callee to pop them:
# FCF_SRandomBetween (damage_tests.c) adapts that to the native cdecl one.
# PipeSingleLocalCarIncident, FRandomBetween and NewScreenWobble are __stdcall in the original and cdecl
# natively: the FCS_ bridges (damage_tests.c) pop their arguments.
# FUN_004f39a0 ends its corner copy at gMatchData_006b78d0, the matching-only symbol right after
# gMatrix34_006b78a0: point it at the end of the native matrix.
# FUN_00432b80 stores the original address of JitModelUpdate (0x431590) as a plain number in
# model->custom: store the native one, like the C does.
sed -i -e 's/push offset ASM_CrushCarActorCbfn/push offset CrushCarActorCbfn/' \
       -e 's/push offset ASM_FlapBit/push offset FlapBit/' \
       -e 's/call SRandomBetween/call FCF_SRandomBetween/' \
       -e 's/call PipeSingleLocalCarIncident/call FCS_PipeSingleLocalCarIncident/' \
       -e 's/call FRandomBetween/call FCS_FRandomBetween/' \
       -e 's/call NewScreenWobble/call FCS_NewScreenWobble/' \
       -e 's/\], 0x431590$/], offset JitModelUpdate/' \
       -e 's/cmp eax, offset gMatchData_006b78d0/cmp eax, offset gMatrix34_006b78a0 + 0x30/' \
       -e 's/^void ASM_MungeDetachLists(void);/void CrushCarActorCbfn(void); void FlapBit(void); void FCF_SRandomBetween(void); void FCS_PipeSingleLocalCarIncident(void); void FCS_FRandomBetween(void); void FCS_NewScreenWobble(void); void JitModelUpdate(void); extern char last_flap_bits[];\nvoid ASM_MungeDetachLists(void);/' \
       ../../../tests/asm_damage.c
sed -i '1i /* Original asm of the car-damage functions, for damage_tests.c. Regenerate: sh tests/regen_asm_damage.sh */\n#if defined(_M_IX86)' ../../../tests/asm_damage.c
echo '#endif' >> ../../../tests/asm_damage.c
