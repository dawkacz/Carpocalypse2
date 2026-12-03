#!/bin/sh
# Builds and runs the x86 C-vs-asm benches (the `#if defined(_M_IX86)` tests that call the
# asm_*.c files) on Linux, with clang targeting i386, when no Windows x86 / MSVC toolchain is at hand.
#
#   sh .agents/skills/carpocalypse2-port-verification/scripts/clang32_benches.sh [test-target...]
#
# Default targets: c2_physics_tests c2_collision_tests c2_math_util_tests. Each runs with no
# argument, so every test in it (portable and asm) runs.
#
# Needs: clang, a 32-bit libc (Debian/Ubuntu: gcc-multilib g++-multilib), Python 3, Ninja, and an
# i386 SDL3 install whose prefix is in SDL3_32_PREFIX (the build configures the SDL3 platform; the
# tests do not open a window). A console-only SDL3 is enough:
#   cmake -S SDL -B sdl3-32 -GNinja -DCMAKE_BUILD_TYPE=Release -DSDL_UNIX_CONSOLE_BUILD=ON \
#     -DSDL_TESTS=OFF -DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32 -DCMAKE_INSTALL_PREFIX=/opt/sdl3-32
#
# The tree is copied to a scratch directory (C2_CLANG32_DIR, default /tmp/c2-clang32) and the copy's
# asm_*.c are rewritten for clang's MS-style inline asm, which differs from MSVC in three places:
#   - `extern char gX[];` operands must have a complete type: they become `extern char gX[16];`
#     (the size is never used: every access in the asm names its width, e.g. `dword ptr`).
#   - `push offset SYM` assembles to a 16-bit push (or crashes clang 18); it becomes the same 5-byte
#     `push imm32` written as `_emit 0x68` + `.long SYM`, so jump-table layouts do not move.
#   - the ORIG_ byte copies are only referenced from asm text, so they get __attribute__((used)).
# MSVC CRT helpers the VC5 asm calls (_ftol, _chkstk, _CIsqrt, _CIacos) are supplied by a small shim object,
# which also sets the x87 to the 53-bit precision the MSVC CRT starts with (Linux starts at 64 bit).
# The C is built with SSE2 math like MSVC's build32 (/arch:SSE2), and with -mstackrealign: the VC5
# asm only keeps esp 4-byte aligned, while i386 Linux code expects 16 and uses movaps on the stack.
# The committed sources are not modified; only the copy is.
set -e
ROOT=$(cd "$(dirname "$0")/../../../.." && pwd)
WORK=${C2_CLANG32_DIR:-/tmp/c2-clang32}
SDL=${SDL3_32_PREFIX:-/opt/sdl3-32}
TARGETS=${*:-c2_physics_tests c2_collision_tests c2_math_util_tests}

mkdir -p "$WORK/src"
rsync -a --delete --exclude '/build*' --exclude '/.git' "$ROOT/" "$WORK/src/"

python3 - "$WORK/src/src/carma2/tests" <<'EOF'
import glob, os, re, sys
for path in glob.glob(os.path.join(sys.argv[1], "asm_*.c")):
    src = open(path, encoding="latin-1").read()
    src = re.sub(r"extern char (\w+)\[\];", r"extern char \1[16];", src)
    src = re.sub(r"(?m)^(\s*)push offset (.+?)\s*$", r"\1_emit 0x68\n\1.long \2", src)
    src = src.replace("static const unsigned char ORIG_", "__attribute__((used)) static const unsigned char ORIG_")
    open(path, "w", encoding="latin-1").write(src)
EOF

cat > "$WORK/crt_shim.c" <<'EOF'
/* MSVC x86 CRT helpers called by the VC5 asm, for clang i386 on Linux. */
/* _ftol: st(0) -> edx:eax, truncating, popping st(0) */
__declspec(naked) void _ftol(void) { __asm {
    sub esp, 12
    fnstcw word ptr [esp]
    mov ax, word ptr [esp]
    or ax, 0x0c00
    mov word ptr [esp + 2], ax
    fldcw word ptr [esp + 2]
    fistp qword ptr [esp + 4]
    fldcw word ptr [esp]
    mov eax, dword ptr [esp + 4]
    mov edx, dword ptr [esp + 8]
    add esp, 12
    ret
} }
/* _chkstk: esp -= eax, keeping ecx (a fastcall argument) intact */
__declspec(naked) void _chkstk(void) { __asm {
    push ecx
    lea ecx, [esp + 8]
    sub ecx, eax
    mov eax, esp
    mov esp, ecx
    mov ecx, dword ptr [eax]
    mov eax, dword ptr [eax + 4]
    jmp eax
} }
/* _CIsqrt: st(0) = sqrt(st(0)) */
__declspec(naked) void _CIsqrt(void) { __asm {
    fsqrt
    ret
} }
/* _CIacos: st(0) = acos(st(0)) = atan2(sqrt(1 - x * x), x), for |x| <= 1 */
__declspec(naked) void _CIacos(void) { __asm {
    fld st(0)
    fmul st(0), st(0)
    fld1
    fsubrp st(1), st(0)
    fsqrt
    fxch st(1)
    fpatan
    ret
} }
/* The MSVC CRT starts x86 programs with the x87 at 53-bit precision (_PC_53, control word 0x27f),
 * which is what the original game ran under; i386 Linux starts at 64 bit (0x37f). The asm keeps
 * intermediates in x87 registers, so results that hinge on a near-zero sum (a sign test right
 * after a coplanarity gate, say) differ unless the precision matches Windows. */
__attribute__((constructor)) static void SetMsvcFpuPrecision(void) {
    unsigned short cw = 0x27f;
    __asm { fldcw cw }
}
EOF
clang -m32 -fasm-blocks -fms-extensions -fno-pic -O2 -c "$WORK/crt_shim.c" -o "$WORK/crt_shim.o"

if [ ! -f "$WORK/build/build.ninja" ]; then
    CC=clang CXX=clang++ cmake -S "$WORK/src" -B "$WORK/build" -GNinja \
        -DCARPOCALYPSE2_PLATFORM=SDL3 -DCMAKE_BUILD_TYPE=Release -DCARPOCALYPSE2_VENDORED=ON \
        -DCMAKE_PREFIX_PATH="$SDL" \
        "-DCMAKE_C_FLAGS=-m32 -msse2 -mfpmath=sse -mstackrealign -D_M_IX86=600 -fasm-blocks -fms-extensions -fno-pic" \
        "-DCMAKE_CXX_FLAGS=-m32" \
        "-DCMAKE_EXE_LINKER_FLAGS=-m32 -no-pie $WORK/crt_shim.o" \
        "-DCMAKE_SHARED_LINKER_FLAGS=-m32" \
        -DCMath_HAVE_LIBC_POW=1 -DCMath_LIBRARY=/usr/lib32/libm.so \
        -DCMAKE_POSITION_INDEPENDENT_CODE=OFF >"$WORK/configure.log"
fi
# The shim reaches the link only through the linker flags, so Ninja does not relink when it changes.
for t in $TARGETS; do rm -f "$WORK/build/$t"; done
# shellcheck disable=SC2086
cmake --build "$WORK/build" --target $TARGETS
status=0
for t in $TARGETS; do
    echo "== $t (i386, clang)"
    "$WORK/build/$t" || status=1
done
exit $status
