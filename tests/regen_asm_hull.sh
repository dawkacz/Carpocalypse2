#!/bin/sh
# Regenerates asm_hull.c: the original asm of the convex-hull builders that turn model vertices into
# polyhedron collision shapes (ConvexHull3D and the helpers it pulls in, vertex reduction, model to
# hull), for the C-vs-asm bench test_asm_hull in collision_tests.c.  Needs the original
# CARMA2_HW.EXE in the repo root plus Python with pefile and capstone.
# Run from anywhere with Git Bash: sh tests/regen_asm_hull.sh
set -e
cd "$(dirname "$0")/../src/original/game"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py physics.c \
    ConvexHull3D FUN_00422030 FUN_00422400 FUN_004222c0 \
    --closure --exe ../../../CARMA2_HW.EXE \
    --thunk Collinear=1 \
    --entry ConvexHull3D=0 --entry FUN_00422030=1 --entry FUN_00422400=2 --entry FUN_004222c0=3 \
    --entry ProcessTetrahedronPolyhedronCollisionShape=0 --entry PolyhedronCollisionShape_AddPoint=2 \
    --entry AddPolyhedronCollisionShapePlanes=0 \
    -o ../../../tests/asm_hull.c
# CompareAngle is handed to the CRT qsort as a plain cdecl callback: the native C one is right.
sed -i '1i /* Original asm of the convex-hull builders, for collision_tests.c. Regenerate: sh tests/regen_asm_hull.sh */\n#if defined(_M_IX86)' ../../../tests/asm_hull.c
echo '#endif' >> ../../../tests/asm_hull.c
