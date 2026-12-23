#!/bin/sh
# Regenerates asm_collision.c: the original asm of the leaf collision routines (line/sphere vs
# box/sphere/polyhedron/face, bounds transform, pick rays) and of the contact builders above them
# (contact insertion, face-list ray casts, edge/edge and point/edge vs car-box-face contacts, car box
# face culling, bounds fill), for the C-vs-asm tests in collision_tests.c.
# Needs Python with capstone (and pefile with the exe). With the original CARMA2_HW.EXE in the repo
# root its bytes are used; without it the original constants come from the ORIG_ windows already
# embedded in the committed asm_*.c benches (asm_extract.py --orig-from-benches), and the extractor
# fails if a routine reads original data outside them.
# Run from anywhere with Git Bash or a POSIX sh: sh tests/regen_asm_collision.sh
set -e
cd "$(dirname "$0")/../src/original/game"
PYTHON=${PYTHON:-python}
command -v "$PYTHON" >/dev/null 2>&1 || PYTHON=python3
if [ -f ../../../CARMA2_HW.EXE ]; then
    ORIG="--exe ../../../CARMA2_HW.EXE"
else
    ORIG="--orig-from-benches ../../../tests/asm_*.c"
fi
# $ORIG is two words on purpose; the glob is expanded by the extractor, not the shell
set -f
# shellcheck disable=SC2086
"$PYTHON" ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py finteray.c,raycast.c \
    GetNewBoundingBox PickBoundsTestRay__finteray PickBoundsTestRay__raycast StationarySphereEdgeCollide \
    FUN_0045e020 SphereFaceCollide SphereBoxIntersection LineBoxCollWithSphere LineSphereColl \
    LineSphereCollWithSphere LinePolyColl LinePolyCollWithSphere LineBoxColl FUN_0045d5e0 FUN_0045d920 \
    FUN_0045e200 FUN_0045e4e0 MultiRayCheckSingleFace \
    FUN_00422fe0 FUN_004226d0 FUN_004227a0 FillInBounds FUN_00425630 FUN_00423320 FUN_00423ce0 \
    FUN_00423ed0 FUN_004236a0 FUN_00424990 FUN_0041e3f0 \
    --closure $ORIG \
    --thunk PointSphereCollision=3 --thunk RayCastThruFaceList=5 --thunk RayCastInBox=3 \
    --entry GetNewBoundingBox=1 --entry PickBoundsTestRay__finteray=5 --entry PickBoundsTestRay__raycast=5 \
    --entry StationarySphereEdgeCollide=7 --entry FUN_0045e020=6 --entry SphereFaceCollide=5 \
    --entry SphereBoxIntersection=2 --entry LineBoxCollWithSphere=4 --entry LineSphereColl=4 \
    --entry LineSphereCollWithSphere=4 --entry LinePolyColl=4 --entry LinePolyCollWithSphere=4 \
    --entry LineBoxColl=3 --entry FUN_0045d5e0=4 --entry FUN_0045d920=8 --entry FUN_0045e200=5 \
    --entry FUN_0045e4e0=5 --entry MultiRayCheckSingleFace=4 \
    --entry FUN_00422fe0=8 --entry FUN_004226d0=5 --entry FUN_004227a0=5 --entry FillInBounds=0 \
    --entry FUN_00425630=10 --entry FUN_00423320=1 --entry FUN_00423ce0=7 --entry FUN_00423ed0=5 \
    --entry FUN_004236a0=6 --entry FUN_00424990=8 --entry FUN_0041e3f0=3 \
    -o ../../../tests/asm_collision.c
set +f
sed -i '1i /* Original asm of the leaf collision routines, for collision_tests.c. Regenerate: sh tests/regen_asm_collision.sh */\n#if defined(_M_IX86)' ../../../tests/asm_collision.c
echo '#endif' >> ../../../tests/asm_collision.c
