/* Original assembly of PointCameraAtCar. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00411fc0
void C2_NAKED C2_HOOK_FASTCALL PointCameraAtCar(br_vector3* pPos, br_matrix34* pMat, float pFov_factor) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gCamera]
            push ebx
            push ebp
            push esi
            fld dword ptr [esp + 0x1c]
            push edi
            mov edi, ecx
            mov ecx, dword ptr [eax + 0x5c]
            mov esi, edx
            fmul dword ptr [gMatchFloat_00589420]
            xor edx, edx
            mov dx, word ptr [ecx + 6]
            mov dword ptr [esp + 0x20], edx
            fimul dword ptr [esp + 0x20]
            call _ftol
            mov ebp, eax
            mov eax, dword ptr [gCountdown]
            xor ecx, ecx
            cmp eax, ecx
            je L0041201a
            fld dword ptr [edi + 4]
            fsub dword ptr [gMatchFloat_00589570]
            fcomp dword ptr [gCamera_height]
            fnstsw ax
            test ah, 1
            je L0041201a
            mov eax, 1
            jmp L0041201c
    L0041201a:
            xor eax, eax
    L0041201c:
            cmp eax, ecx
            je L004120bc
            fld dword ptr [gCamera_height]
            fsub dword ptr [edi + 4]
            fld dword ptr [gAverage_grid_position]
            fld dword ptr [gAverage_grid_position+0x4]
            fld dword ptr [gAverage_grid_position+0x8]
            fxch st(2)
            _emit 0xd8
        _emit 0x27
            fxch st(1)
            fsub dword ptr [edi + 4]
            fxch st(2)
            fsub dword ptr [edi + 8]
            fxch st(3)
            fmul dword ptr [gMatchFloat_00589574]
            fxch st(1)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gFLOAT_00589440]
            fxch st(4)
            fmul st(0), st(2)
            fxch st(4)
            fsub st(0), st(2)
            and ebp, 0xffff
            lea ebx, [esp + 0x10]
            mov dword ptr [esp + 0x20], ebp
            fild dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x07
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [edi + 4]
            fxch st(5)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [edi + 8]
            fxch st(4)
            fmulp st(1), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            call _ftol
            fstp st(0)
            mov ebp, eax
            xor ecx, ecx
            jmp L004120be
    L004120bc:
            mov ebx, edi
    L004120be:
            fld dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x2c]
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412102
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmulp st(3), st(0)
            fld dword ptr [gFLOAT_00589418]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            jmp L0041211a
    L00412102:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            fld dword ptr [gFLOAT_00589418]
    L0041211a:
            fld st(0)
            fld st(3)
            fxch st(1)
            fchs
            fld st(4)
            fld st(1)
            fxch st(3)
            fchs
            fxch st(3)
            _emit 0xd9
        _emit 0x1e
            mov dword ptr [esi + 4], ecx
            mov dword ptr [esi + 0xc], ecx
            fstp dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            mov dword ptr [esi + 0x10], 0x3f800000
            mov dword ptr [esi + 0x14], ecx
            fstp dword ptr [esi + 0x20]
            mov dword ptr [esi + 0x1c], ecx
            fld dword ptr [ebx + 4]
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x28]
            fld dword ptr [ebx + 8]
            fsub dword ptr [esi + 0x2c]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x28]
            fsub dword ptr [ebx + 4]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp st(4)
            fxch st(1)
            fxch st(3)
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            fxch st(1)
            fstp st(0)
            sub ebp, eax
            push ebp
            push esi
            fstp st(0)
            call BrMatrix34PreRotateX
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
