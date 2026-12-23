#!/bin/sh
# Regenerates asm_loading_leaves.c: the original asm of the pack-file, text-reader and save-game leaves benched
# by loading_tests.c (packfile.c, the DRf* stdio wrappers and GetFiveScalars in loading.c, ReadF32 /
# GetALineWithNoPossibleService / EncodeFile in loading1.c, MakeSavedGame, ZlibFsAdvance and FUN_004b4070).
# Needs Python 3 with capstone (and pefile when the exe is used). With the original CARMA2_HW.EXE in the repo root
# its bytes are used; without it the few original constants come from the ORIG_ windows already embedded in the
# committed asm_*.c benches and matching_globals.c (asm_extract.py --orig-from-benches).
# Run from anywhere with Git Bash or a POSIX sh: sh tests/regen_asm_loading_leaves.sh
#
# Post-processing (below):
#   - The asm walks the pack tables by their ORIGINAL layout: gTwatVfsMountPoints (5 x 0x108) is followed by
#     gDisableTiffConversionStack (2 ints), gTwatVfsFiles (51 x 0x10) and gDisableTiffConversionStackPos, and
#     loop bounds name the next table (`cmp eax, offset gDisableTiffConversionStackPos`). A native build places
#     those globals anywhere, so the asm is pointed at gAsmPackLayout, a struct with the original layout that
#     loading_tests.c defines.
#   - MakeSavedGame reads gCurrent_APO_potential_levels as gCamera_to_world+0x30 (original neighbours).
#   - FUN_004b4070's loop ends at gINT_00691b34, the global after gOptions_key_names[153] in the original; it is
#     rewritten as gOptions_key_names+0x264 so the bound does not depend on the native global layout.
#   - GetALineWithNoPossibleService's isalnum is the MSVC CRT macro: it reads __mb_cur_max (0x673c5c) and _pctype
#     (0x673a50) and calls _isctype when __mb_cur_max > 1. --raw points the first two at test-defined copies and
#     the call is renamed to AsmIsctype, so the bench links outside the MSVC CRT.
#   - The string constants ("\t ,/" and "%f" for strtok/sscanf, "rt"/"wb" for EncodeFile's opens) are mapped with
#     --raw to test-defined strings: no committed bench holds those exe bytes, and the C bodies use the same text.
#   - PFfeof inlines the VC5 CRT feof macro for real files (FILE->_flag & _IOEOF, [ecx + 0xc] & 0x10), which
#     never fires on another CRT's FILE (EncodeFile's loop would not end): that branch calls the test-defined
#     AsmFeof (feof, returning the original's 0x10) instead.
#   - OpenPackFile's gFile_mode_rb ("rb") is only defined by CARPOCALYPSE2_MATCHING builds: renamed to the
#     test-defined gAsmModeRb.
set -e
cd "$(dirname "$0")/../src/original/game"
PYTHON=${PYTHON:-python}
command -v "$PYTHON" >/dev/null 2>&1 || PYTHON=python3
OUT=../../../tests/asm_loading_leaves.c
if [ -f ../../../CARMA2_HW.EXE ]; then
    ORIG="--exe ../../../CARMA2_HW.EXE"
else
    # asm_pedestrn.c is left out: its harvest zero-filled bytes that contradict asm_hull.c / asm_trig.c.
    ORIG="--orig-from-benches ../../../tests/asm_[!p]*.c"
