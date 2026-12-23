/* Original assembly of GetStraight. oppoproc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b13d0
int C2_NAKED C2_HOOK_FASTCALL GetStraight(br_vector2* pStart, br_vector2* pFinish, float* pWidth, int pSection, tOpponent_spec* pOpponent_spec) {
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, dword ptr [esp + 0x1c]
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x2c]
            mov esi, edx
            mov ebp, ecx
            mov edx, ebx
            mov ecx, edi
            call GetOpponentsSectionStartNodePoint
            mov eax, dword ptr [eax + 8]
            mov edx, ebx
            mov ecx, edi
            mov dword ptr [ebp], eax
            call GetOpponentsSectionStartNodePoint
            mov ecx, dword ptr [eax]
            mov edx, ebx
            mov dword ptr [ebp + 4], ecx
            mov ecx, edi
            call GetOpponentsSectionFinishNodePoint
            mov edx, dword ptr [eax + 8]
            mov ecx, edi
            mov dword ptr [esi], edx
            mov edx, ebx
            call GetOpponentsSectionFinishNodePoint
            mov eax, dword ptr [eax]
            mov edx, ebx
            mov ecx, edi
            mov dword ptr [esi + 4], eax
            call GetOpponentsSectionWidth
            mov ecx, dword ptr [esp + 0x24]
            mov edx, ebx
            fstp dword ptr [ecx]
            mov ecx, edi
            call GetOpponentsNextSection
            mov ebx, eax
            cmp ebx, -1
            je L004b14fc
    L004b143f:
            mov edx, ebx
            mov ecx, edi
            call GetOpponentsSectionFinishNodePoint
            mov eax, dword ptr [eax + 8]
            mov edx, ebx
            mov ecx, edi
            mov dword ptr [esp + 0x18], eax
            call GetOpponentsSectionFinishNodePoint
            fld dword ptr [esi]
            fld dword ptr [eax]
            fld dword ptr [esi + 4]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fsub dword ptr [ebp]
            fxch st(1)
            fsub dword ptr [ebp + 4]
            fxch st(3)
            fsub dword ptr [esi]
            fld st(2)
            fsub dword ptr [esi + 4]
            fxch st(1)
            fadd st(0), st(2)
            fxch st(1)
            fadd st(0), st(4)
            fld st(1)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fmul st(0), st(5)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_0058a61c]
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fnstsw ax
            test ah, 1
            je L004b1508
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L004b14a7:
            xor eax, eax
    L004b14a9:
            test eax, eax
            je L004b14fa
            fld dword ptr [esp + 0x18]
            mov edx, ebx
            mov ecx, edi
            fstp dword ptr [esi]
            fstp dword ptr [esi + 4]
            call GetOpponentsSectionWidth
            mov ecx, dword ptr [esp + 0x24]
            fld dword ptr [ecx]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 0x41
            jne L004b14dc
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [ecx], edx
    L004b14dc:
            mov edx, ebx
            mov ecx, edi
            call GetOpponentsNextSection
            mov ebx, eax
            cmp ebx, -1
            jne L004b143f
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0xc
    L004b14fa:
            fstp st(0)
    L004b14fc:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0xc
    L004b1508:
            fld st(0)
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(4)
            fchs
            fxch st(1)
            faddp st(2), st(0)
            fmul st(0), st(2)
            fxch st(1)
            fsqrt
            fxch st(3)
            fmul st(0), st(4)
            fxch st(3)
            fstp st(4)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(2)
            fdivp st(1), st(0)
            fabs
            fxch st(1)
            fstp st(0)
            fcomp dword ptr [gFLOAT_0058a64c]
            fnstsw ax
            test ah, 1
            je L004b14a7
            mov eax, 1
            jmp L004b14a9
            nop
            nop
            nop
            nop
            nop
    }
}
