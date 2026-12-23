/* Original assembly of SetBoner. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00407e70
void C2_NAKED C2_HOOK_FASTCALL SetBoner(tPed_character_instance* pPed, br_matrix34* pMat, br_matrix34* pParent_mat, br_matrix34* pArg4, tU8 pAngle_x, tU8 pAngle_y, tU8 pAngle_z, br_vector3* pArg8, br_vector3* pParg9) {
    __asm {
            fld dword ptr [gMutant_speed]
            fcomp dword ptr [gFloat_00589358]
            push esi
            mov esi, edx
            fnstsw ax
            test ah, 0x40
            jne L00407e9c
            lea eax, [esp + 0x18]
            lea edx, [esp + 0x14]
            push eax
            lea eax, [esp + 0x14]
            push edx
            push eax
            mov edx, esi
            call FUN_004d6c10
    L00407e9c:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            push ecx
            push edx
            mov dl, byte ptr [esp + 0x18]
            mov ecx, esi
            call MakeRotationMatrix
            mov ecx, dword ptr [esp + 0xc]
            test ecx, ecx
            je L00407fd7
            mov eax, dword ptr [esp + 0x1c]
            push ecx
            push esi
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x18]
            _emit 0xd9
        _emit 0x00
            fxch st(4)
            fchs
            fxch st(3)
            fchs
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            fchs
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esi + 0x10]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [esi + 4]
            fxch st(3)
            fstp dword ptr [esi + 0x24]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fchs
            fmulp st(2), st(0)
            _emit 0xd9
        _emit 0x00
            fxch st(1)
            fchs
            fmulp st(3), st(0)
            fchs
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x14]
            fxch st(1)
            fstp dword ptr [esi + 0x28]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fchs
            fxch st(1)
            fchs
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(1)
            fchs
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 8]
            fxch st(3)
            fmulp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esi + 0x2c]
            call BrMatrix34Post
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x28]
            add esp, 8
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x18]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x24]
            fadd dword ptr [esi + 0x24]
            fstp dword ptr [esi + 0x24]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 4]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x28]
            fadd dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x28]
            fld dword ptr [eax + 0x20]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 8]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x2c]
            fadd dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x2c]
            pop esi
            ret 0x1c
    L00407fd7:
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 0x20]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x18]
            fld dword ptr [eax + 0xc]
            fxch st(4)
            fchs
            fmulp st(2), st(0)
            fld dword ptr [edx + 4]
            fld dword ptr [eax + 0x18]
            fxch st(4)
            fchs
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x01
            fchs
            _emit 0xd8
        _emit 0x0e
            faddp st(3), st(0)
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fld dword ptr [esi + 0x1c]
            fxch st(1)
            faddp st(3), st(0)
            fld dword ptr [esi + 0x10]
            fxch st(3)
            faddp st(2), st(0)
            fld dword ptr [esi + 4]
            fxch st(2)
            fadd dword ptr [eax + 0x24]
            fstp dword ptr [esi + 0x24]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fmulp st(2), st(0)
            fld dword ptr [eax + 0x10]
            fmul dword ptr [edx + 4]
            faddp st(2), st(0)
            fld dword ptr [eax + 4]
            _emit 0xd8
        _emit 0x0a
            faddp st(2), st(0)
            fxch st(2)
            fchs
            fmulp st(3), st(0)
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fchs
            fmulp st(5), st(0)
            fxch st(4)
            faddp st(2), st(0)
            fchs
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [esi + 0x28]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x20]
            fld dword ptr [eax + 0x20]
            fxch st(4)
            fchs
            fmulp st(2), st(0)
            fld dword ptr [edx + 8]
            fld dword ptr [eax + 0x14]
            fxch st(4)
            fchs
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [edx + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x01
            fchs
            fmulp st(1), st(0)
            faddp st(3), st(0)
            fld dword ptr [eax + 8]
            fxch st(2)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            faddp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x2c]
            fstp dword ptr [esi + 0x2c]
            pop esi
            ret 0x1c
            nop
    }
}
