#!/bin/sh
# Regenerates asm_brender_math.c: the original asm of the BRender core math leaves benched by
# test_asm_brender_math in math_util_tests.c (quat.c Slerp / Matrix34ToQuat, the matrix34.c apply and
# rotate helpers, matrix4.c, matrix23.c, the vector.c arithmetic leaves and transfrm.c).
# Needs Python with capstone (and pefile with the exe). With the original CARMA2_HW.EXE in the repo
# root its bytes are used; without it the original constants come from the ORIG_ windows already
# embedded in the committed asm_*.c benches (asm_extract.py --orig-from-benches).
# Run from anywhere with Git Bash or a POSIX sh: sh src/carma2/tests/regen_asm_brender_math.sh
#
# The functions are called from math_util_tests.c through their own cdecl / stdcall prototypes
# (ASM_<name>), not through --entry thunks: those assume a callee that pops its stack arguments.
set -e
cd "$(dirname "$0")/../../brender/core/math"
PYTHON=${PYTHON:-python}
command -v "$PYTHON" >/dev/null 2>&1 || PYTHON=python3
OUT=../../../carma2/tests/asm_brender_math.c
if [ -f ../../../../CARMA2_HW.EXE ]; then
    ORIG="--exe ../../../../CARMA2_HW.EXE"
else
    # asm_pedestrn.c is left out: it was regenerated from a harvest, and the zero bytes it holds where
    # that harvest had no data contradict the real bytes in asm_hull.c / asm_trig.c (0x589140).
    ORIG="--orig-from-benches ../../../carma2/tests/asm_[!p]*.c"
fi
# $ORIG is two words on purpose; the glob is expanded by the extractor, not the shell
set -f
# shellcheck disable=SC2086
"$PYTHON" ../../../../.agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py \
    quat.c,matrix34.c,matrix4.c,matrix23.c,vector.c,transfrm.c \
    BrQuatSlerp BrMatrix34ToQuat \
    BrMatrix34Rotate BrMatrix34LPInverse BrMatrix34RollingBall BrBoundsToMatrix34 BrMatrix34TApplyFV \
    BrMatrix34Apply BrMatrix34ApplyP BrMatrix34ApplyV BrMatrix34TApply BrMatrix34TApplyP BrMatrix34TApplyV \
    BrMatrix4Mul BrMatrix4Scale BrMatrix4Inverse Determinant3 BrMatrix4Determinant BrMatrix4Adjoint \
    BrMatrix4Apply BrMatrix4ApplyP BrMatrix4ApplyV BrMatrix4TApply BrMatrix4TApplyP BrMatrix4TApplyV \
    BrMatrix4Copy34 \
    BrMatrix23Inverse BrMatrix23LPInverse BrMatrix23LPNormalise BrMatrix23ApplyP BrMatrix23ApplyV \
    BrMatrix23TApplyP BrMatrix23TApplyV \
    BrVector2Accumulate BrVector2Scale BrVector2Dot BrVector3Add BrVector3Accumulate BrVector3Scale \
    BrVector3Dot BrVector3Cross BrVector3NormaliseLP BrVector4Dot BrFVector2Dot BrVector3ScaleF \
    BrFVector3Dot BrFVector3Normalise BrFVector3NormaliseLP BrVector2Normalise \
    BrTransformToMatrix34 BrMatrix34ToTransform BrTransformToTransform \
    $ORIG -o "$OUT"
# BrMatrix34ToQuat's next-axis table {1, 2, 0} (0x66cc20) is .data no committed bench has copied, so a
# harvest reads it as zeros: point the asm at a copy of the table instead of an ORIG_ window.
"$PYTHON" - "$OUT" <<'EOF'
import re, sys
path = sys.argv[1]
src = open(path, encoding="latin-1", newline="").read()
src = re.sub(r"/\* original bytes 0x66cc20 [^\n]*\n[^\n]*ORIG_0066cc20\[[^\n]*\n", "", src)
src = src.replace("ORIG_0066cc20 + 0x800", "gAsmQuatNextAxis")
# c2_math_util_tests links other generated benches; keep the jump-table relocator's name unique
src = src.replace("ASM_RelocateJumpTables", "ASM_BrMathRelocateJumpTables")
src = src.replace("\r\n__declspec(naked) void ASM_BrQuatSlerp",
                  "\r\nconst unsigned int gAsmQuatNextAxis[3] = { 1, 2, 0 };\r\n__declspec(naked) void ASM_BrQuatSlerp", 1)
src = ("/* Original asm of the BRender core math leaves, for math_util_tests.c. Regenerate: "
       "sh src/carma2/tests/regen_asm_brender_math.sh */\r\n#if defined(_M_IX86)\r\n" + src + "#endif\r\n")
open(path, "w", encoding="latin-1", newline="").write(src)
EOF
