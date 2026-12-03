#!/bin/sh
# Regenerates asm_net_leaves.c: the original asm of the network.c leaves benched by test_asm_net_leaves in
# element_tests.c (NetGetContentsSize with its jump table, SortNetScoresAscending/Descending).
# Needs the original CARMA2_HW.EXE in the repo root plus Python with pefile and capstone, and builds only in an x86
# MSVC tree. Run from anywhere with Git Bash:  sh src/carma2/tests/regen_asm_net_leaves.sh
# platform/CMakeLists.txt links the file into c2_element_tests (and defines C2_HAVE_ASM_NET_LEAVES) only when it
# exists. The two comparators are cdecl: two dummy register args, then the two stack pointers.
set -e
cd "$(dirname "$0")/../common"
python ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py network.c \
    NetGetContentsSize SortNetScoresAscending SortNetScoresDescending \
    --exe ../../../CARMA2_HW.EXE \
    --entry NetGetContentsSize=0 --entry SortNetScoresAscending=2 --entry SortNetScoresDescending=2 \
    -o ../tests/asm_net_leaves.c
sed -i '1i /* Original asm of the network.c leaves, for element_tests.c. Regenerate: sh src/carma2/tests/regen_asm_net_leaves.sh */\n#if defined(_M_IX86)' ../tests/asm_net_leaves.c
echo '#endif' >> ../tests/asm_net_leaves.c
