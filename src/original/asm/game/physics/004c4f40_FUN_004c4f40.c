/* Original assembly of FUN_004c4f40. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c4f40
void C2_NAKED C2_HOOK_FASTCALL FUN_004c4f40(float* pA, const float* pSource, int pCount, float* pB, const tU8* pTable) {
    __asm {
            sub esp, 0x1c0
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x1d0]
            xor eax, eax
            push edi
            test esi, esi
            mov dword ptr [esp + 0x18], ecx
            jl L004c4f89
            mov edi, dword ptr [esp + 0x1dc]
            xor ecx, ecx
            mov cl, byte ptr [edi + esi]
            lea ecx, [ecx + ecx*4]
            lea ebp, [ecx + ecx*4]
            lea ecx, [esp + 0x40]
            shl ebp, 2
    L004c4f74:
            xor ebx, ebx
            add ecx, 4
            mov bl, byte ptr [eax + edi]
            add ebx, ebp
            inc eax
            cmp eax, esi
            mov ebx, dword ptr [edx + ebx*4]
            mov dword ptr [ecx - 4], ebx
            jle L004c4f74
    L004c4f89:
            mov edi, dword ptr [esp + 0x1d8]
            xor ebx, ebx
            test esi, esi
            jle L004c4fd0
            mov ebp, edi
    L004c4f98:
            fld dword ptr [gFLOAT_0058a8b8]
            lea edx, [esp + 0x40]
            mov eax, ebp
            mov ecx, esi
    L004c4fa6:
            fld dword ptr [eax]
            fmul dword ptr [edx]
            add eax, 4
            add edx, 4
            dec ecx
            faddp st(1), st(0)
            jne L004c4fa6
            mov edx, dword ptr [esp + 0x18]
            lea eax, [esi + esi*4]
            add ebp, 0x190
            lea eax, [eax + eax*4]
            lea ecx, [ebx + eax*4]
            inc ebx
            cmp ebx, esi
            fstp dword ptr [edx + ecx*4]
            jl L004c4f98
    L004c4fd0:
            lea eax, [esi + esi*4]
            lea ebx, [esi + esi*4]
            lea eax, [eax + eax*4]
            lea ebx, [ebx + ebx*4]
            shl ebx, 4
            lea ebp, [esi + eax*4]
            add ebx, edi
            shl ebp, 2
            test esi, esi
            mov dword ptr [esp + 0x3c], ebp
            mov dword ptr [edi + ebp], 0x3f800000
            jle L004c51ff
            mov ecx, ebx
            lea eax, [edi + esi*4]
            mov edx, esi
    L004c5001:
            mov dword ptr [eax], 0
            mov dword ptr [ecx], 0
            add eax, 0x190
            add ecx, 4
            dec edx
            jne L004c5001
            test esi, esi
            jle L004c51ff
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x2c], edi
            mov eax, edx
            sub ebx, edi
            mov ecx, 1
            mov dword ptr [esp + 0x34], edx
            lea edi, [eax + esi*4]
            lea ebp, [esp + 0x40]
            mov dword ptr [esp + 0x20], edi
            lea edi, [esp + 0x40]
            sub eax, edi
            mov dword ptr [esp + 0x1c], 0x190
            mov dword ptr [esp + 0x38], eax
    L004c5052:
            fld dword ptr [ebp]
            mov eax, dword ptr [esp + 0x20]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp qword ptr [gDOUBLE_0058a8c0]
            mov dword ptr [eax], 0
            fnstsw ax
            test ah, 0x40
            jne L004c51bd
            mov edx, dword ptr [edx]
            fld dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x14], edx
            fld dword ptr [esp + 0x14]
            fabs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004c5097
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004c5097:
            fld dword ptr [ebp]
            fdiv st(0), st(1)
            fld dword ptr [esp + 0x14]
            fdiv st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x10]
            fld st(0)
            fld st(1)
            fxch st(1)
            mov dword ptr [esp + 0x24], eax
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fcomp qword ptr [gDOUBLE_0058a8c0]
            fmul st(0), st(2)
            fld dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fnstsw ax
            fstp dword ptr [ebp]
            test ah, 0x41
            fsqrt
            fabs
            je L004c50e0
            fchs
    L004c50e0:
            mov edx, dword ptr [esp + 0x24]
            lea edi, [esi + 1]
            fxch st(1)
            fadd st(0), st(1)
            mov dword ptr [esp + 0x28], edx
            test edi, edi
            fst dword ptr [esp + 0x14]
            fmul st(0), st(1)
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fdiv st(0), st(2)
            fxch st(1)
            fdiv st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x30]
            fstp st(0)
            jle L004c5155
            mov eax, dword ptr [esp + 0x2c]
            mov edx, edi
    L004c511b:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [eax]
            fxch st(1)
            fmul dword ptr [ebx + eax]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fsubr dword ptr [ebx + eax]
            add eax, 4
            dec edx
            fstp dword ptr [ebx + eax - 4]
            fsubr dword ptr [eax - 4]
            fstp dword ptr [eax - 4]
            fstp st(0)
            jne L004c511b
    L004c5155:
            cmp ecx, edi
            jge L004c51b1
            mov eax, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x1c]
            add eax, edx
            lea edx, [ebp + 4]
            add eax, ebp
            sub edi, ecx
    L004c516a:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [eax]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [edx]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(2)
            add edx, 4
            add eax, 0x190
            dec edi
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fsubr dword ptr [edx - 4]
            fxch st(1)
            fsubr dword ptr [eax - 0x190]
            fxch st(1)
            fstp dword ptr [edx - 4]
            fstp dword ptr [eax - 0x190]
            fstp st(0)
            jne L004c516a
    L004c51b1:
            mov edx, dword ptr [esp + 0x34]
            fmul st(0), st(1)
            fchs
            fstp dword ptr [edx]
            fstp st(0)
    L004c51bd:
            mov edi, dword ptr [esp + 0x20]
            mov eax, 0x190
            add edi, eax
            sub ebx, eax
            mov dword ptr [esp + 0x20], edi
            mov edi, dword ptr [esp + 0x1c]
            add edi, eax
            add ebp, 4
            mov dword ptr [esp + 0x1c], edi
            mov edi, dword ptr [esp + 0x2c]
            add edi, eax
            inc ecx
            add edx, 0x194
            mov dword ptr [esp + 0x2c], edi
            lea eax, [ecx - 1]
            mov dword ptr [esp + 0x34], edx
            cmp eax, esi
            jl L004c5052
            mov ebp, dword ptr [esp + 0x3c]
    L004c51ff:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + esi*4 + 0x40]
            pop edi
            pop esi
            mov dword ptr [edx + ebp], ecx
            pop ebp
            pop ebx
            add esp, 0x1c0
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
    }
}
