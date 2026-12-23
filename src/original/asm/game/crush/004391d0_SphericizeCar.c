/* Original assembly of SphericizeCar. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004391d0
void C2_NAKED C2_HOOK_FASTCALL SphericizeCar(tCar_spec* pCar) {
    __asm {
            sub esp, 0x1c
            push esi
            mov esi, ecx
            mov edx, dword ptr [esi + 0xe28]
            test edx, edx
            je L004394ed
            fld dword ptr [edx + 0x40]
            fld dword ptr [edx + 0x44]
            fld dword ptr [edx + 0x34]
            fld dword ptr [edx + 0x38]
            fld dword ptr [edx + 0x48]
            fxch st(4)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(3)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fld dword ptr [edx + 0x3c]
            fxch st(4)
            faddp st(3), st(0)
            push edi
            push ebx
            faddp st(1), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fsub dword ptr [edx + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fsub dword ptr [edx + 0x38]
            fld st(1)
            fmulp st(2), st(0)
            xor ebx, ebx
            cmp word ptr [edx + 0x10], bx
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            faddp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fsub dword ptr [edx + 0x3c]
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0xc]
            jbe L00439333
    L00439277:
            mov edi, dword ptr [edx + 8]
            mov eax, ebx
            and eax, 0xffff
            lea ecx, [eax + eax*4]
            shl ecx, 3
            add edi, ecx
            fld dword ptr [edi + 4]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fld dword ptr [edi + 8]
            fsub dword ptr [esp + 0x18]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L004392d8
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L004392f2
    L004392d8:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
            fld dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
    L004392f2:
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            _emit 0xd9
        _emit 0x1f
            mov eax, dword ptr [edx + 8]
            inc ebx
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [ecx + eax + 4]
            mov eax, dword ptr [edx + 8]
            fstp dword ptr [ecx + eax + 8]
            cmp bx, word ptr [edx + 0x10]
            jb L00439277
    L00439333:
            mov edi, 1
            push edi
            push edx
            call BrModelUpdate
            fld dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0xe0c]
            add esp, 8
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            mov dword ptr [ecx + 8], 0
            mov edx, dword ptr [gGonad_sphere_collision_shape]
            fstp dword ptr [edx + 0x38]
            mov eax, dword ptr [gGonad_sphere_collision_shape]
            fxch st(1)
            fstp dword ptr [eax + 0x3c]
            mov ecx, dword ptr [gGonad_sphere_collision_shape]
            fstp dword ptr [ecx + 0x40]
            mov edx, dword ptr [gGonad_sphere_collision_shape]
            fstp dword ptr [edx + 0x44]
            mov eax, dword ptr [gGonad_sphere_collision_shape]
            mov dword ptr [eax + 0x34], 0
            mov ecx, dword ptr [gGonad_sphere_collision_shape]
            call FillInShape
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [gGonad_sphere_collision_shape]
            mov dword ptr [ecx + 0x20], edx
            mov ecx, dword ptr [esi + 8]
            call UpdateCollisionObject
            fld dword ptr [esp + 0x14]
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x1c]
            fld dword ptr [esp + 0x10]
            mov ecx, esi
            fstp dword ptr [eax + 0x14]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [eax + 0x18]
            mov eax, dword ptr [esi + 8]
            fstp dword ptr [eax + 0x1c]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 4], 0x42480000
            mov eax, dword ptr [esi + 8]
            mov ebx, dword ptr [eax + 0x20]
            fld dword ptr [ebx + 0x38]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [eax + 4]
            fmul dword ptr [gMatchFloat_00589b38]
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [esi + 8]
            fstp st(0)
            mov ebx, dword ptr [eax + 0x20]
            fld dword ptr [ebx + 0x38]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [eax + 4]
            fmul dword ptr [gMatchFloat_00589b38]
            fstp dword ptr [eax + 0xc]
            mov eax, dword ptr [esi + 8]
            fstp st(0)
            mov ebx, dword ptr [eax + 0x20]
            fld dword ptr [ebx + 0x38]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [eax + 4]
            fmul dword ptr [gMatchFloat_00589b38]
            fstp dword ptr [eax + 0x10]
            mov eax, dword ptr [esi + 8]
            fstp st(0)
            mov dword ptr [eax + 0x60], 0x41800000
            mov eax, dword ptr [gGonad_sphere_collision_shape]
            mov dword ptr [eax], 0
            call TestForCarInSensiblePlace
            test eax, eax
            jne L004394c6
    L00439450:
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [gMatchFloat_00589b3c]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [gMatchFloat_00589b3c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589b3c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            mov ecx, esi
            fadd dword ptr [eax + 0xb0]
            fstp dword ptr [eax + 0xb0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0xb4]
            fstp dword ptr [eax + 0xb4]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [eax + 0xb8]
            fstp dword ptr [eax + 0xb8]
            call TestForCarInSensiblePlace
            test eax, eax
            je L00439450
    L004394c6:
            mov ecx, dword ptr [gGonad_sphere_collision_shape]
            pop ebx
            mov dword ptr [ecx], 4
            mov dword ptr [esi + 0x1b4], edi
            mov dword ptr [esi + 0x1b8], edi
            mov dword ptr [esi + 0xe24], edi
            mov byte ptr [esi + 0x18c8], 2
            pop edi
    L004394ed:
            pop esi
            add esp, 0x1c
            ret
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
            nop
            nop
            nop
            nop
    }
}
