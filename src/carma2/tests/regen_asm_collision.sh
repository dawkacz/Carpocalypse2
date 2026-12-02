#!/bin/sh
# Regenerates asm_collision.c: the original asm of the leaf collision routines (line/sphere vs
# box/sphere/polyhedron/face, bounds transform, pick rays), for the C-vs-asm tests in
# collision_tests.c.  Needs the original CARMA2_HW.EXE in the repo root plus Python with pefile
# and capstone.  Run from anywhere with Git Bash: sh src/carma2/tests/regen_asm_collision.sh
set -e
cd "$(dirname "$0")/../common"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py finteray.c,raycast.c \
    GetNewBoundingBox PickBoundsTestRay__finteray PickBoundsTestRay__raycast StationarySphereEdgeCollide \
    FUN_0045e020 SphereFaceCollide SphereBoxIntersection LineBoxCollWithSphere LineSphereColl \
    LineSphereCollWithSphere LinePolyColl LinePolyCollWithSphere LineBoxColl FUN_0045d5e0 FUN_0045d920 \
    FUN_0045e200 FUN_0045e4e0 MultiRayCheckSingleFace \
    --closure --exe ../../../CARMA2_HW.EXE \
    --thunk PointSphereCollision=3 \
    --entry GetNewBoundingBox=1 --entry PickBoundsTestRay__finteray=5 --entry PickBoundsTestRay__raycast=5 \
    --entry StationarySphereEdgeCollide=7 --entry FUN_0045e020=6 --entry SphereFaceCollide=5 \
    --entry SphereBoxIntersection=2 --entry LineBoxCollWithSphere=4 --entry LineSphereColl=4 \
    --entry LineSphereCollWithSphere=4 --entry LinePolyColl=4 --entry LinePolyCollWithSphere=4 \
    --entry LineBoxColl=3 --entry FUN_0045d5e0=4 --entry FUN_0045d920=8 --entry FUN_0045e200=5 \
    --entry FUN_0045e4e0=5 --entry MultiRayCheckSingleFace=4 \
    -o ../tests/asm_collision.c
sed -i '1i /* Original asm of the leaf collision routines, for collision_tests.c. Regenerate: sh src/carma2/tests/regen_asm_collision.sh */\n#if defined(_M_IX86)' ../tests/asm_collision.c
echo '#endif' >> ../tests/asm_collision.c
