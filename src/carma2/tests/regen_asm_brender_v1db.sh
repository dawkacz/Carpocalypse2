#!/bin/sh
# Regenerates asm_brender_v1db.c: the original asm of the BRender v1db, pixelmap, and fw leaves
# benched by brender_v1db_tests.c.
# Needs Python with capstone (and pefile with the exe). With the original CARMA2_HW.EXE in the repo
# root its bytes are used; without it the original constants come from the ORIG_ windows already
# embedded in the committed asm_*.c benches (asm_extract.py --orig-from-benches).
# Run from anywhere with Git Bash or a POSIX sh: sh src/carma2/tests/regen_asm_brender_v1db.sh
#
# The functions are called from brender_v1db_tests.c through their own cdecl / stdcall prototypes
# (ASM_<name>), not through --entry thunks: those assume a callee that pops its stack arguments.
set -e
cd "$(dirname "$0")/../../brender/core"
PYTHON=${PYTHON:-python}
command -v "$PYTHON" >/dev/null 2>&1 || PYTHON=python3
OUT=../../carma2/tests/asm_brender_v1db.c
if [ -f ../../../CARMA2_HW.EXE ]; then
    ORIG="--exe ../../../CARMA2_HW.EXE"
else
    # asm_pedestrn.c is left out: it was regenerated from a harvest, and the zero bytes it holds where
    # that harvest had no data contradict the real bytes in asm_hull.c / asm_trig.c (0x589140).
    ORIG="--orig-from-benches ../../carma2/tests/asm_[!p]*.c"
fi
# $ORIG is two words on purpose; the glob is expanded by the extractor, not the shell
set -f
# shellcheck disable=SC2086
"$PYTHON" ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py \
    v1db/actsupt.c,v1db/custsupt.c,v1db/modrend.c,v1db/modsupt.c,v1db/otable.c,v1db/prepmap.c,v1db/prepmatl.c,v1db/prepmesh.c,v1db/regsupt.c,v1db/render.c,pixelmap/genclip.c,pixelmap/pmmem.c,pixelmap/pmmemops.c,fw/assocarr.c,fw/brlists.c,fw/bswap.c,fw/register.c,fw/resource.c \
    BrActorSearchMany Matrix4PerspectiveNew CameraToScreenMatrix4 ActorToBounds \
    BrOriginToScreenXYZO BrPointToScreenXYZO BrPointToScreenXYZOMany BrZsScreenZToDepth BrScreenZToCamera BrScreenXYZToCamera \
    makeMeshFromBounds \
    BrModelApplyMap BrModelFitMap \
    BrZsPrimitiveBucketSelect SetOrderTableBounds \
    BrMapUpdate BrBufferUpdate \
    BrMaterialUpdate \
    Smoothing SmoothingCreased CopyVertex CopyFace IsMaterialTransparent RegenerateFaceNormals RegenerateVertexNormals BrModelUpdate \
    BrModelAddMany BrModelRemoveMany \
    BrDbModelRender sceneRenderAdd \
    PixelmapLineClip _M_br_device_pixelmap_mem_line \
    pm_mem_copy_bits pm_mem_set_colour pm_mem_read_colour \
    BrAssociativeArraySetEntry BrAssociativeArrayRemoveEntry \
    BrInsert BrSimpleAddHead BrSimpleInsert \
    BrSwapBlock \
    BrRegistryAddMany \
    BrResSize ResSizeTotal BrResChildEnum BrResClassIdentifier \
    $ORIG -o "$OUT"

"$PYTHON" - "$OUT" <<'EOF'
import re, sys
path = sys.argv[1]
src = open(path, encoding="latin-1", newline="").read()

# BrModelFitMap indexes axis_vectors[6] at 0x663348 (only the first 3 floats are in matching_globals.c;
# harvested ORIG_ windows lack the rest of the 6-vector table). Point it at a complete local copy.
for addr in ("00663348", "0066334c", "00663350"):
    src = re.sub(rf"/\* original bytes 0x{addr} [^\n]*\n[^\n]*ORIG_{addr}\[[^\n]*\n", "", src)
src = src.replace("ORIG_00663348 + 0x800", "gAsmAxisVectors")
src = src.replace("ORIG_0066334c + 0x800", "gAsmAxisVectors + 4")
src = src.replace("ORIG_00663350 + 0x800", "gAsmAxisVectors + 8")

# gFloat_0058b7a0 (1.0f / 255.0f) in prepmatl.c is only defined under CARPOCALYPSE2_MATCHING.
src = src.replace("extern char gFloat_0058b7a0[];\r\n", "")
src = src.replace("extern char gFloat_0058b7a0[];\n", "")
src = src.replace("gFloat_0058b7a0", "gAsmInv255")

