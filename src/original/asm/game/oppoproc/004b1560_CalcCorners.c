/* Original assembly of CalcCorners. oppoproc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b1560
int C2_NAKED C2_HOOK_FASTCALL CalcCorners(tCorner* pCorners, int pSection, float pWidth, const br_vector2* pStart, tOpponent_spec* pOpponent_spec) {
    __asm {
            sub esp, 0x38
            mov eax, dword ptr [esp + 0x3c]
            push ebx
            mov dword ptr [esp + 4], eax
            mov eax, dword ptr [esp + 0x44]
            push ebp
            push esi
            mov esi, dword ptr [eax]
            mov eax, dword ptr [eax + 4]
            xor ebx, ebx
            push edi
            cmp edx, -1
            mov edi, edx
            mov dword ptr [esp + 0x38], esi
            mov dword ptr [esp + 0x3c], eax
            je L004b18a3
            mov ebp, dword ptr [esp + 0x54]
            lea esi, [ecx + 8]
    L004b1594:
            cmp ebx, 4
            jge L004b18a3
            push ebp
            lea ecx, [esp + 0x50]
            push edi
            push ecx
            lea edx, [esp + 0x4c]
            lea ecx, [esp + 0x34]
            mov dword ptr [esi + 0xc], edi
            call GetStraight
            mov edi, eax
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fsub dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fxch st(3)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            fsub dword ptr [esp + 0x2c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fcomp dword ptr [gFLOAT_0058a61c]
            fmul dword ptr [esp + 0x24]
            fnstsw ax
            faddp st(1), st(0)
            test ah, 0x40
            fstp dword ptr [esp + 0x50]
            jne L004b1839
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 0x40
            jne L004b1839
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fchs
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            faddp st(1), st(0)
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_0058a670]
            fnstsw ax
            test ah, 0x41
            jne L004b16a7
            fdivr qword ptr [gDOUBLE_0058a630]
            fld st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L004b16b9
    L004b16a7:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058a638]
            fld dword ptr [gFLOAT_0058a61c]
    L004b16b9:
            fcom dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 0x41
            jne L004b16cf
            mov dword ptr [esi + 8], 1
            jmp L004b16d8
    L004b16cf:
            mov dword ptr [esi + 8], 0
            fchs
    L004b16d8:
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fcomp dword ptr [gFLOAT_0058a688]
            fnstsw ax
            fadd dword ptr [esp + 0x10]
            test ah, 1
            jne L004b1833
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a644]
            fld st(2)
            fdiv st(0), st(2)
            fxch st(1)
            fdivr st(0), st(2)
            fxch st(3)
            fxch st(1)
            fld st(3)
            fmul st(0), st(4)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fmul st(0), st(4)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a68c]
            fld st(4)
            fxch st(1)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fsub dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x4c]
            fsqrt
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esp + 0x14]
            fstp st(2)
            fstp st(0)
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gFLOAT_0058a690]
            fxch st(1)
            fstp dword ptr [esi + 4]
            fcomp dword ptr [esp + 0x54]
            fnstsw ax
            test ah, 0x41
            jne L004b1776
            fld dword ptr [esp + 0x54]
            fsqrt
            fmul dword ptr [gFLOAT_0058a694]
            fstp dword ptr [esi + 4]
    L004b1776:
            fld dword ptr [esi + 4]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gFLOAT_0058a690]
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004b179f
            fld dword ptr [esp + 0x50]
            fsqrt
            fmul dword ptr [gFLOAT_0058a694]
            fstp dword ptr [esi + 4]
    L004b179f:
            fmul dword ptr [esi + 4]
            fst dword ptr [esi]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x20]
            test eax, eax
            je L004b17d9
            fmul dword ptr [esi + 4]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esi - 8]
            fxch st(1)
            fmul dword ptr [esi]
            fxch st(1)
            fmul dword ptr [esi + 4]
            faddp st(1), st(0)
            fstp dword ptr [esi - 4]
            jmp L004b1809
    L004b17d9:
            fld dword ptr [esp + 0x24]
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [esi + 4]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esi - 8]
            fld dword ptr [esi]
            fxch st(1)
            fmul dword ptr [esi + 4]
            fxch st(1)
            fchs
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esi - 4]
            fstp st(0)
    L004b1809:
            fld dword ptr [esp + 0x50]
            fsqrt
            fld dword ptr [esi - 4]
            fld dword ptr [esi - 8]
            fdiv st(0), st(2)
            fxch st(1)
            fdiv st(0), st(2)
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esi - 8]
            fstp dword ptr [esi - 4]
            fstp st(0)
            jmp L004b187e
    L004b1833:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L004b1839:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x4c]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x2c]
            mov dword ptr [esi - 8], edx
            mov dword ptr [esi - 4], eax
            fnstsw ax
            test ah, 1
            je L004b185e
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esi], ecx
            jmp L004b1864
    L004b185e:
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [esi], edx
    L004b1864:
            fld dword ptr [esi]
            fmul dword ptr [gFLOAT_0058a698]
            mov edx, 1
            xor ecx, ecx
            fstp dword ptr [esi + 4]
            call IRandomBetween
            mov dword ptr [esi + 8], eax
    L004b187e:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x2c]
            inc ebx
            add esi, 0x1c
            cmp edi, -1
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x38], ecx
            mov dword ptr [esp + 0x3c], edx
            jne L004b1594
    L004b18a3:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            add esp, 0x38
            ret 0xc
            nop
    }
}
