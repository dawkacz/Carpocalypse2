/* Original assembly of BrMatrix4Adjoint. matrix4.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005362c0
void C2_NAKED C2_HOOK_CDECL BrMatrix4Adjoint(br_matrix4* A, const br_matrix4* B) {
    __asm {
            sub esp, 0x5c
            mov eax, dword ptr [esp + 0x64]
            push esi
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x24]
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [eax + 4]
            fstp dword ptr [esp + 0x28]
            fxch st(4)
            fst dword ptr [esp + 0x58]
            fxch st(3)
            fst dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x30]
            fxch st(6)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fchs
            fstp dword ptr [esp + 0x50]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fchs
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            faddp st(3), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x54], ecx
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x68], ecx
            mov ecx, dword ptr [eax + 0x18]
            mov dword ptr [esp + 8], ecx
            mov dword ptr [esp + 0x34], edx
            fld dword ptr [esp + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x48]
            mov edx, dword ptr [eax + 0xc]
            mov ecx, dword ptr [eax + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(4)
            faddp st(1), st(0)
            mov dword ptr [esp + 0xc], edx
            mov edx, dword ptr [eax + 0x14]
            mov dword ptr [esp + 0x10], edx
            mov edx, dword ptr [eax + 0x1c]
            fld dword ptr [esp + 0x10]
            mov dword ptr [esp + 4], edx
            mov dword ptr [esp + 0x38], ecx
            fld dword ptr [esp + 4]
            fxch st(5)
            faddp st(4), st(0)
            fxch st(2)
            fchs
            fst dword ptr [esp + 0x44]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(4)
            fchs
            fstp dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(3), st(0)
            mov esi, dword ptr [esp + 0x64]
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x38]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 4]
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x68]
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x44]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + 0x10]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 0x68]
            fxch st(4)
            fstp dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x34]
            fxch st(5)
            fchs
            fst dword ptr [esp + 0x64]
            fld dword ptr [esp + 4]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x68]
            fmul dword ptr [esp + 0x40]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x64]
            fmul dword ptr [esp + 0x3c]
            faddp st(1), st(0)
            fstp dword ptr [esi + 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            faddp st(1), st(0)
            fld dword ptr [esp + 0xc]
            fxch st(4)
            fmul dword ptr [esp + 0x4c]
            faddp st(1), st(0)
            fxch st(1)
            fchs
            fst dword ptr [esp + 0x64]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x64]
            fxch st(2)
            fchs
            fstp dword ptr [esi + 0x30]
            fld dword ptr [esp + 0xc]
            fxch st(5)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0xc]
            fxch st(5)
            fmul dword ptr [esp + 0x48]
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x14]
            fxch st(4)
            fchs
            fstp dword ptr [esi + 4]
            fld dword ptr [esp + 0x14]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            faddp st(5), st(0)
            fxch st(2)
            fchs
            fst dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x30]
            fxch st(5)
            fstp dword ptr [esi + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            fxch st(3)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x48]
            faddp st(2), st(0)
            fchs
            fstp dword ptr [esi + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            faddp st(1), st(0)
            fstp dword ptr [esi + 0x34]
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 4]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 0x2c]
            fxch st(5)
            fmul dword ptr [esp + 0x50]
            fld dword ptr [esp + 4]
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x50]
            fxch st(3)
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0xc]
            fxch st(3)
            fmul dword ptr [esp + 8]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x5c]
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x64]
            faddp st(3), st(0)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 4]
            fxch st(3)
            fstp dword ptr [esi + 8]
            fxch st(4)
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(5), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x14]
            fxch st(5)
            fst dword ptr [esp + 0x58]
            fxch st(3)
            fmul dword ptr [esp + 0x68]
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0xc]
            fxch st(5)
            fst dword ptr [esp + 0x5c]
            fxch st(5)
            fmul dword ptr [esp + 0x58]
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x54]
            fxch st(5)
            fmul dword ptr [esp + 0x64]
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0xc]
            fxch st(4)
            fchs
            fstp dword ptr [esi + 0x18]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(5)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x5c]
            fxch st(5)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x28]
            fxch st(7)
            fmul dword ptr [esp + 0x50]
            faddp st(1), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x30]
            faddp st(5), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(5)
            fchs
            fxch st(5)
            faddp st(1), st(0)
            fxch st(3)
            fstp dword ptr [esi + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + 0x38]
            fstp st(0)
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 4]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 8]
            fxch st(3)
            fmul dword ptr [esp + 0x5c]
            fxch st(4)
            fchs
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x18]
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(3)
            fst dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 8]
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x34]
            fxch st(4)
            fstp dword ptr [esp + 0x58]
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            faddp st(4), st(0)
            fxch st(4)
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 4]
            fmul st(0), st(2)
            fxch st(5)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x68]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 8]
            fmul st(0), st(2)
            fxch st(3)
            faddp st(5), st(0)
            fchs
            fxch st(4)
            fst dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(5)
            fstp dword ptr [esi + 0xc]
            fmul dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x68]
            faddp st(4), st(0)
            fld dword ptr [esp + 0x14]
            fxch st(4)
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x14]
            fxch st(5)
            fmul dword ptr [esp + 0x58]
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x68]
            faddp st(4), st(0)
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0x54]
            push edx
            mov edx, dword ptr [esp + 0x2c]
            fstp dword ptr [esi + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            push eax
            mov eax, dword ptr [esp + 0x18]
            push ecx
            mov ecx, dword ptr [esp + 0x40]
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            push edx
            mov edx, dword ptr [esp + 0x48]
            push eax
            mov eax, dword ptr [esp + 0x7c]
            fchs
            fstp dword ptr [esi + 0x2c]
            push ecx
            mov ecx, dword ptr [esp + 0x2c]
            push edx
            push eax
            fstp st(0)
            push ecx
            call Determinant3
            fstp dword ptr [esi + 0x3c]
            pop esi
            add esp, 0x5c
            ret
            nop
            nop
            nop
    }
}
