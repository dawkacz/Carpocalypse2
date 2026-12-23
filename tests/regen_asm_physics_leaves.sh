#!/bin/sh
# Regenerates asm_physics_leaves.c: the original asm of small physics.c routines (torque/brake on
# omega, bounds update, levelling, interpolation, joint translation and friction, 3x3 inverse, joint
# axes, constraint velocity terms, the RQ decomposition of the joint solver and its row updates,
# object-tree walkers and grouping, drag, object properties, contact correction factors, placement
# face culling, pair overlap, the scratch allocator), for the C-vs-asm benches test_asm_physics_leaves
# and test_asm_physics_solver in physics_tests.c.
# Needs Python with capstone. With the original CARMA2_HW.EXE in the repo root (and pefile) the
# ORIG_ byte copies come from it; without it they are harvested from the committed asm_*.c benches
# (asm_extract.py --orig-from-benches), which fails loudly if an address is in none of them.
# Run from anywhere: sh tests/regen_asm_physics_leaves.sh
set -e
cd "$(dirname "$0")/../src/original/game"
if [ -f ../../../CARMA2_HW.EXE ]; then
    set -- --exe ../../../CARMA2_HW.EXE
else
    set -- --orig-from-benches '../../../tests/asm_*.c'
fi
set -f
${PYTHON:-python3} ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py physics.c,utility.c,finteray.c \
    PhysicsObjectApplyTorque SignedTwiceAreaOf3DTriangle FlagsAreGo ApplyWaterOmegaBrake \
    UpdateCollisionObject LevelOutOnSurface InterpolateSingleObject FUN_004b8fe0 TranslateObject \
    FUN_004be350 AddDoubleTorqueToMatrix FUN_0049cb00 BuildUniversalJointAxes \
    FUN_004b77b0 FUN_004c5830 FUN_004c53b0 \
    FUN_004c6200 MakeObjectListDoSomething FUN_004b9650 RepositionObjectGroup FUN_004c28a0 \
    MergeBoundsIntoParent GetNewBoundingBox ProcessDrag2 DRVector3Diminish PHILGetObjectProperty \
    FUN_004c4850 FUN_004c4f40 FUN_004c5220 FUN_004bddd0 FUN_004c0430 FUN_004b73a0 \
    CullPlacementFaces TestPairOverlap GetPhysicsScratchPointer IncreasePhysicsScratchPointer \
    "$@" --thunk PhysicsError=0 \
    --thunk DRMatrix33Inverse=0 --thunk DrMatrix34ApplyLPInverse=1 \
    --thunk BoundsOverlapTest__finteray=0 --thunk TestShapeEdgeIntersection=2 \
    --entry PhysicsObjectApplyTorque=0 --entry SignedTwiceAreaOf3DTriangle=0 --entry FlagsAreGo=0 \
    --entry ApplyWaterOmegaBrake=0 --entry UpdateCollisionObject=0 --entry LevelOutOnSurface=0 \
    --entry InterpolateSingleObject=1 --entry FUN_004b8fe0=1 --entry TranslateObject=0 \
    --entry FUN_004be350=0 --entry AddDoubleTorqueToMatrix=0 --entry FUN_0049cb00=1 \
    --entry BuildUniversalJointAxes=6 --entry FUN_004b77b0=1 --entry FUN_004c5830=1 --entry FUN_004c53b0=3 \
    --entry FUN_004c6200=1 --entry MakeObjectListDoSomething=0 --entry FUN_004b9650=0 \
    --entry RepositionObjectGroup=1 --entry FUN_004c28a0=1 --entry MergeBoundsIntoParent=0 \
    --entry ProcessDrag2=3 --entry DRVector3Diminish=0 --entry PHILGetObjectProperty=0 \
    --entry FUN_004c4850=4 --entry FUN_004c4f40=3 --entry FUN_004c5220=7 --entry FUN_004bddd0=0 \
    --entry FUN_004c0430=2 --entry FUN_004b73a0=1 --entry CullPlacementFaces=1 --entry TestPairOverlap=0 \
    --entry GetPhysicsScratchPointer=0 --entry IncreasePhysicsScratchPointer=0 \
    -o ../../../tests/asm_physics_leaves.c
set +f
# The recursive routines call their own entry label (L004c18d0, L004baa00, ...); those are labels
# inside the asm, not C functions. (asm_extract.py writes CRLF.)
sed -i -e '/^void L004[0-9a-f]*(void);\r\?$/d' ../../../tests/asm_physics_leaves.c
sed -i '1i /* Original asm of small physics.c routines, for physics_tests.c. Regenerate: sh tests/regen_asm_physics_leaves.sh */\n#if defined(_M_IX86)' ../../../tests/asm_physics_leaves.c
echo '#endif' >> ../../../tests/asm_physics_leaves.c
