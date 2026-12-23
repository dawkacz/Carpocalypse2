/* Original assembly of FUN_0043bca0. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043bca0
void C2_NAKED C2_HOOK_FASTCALL FUN_0043bca0(tCompressed_vector3* pDest, tU16* pDest2, br_model* pModel, br_vector3* pSrc, const float* pScalars) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [esp + 0x18]
            push ebx
            push ebp
            push edi
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [eax]
            fxch st(3)
            fsqrt
            mov ebx, edx
            push 0x3f800000
            push 0xbf800000
            lea edx, [esp + 0x18]
            fst dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fdiv dword ptr [esp + 0x2c]
            fxch st(2)
            fdiv dword ptr [esp + 0x2c]
            fxch st(1)
            fdiv dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            call CompressVector3
            xor edi, edi
            mov ebp, dword ptr [esp + 0x20]
            cmp word ptr [ebp + 0x10], di
            jbe L0043bd5d
            push esi
    L0043bd2e:
            mov eax, dword ptr [esp + 0x2c]
            mov esi, edi
            and esi, 0xffff
            push 0x41200000
            push 0
            push ecx
            fld dword ptr [eax + esi*4]
            fmul dword ptr [esp + 0x34]
            fstp dword ptr [esp]
            call DRScalarToU16
            inc edi
            mov word ptr [ebx + esi*2], ax
            cmp di, word ptr [ebp + 0x10]
            jb L0043bd2e
            pop esi
    L0043bd5d:
            pop edi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0xc
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