fi
set -f
# shellcheck disable=SC2086
"$PYTHON" ../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py \
    packfile.c,loading.c,loading1.c,loadsave.c,loadtif_zlib.c,options.c \
    InitPackFiles OpenPackFile PFfopen PFfgetc PFfgets PFungetc PFfread PFftell PFfseek PFrewind PFfeof \
    PFForEveryFile PFForEveryFile2 PackFileRevertTiffLoading \
    DRfgetpos DRclearerr DRfgetc2 DRfsetpos GetFiveScalars \
    ReadF32 GetALineWithNoPossibleService EncodeFile \
    MakeSavedGame ZlibFsAdvance FUN_004b4070 \
    --thunk DRStricmp=0 --thunk PathCat=1 --thunk PDForEveryFile=0 --thunk PDEnumPath=1 \
    --thunk ReadU32=0 --thunk SplungeSomeData=0 --thunk PossibleService=0 --thunk PDFileUnlock=0 \
    --thunk PDGetCurrentTime=0 --thunk PDGetCurrentDate=0 --thunk gzread=1 --thunk PFfclose=0 \
    --entry InitPackFiles=0 --entry OpenPackFile=0 --entry PFfopen=0 --entry PFfgetc=0 --entry PFfgets=1 \
    --entry PFungetc=0 --entry PFfread=2 --entry PFftell=0 --entry PFfseek=1 --entry PFrewind=0 \
    --entry PFfeof=0 --entry PFForEveryFile=0 --entry PFForEveryFile2=1 --entry PackFileRevertTiffLoading=0 \
    --entry DRfgetpos=0 --entry DRclearerr=0 --entry DRfgetc2=0 --entry DRfsetpos=0 --entry GetFiveScalars=4 \
    --entry ReadF32=0 --entry GetALineWithNoPossibleService=0 --entry EncodeFile=0 \
    --entry MakeSavedGame=0 --entry FUN_004b4070=0 \
    --raw 0x673c5c=gAsmMbCurMax --raw 0x673a50=gAsmPctype \
    --raw 0x58f41c=gAsmTokenDelimiters --raw 0x65718c=gAsmScanFloat \
    --raw 0x58f9e0=gAsmModeRt --raw 0x655ab4=gAsmModeWb \
    $ORIG -o "$OUT"
"$PYTHON" - "$OUT" <<'EOF'
import re, sys
path = sys.argv[1]
src = open(path, encoding="latin-1", newline="").read()
layout = [("gDisableTiffConversionStackPos", "gAsmPackLayout+0x860"),
          ("gDisableTiffConversionStack", "gAsmPackLayout+0x528"),
          ("gTwatVfsFiles", "gAsmPackLayout+0x530"),
          ("gTwatVfsMountPoints", "gAsmPackLayout")]
for name, _ in layout:
    src = src.replace("extern char %s[];\r\n" % name, "")
for name, expr in layout:
    src = re.sub(r"\b%s\b" % name, expr, src)
src = src.replace("gCamera_to_world+0x2c", "gCurrent_APO_potential_levels-0x4")
src = src.replace("extern char gCamera_to_world[];\r\n", "extern char gCurrent_APO_potential_levels[];\r\n")
src = src.replace("extern char gINT_00691b34[];\r\n", "")
src = re.sub(r"\bgINT_00691b34\b", "gOptions_key_names+0x264", src)
src = re.sub(r"\b_isctype\b", "AsmIsctype", src)
feof_macro = "            mov eax, dword ptr [ecx + 0xc]\r\n            and eax, 0x10\r\n"
assert src.count(feof_macro) == 1
src = src.replace(feof_macro, "            push ecx\r\n            call AsmFeof\r\n            add esp, 4\r\n")
src = src.replace("void AsmIsctype(void);\r\n", "void AsmIsctype(void);\r\nvoid AsmFeof(void);\r\n", 1)
src = src.replace("extern char gFile_mode_rb[];\r\n", "extern char gAsmModeRb[];\r\n")
src = re.sub(r"\bgFile_mode_rb\b", "gAsmModeRb", src)
src = src.replace("\r\nextern char ", "\r\nextern char gAsmPackLayout[];\r\nextern char ", 1)
src = ("/* Original asm of the loading / pack-file leaves, for loading_tests.c. Regenerate: "
       "sh tests/regen_asm_loading_leaves.sh */\r\n#if defined(_M_IX86)\r\n" + src + "#endif\r\n")
open(path, "w", encoding="latin-1", newline="").write(src)
EOF
