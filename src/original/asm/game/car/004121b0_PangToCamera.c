/* Original assembly of PangToCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004121b0
void C2_NAKED C2_HOOK_FASTCALL PangToCamera(br_vector3* pPos, br_matrix34* pMat)
{
    __asm {
            _emit 0xd9
        _emit 0x01
            sub esp, 8
            mov eax, dword ptr [gCamera]
            push esi
            mov esi, edx
            push edi
            mov edi, dword ptr [eax + 0x5c]
            fsub dword ptr [esi + 0x24]
            fld dword ptr [ecx + 8]
            fsub dword ptr [esi + 0x2c]
            fld st(1)
            fmul st(0), st(2)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L004121f1
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L00412203
    L004121f1:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
    L00412203:
            fld st(1)
            fxch st(1)
            fchs
            fxch st(2)
            fld st(2)
            fld dword ptr [esi + 0x2c]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esi + 0x24]
            fxch st(3)
            fchs
            fxch st(2)
            fstp dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fxch st(2)
            fstp dword ptr [esi + 0x20]
            xor eax, eax
            mov dword ptr [esi + 0x10], 0x3f800000
            fxch st(1)
            mov dword ptr [esi + 4], eax
            mov dword ptr [esi + 0xc], eax
            mov dword ptr [esi + 0x14], eax
            mov dword ptr [esi + 0x1c], eax
            fsub dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x21
            fld dword ptr [esi + 0x28]
            fxch st(2)
            fst dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0xc]
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [edi + 6]
            mov di, ax
            mov eax, 0x66666667
            imul ecx
            sar edx, 1
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            sub edx, edi
            push edx
            push esi
            call BrMatrix34PreRotateX
            add esp, 8
            pop edi
            pop esi
            add esp, 8
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
