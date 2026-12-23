#!/bin/sh
# Regenerates asm_net_leaves.c: the original asm of the network.c leaves benched by test_asm_net_leaves in
# net_tests.c (NetGetContentsSize with its jump table, SortNetScoresAscending/Descending).
# Needs the original CARMA2_HW.EXE in the repo root plus Python with pefile and capstone, and builds only in an x86
# MSVC tree. Run from anywhere with Git Bash:  sh tests/regen_asm_net_leaves.sh
# tests/CMakeLists.txt links the file into c2_net_tests (and defines C2_HAVE_ASM_NET_LEAVES) only when it
# exists. The two comparators are cdecl: two dummy register args, then the two stack pointers.
set -e
cd "$(dirname "$0")/../src/original/game"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py network.c \
    NetGetContentsSize SortNetScoresAscending SortNetScoresDescending \
    --exe ../../../CARMA2_HW.EXE \
    --entry NetGetContentsSize=0 --entry SortNetScoresAscending=2 --entry SortNetScoresDescending=2 \
    -o ../../../tests/asm_net_leaves.c
sed -i '1i /* Original asm of the network.c leaves, for net_tests.c. Regenerate: sh tests/regen_asm_net_leaves.sh */\n#if defined(_M_IX86)' ../../../tests/asm_net_leaves.c
echo '#endif' >> ../../../tests/asm_net_leaves.c
