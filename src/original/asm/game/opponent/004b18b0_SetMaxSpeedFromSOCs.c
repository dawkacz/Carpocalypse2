/* Original assembly of SetMaxSpeedFromSOCs. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b18b0
void C2_NAKED C2_HOOK_FASTCALL SetMaxSpeedFromSOCs(tSOC* pSocs, int pCount_socs, float* pDesired_speed, float pSpeed, const br_vector2* pPos2d, tCorner* pCorners, tOpponent_spec* pOpponent_spec) {
    __asm {
            sub esp, 0x34
            fld dword ptr [esp + 0x3c]
            mov eax, dword ptr [gFrame_period_for_this_munging]
            push ebx
            fmul dword ptr [esp + 0x40]
            xor ebx, ebx
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x24], ebx
            mov eax, dword ptr [esp + 0x44]
            fild qword ptr [esp + 0x20]
            fld dword ptr [gFLOAT_0058a61c]
            fxch st(2)
            fstp dword ptr [esp + 4]
            push ebp
            push esi
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0xc]
            fmul dword ptr [gFLOAT_0058a69c]
            fxch st(1)
            mov esi, dword ptr [eax]
            mov eax, dword ptr [eax + 4]
            fmul dword ptr [gFLOAT_0058a6a0]
            cmp edx, ebx
            push edi
            fsubp st(1), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x2c], esi
            fmul dword ptr [gFLOAT_0058a6a4]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x14], ebx
            fstp dword ptr [esp + 0x18]
            jle L004b1aa3
            mov ebp, dword ptr [esp + 0x58]
            lea esi, [ecx + 4]
    L004b192e:
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004b1aa3
            test ebx, ebx
            je L004b1951
            fld dword ptr [esp + 0x50]
            fsub dword ptr [esp + 0x58]
            fstp dword ptr [esp + 0x50]
    L004b1951:
            test byte ptr [esi - 4], 1
            je L004b197f
            mov dx, word ptr [esi]
            mov ecx, ebp
            xor ebx, ebx
            call GetOpponentsSectionFinishNodePoint
            mov dx, word ptr [esi]
            mov ecx, ebp
            push 1
            mov edi, eax
            call GetOpponentsSectionMaxSpeed
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x50]
            jmp L004b19c2
    L004b197f:
            mov eax, dword ptr [esi]
            mov edx, dword ptr [esp + 0x54]
            mov ecx, eax
            mov ebx, 1
            shl ecx, 3
            sub ecx, eax
            mov dx, word ptr [edx + ecx*4 + 0x14]
            mov ecx, ebp
            call GetOpponentsSectionStartNodePoint
            mov edx, dword ptr [esp + 0x54]
            mov edi, eax
            mov eax, dword ptr [esi]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            fild dword ptr [edx + ecx*4 + 0x18]
            fld dword ptr [esp + 0x50]
            lea eax, [edx + ecx*4]
            mov eax, dword ptr [eax + 0xc]
            mov dword ptr [esp + 0x58], eax
            fsub dword ptr [esp + 0x58]
    L004b19c2:
            fld dword ptr [esp + 0x30]
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [edi]
            fld dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x28], edx
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fadd st(0), st(1)
            fstp dword ptr [esp + 0x50]
            fstp st(0)
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 1
            je L004b1a1a
            mov dword ptr [esp + 0x50], 0
    L004b1a1a:
            mov eax, dword ptr [gFrame_period_for_this_munging]
            mov dword ptr [esp + 0x40], 0
            fld st(0)
            fmul st(0), st(1)
            mov dword ptr [esp + 0x3c], eax
            mov ecx, dword ptr [esp + 0x24]
            fild qword ptr [esp + 0x3c]
            fxch st(1)
            fsubr dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a69c]
            fxch st(1)
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x2c], ecx
            fmul dword ptr [gFLOAT_0058a6a0]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a620]
            fxch st(2)
            fsubp st(1), st(0)
            mov dword ptr [esp + 0x30], edx
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004b1a89
            mov ecx, dword ptr [esp + 0x48]
            fcom dword ptr [ecx]
            fnstsw ax
            test ah, 1
            je L004b1a89
            fstp dword ptr [ecx]
            jmp L004b1a8b
    L004b1a89:
            fstp st(0)
    L004b1a8b:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x20]
            inc eax
            add esi, 8
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L004b192e
    L004b1aa3:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret 0x14
            nop
            nop
            nop
    }
}