# BrModelUpdate embeds raw exe addresses for PrepareGroups's qsort comparators and smoothing callbacks.
src = src.replace("mov dword ptr [esp + 0x20], 0x5209f0", "mov dword ptr [esp + 0x20], offset TVCompare_MVN")
src = src.replace("mov dword ptr [esp + 0x20], 0x5208e0", "mov dword ptr [esp + 0x20], offset TVCompare_MXYZUVN")
src = src.replace("mov dword ptr [esp + 0x18], 0x520b50", "mov dword ptr [esp + 0x18], offset ASM_SmoothingCreased")
src = src.replace("mov dword ptr [esp + 0x18], 0x520a90", "mov dword ptr [esp + 0x18], offset ASM_Smoothing")
src = src.replace("call InsertOrderTableList", "call ASM_Bridge_InsertOrderTableList")
src = src.replace("call prepareEdges", "call ASM_Bridge_prepareEdges")
src = src.replace("call actorRender", "call ASM_Bridge_actorRender")
src = src.replace("call BrRegistryAdd", "call ASM_Bridge_BrRegistryAdd")
src = src.replace("call BrRegistryRemove", "call ASM_Bridge_BrRegistryRemove")
src = src.replace("call BrModelClear", "call ASM_Bridge_BrModelClear")
src = src.replace("call BrQsort", "call ASM_Bridge_BrQsort")

# Declare the C qsort comparators and insert local data constants before ASM_BrActorSearchMany.
extra_decls = (
    "extern char bounds_vertices[];\r\n"
    "extern char compareModel[];\r\n"
    "extern char RenderStyleCalls[];\r\n"
    "extern char _CombineTransforms[];\r\n"
    "extern char fw[];\r\n"
    "extern void __stdcall ASM_Bridge_InsertOrderTableList(void*);\r\n"
    "extern void __stdcall ASM_Bridge_prepareEdges(void*, void*);\r\n"
    "extern void __stdcall ASM_Bridge_actorRender(void*, void*, void*, void*, unsigned char, unsigned short);\r\n"
    "extern void* __stdcall ASM_Bridge_BrRegistryAdd(void*, void*);\r\n"
    "extern void* __stdcall ASM_Bridge_BrRegistryRemove(void*, void*);\r\n"
    "extern void __stdcall ASM_Bridge_BrModelClear(void*);\r\n"
    "extern void ASM_Bridge_BrQsort(void);\r\n"
    "const float gAsmAxisVectors[18] = {\r\n"
    "    1.f, 0.f, 0.f,  0.f, 1.f, 0.f,  0.f, 0.f, 1.f,\r\n"
    "    -1.f, 0.f, 0.f, 0.f, -1.f, 0.f, 0.f, 0.f, -1.f\r\n"
    "};\r\n"
    "const float gAsmInv255 = 0.003921568859368563f;\r\n"
    "int TVCompare_MVN(const void* p1, const void* p2);\r\n"
    "int TVCompare_MXYZUVN(const void* p1, const void* p2);\r\n"
    "void ASM_Smoothing(void);\r\n"
    "void ASM_SmoothingCreased(void);\r\n"
)
src = src.replace("\r\n__declspec(naked) void ASM_BrActorSearchMany", "\r\n" + extra_decls + "__declspec(naked) void ASM_BrActorSearchMany", 1)

# v1db is data that the asm also takes the `offset` of, so the extractor declares it as a function; VS
# 2019 / 2022 x86 then crashes (C1001) on `mov cx, word ptr [v1db+0x94]`.
src = src.replace("void v1db(void);", "extern char v1db[];")
# _M_br_device_pixelmap_mem_line reads pmTypeInfo (the pixel-type table) as data, which the extractor
# does not declare; it is the C table, so the asm and C sides read the same pixel sizes.
src = src.replace("extern char v1db[];", "extern char v1db[];\r\nextern char pmTypeInfo[];", 1)

# Keep the jump-table relocator's name unique across suites.
src = src.replace("ASM_RelocateJumpTables", "ASM_BrV1dbRelocateJumpTables")

src = ("/* Original asm of the BRender v1db/pixelmap/fw leaves, for brender_v1db_tests.c. Regenerate: "
       "sh src/carma2/tests/regen_asm_brender_v1db.sh */\r\n#if defined(_M_IX86)\r\n" + src + "#endif\r\n")
open(path, "w", encoding="latin-1", newline="").write(src)
EOF
