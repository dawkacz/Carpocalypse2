/* Original assembly of MakeRotationMatrix. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004080d0
void C2_NAKED C2_HOOK_FASTCALL MakeRotationMatrix(br_matrix34* pMat, tU8 pAngle_x, tU32 pAngle_y, tU32 pAngle_z) {
    __asm {
            sub esp, 0x18
            mov byte ptr [esp + 0x14], dl
            push esi
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x18]
            and edx, 0xff
            and eax, 0xff
            shl edx, 2
            push edi
            mov esi, dword ptr [esp + 0x24]
            mov edi, dword ptr [edx + gPed_cos_table]
            mov edx, dword ptr [edx + gPed_sin_table]
            shl eax, 2
            mov dword ptr [esp + 0x28], edi
            mov dword ptr [esp + 8], edx
            mov edi, dword ptr [eax + gPed_sin_table]
            and esi, 0xff
            fld dword ptr [eax + gPed_cos_table]
            fld dword ptr [esp + 0x28]
            mov dword ptr [esp + 0xc], edi
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(4)
            shl esi, 2
            xor eax, eax
            fld dword ptr [esi + gPed_sin_table]
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld dword ptr [esi + gPed_cos_table]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 8]
            fxch st(3)
            fmul st(0), st(5)
            fstp dword ptr [ecx]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fsub dword ptr [esp + 0x10]
            mov dword ptr [ecx + 0x2c], eax
            mov dword ptr [ecx + 0x28], eax
            fstp dword ptr [ecx + 0xc]
            fxch st(5)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fadd dword ptr [esp + 0x14]
            mov dword ptr [ecx + 0x24], eax
            fstp dword ptr [ecx + 0x18]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(5)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fsub dword ptr [esp + 0x1c]
            fxch st(3)
            fchs
            fxch st(5)
            fstp dword ptr [ecx + 4]
            pop edi
            pop esi
            fstp dword ptr [ecx + 0x10]
            fxch st(1)
            fstp dword ptr [ecx + 0x1c]
            fxch st(2)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            fstp dword ptr [ecx + 0x14]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x20]
            fstp st(0)
            add esp, 0x18
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
