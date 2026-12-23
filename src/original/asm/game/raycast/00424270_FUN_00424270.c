/* Original assembly of FUN_00424270. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00424270
int C2_NAKED C2_HOOK_FASTCALL FUN_00424270(float* pStart, float* pEnd, tPhysics_object* pObject, tPhysics_shape* pBounds_shape, tCollision_contact* pCollision_list, int pCollision_count, tFace_ref* pFace, tCollision_shape_test_data* pShape_data) {
    __asm {
            sub esp, 0x170
            mov eax, 1
            push ebx
            mov dword ptr [esp + 0xc], eax
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [esp + 0x178]
            mov ebx, ecx
            mov ecx, dword ptr [esp + 0x17c]
            push ebp
            mov eax, dword ptr [eax]
            push esi
            push edi
            add eax, 0x2c
            mov edi, edx
            lea esi, [ecx + 0x28]
            mov dword ptr [esp + 0x50], edi
            xor ebp, ebp
            lea ecx, [eax + 8]
    L004242aa:
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ebx + 8]
            fld dword ptr [ecx - 8]
            fld dword ptr [ecx - 4]
            fld dword ptr [ebx + 4]
            fxch st(2)
            _emit 0xd8
        _emit 0x0b
            fxch st(3)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(2), st(0)
            fmulp st(2), st(0)
            fld dword ptr [ecx - 8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0f
            _emit 0xd9
        _emit 0x01
            fld st(2)
            fld dword ptr [esi - 0xc]
            fld dword ptr [edi + 8]
            fmulp st(3), st(0)
            fld dword ptr [ecx - 4]
            fxch st(3)
            faddp st(4), st(0)
            fsub qword ptr [gDouble_005899c8]
            fld dword ptr [edi + 4]
            fxch st(2)
            fcomp st(1)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fnstsw ax
            test ah, 1
            fstp dword ptr [esp + 0x14]
            je L0042430d
            mov eax, 1
            jmp L0042430f
    L0042430d:
            xor eax, eax
    L0042430f:
            fld dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x18]
            fcomp st(1)
            or edx, eax
            mov dword ptr [esp + 0x18], edx
            fnstsw ax
            test ah, 1
            je L0042432d
            mov eax, 1
            jmp L0042432f
    L0042432d:
            xor eax, eax
    L0042432f:
            mov edx, dword ptr [esp + 0x1c]
            fld st(1)
            fcomp st(1)
            or edx, eax
            mov dword ptr [esp + 0x1c], edx
            fnstsw ax
            test ah, 1
            je L00424359
            fld dword ptr [esp + 0x14]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L00424975
            jmp L0042435b
    L00424359:
            fstp st(0)
    L0042435b:
            _emit 0xd9
        _emit 0x06
            fsub qword ptr [gDouble_005899d0]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042437d
            mov eax, 1
            jmp L0042437f
    L0042437d:
            xor eax, eax
    L0042437f:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x10]
            or dword ptr [esp + 0x18], eax
            fnstsw ax
            test ah, 1
            je L00424399
            mov eax, 1
            jmp L0042439b
    L00424399:
            xor eax, eax
    L0042439b:
            fcomp dword ptr [esp + 0x10]
            or dword ptr [esp + 0x1c], eax
            fnstsw ax
            test ah, 0x41
            jne L004243bd
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L00424961
    L004243bd:
            inc ebp
            add esi, 4
            add ecx, 0xc
            cmp ebp, 3
            jl L004242aa
            mov eax, dword ptr [esp + 0x184]
            mov cl, byte ptr [eax + 0xed]
            test cl, cl
            jne L004245f0
            mov ecx, dword ptr [esp + 0x18]
            mov esi, dword ptr [esp + 0x190]
            test ecx, ecx
            je L004244e7
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [eax + 0xb0]
            add eax, 0x8c
            lea edx, [esp + 0x38]
            push eax
            push edx
            fstp dword ptr [esp + 0x40]
            fld dword ptr [ebx + 4]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [ebx + 8]
            fsub dword ptr [eax + 0x2c]
            lea eax, [esp + 0x8c]
            push eax
            fstp dword ptr [esp + 0x4c]
            call BrMatrix34TApplyV
            mov ecx, dword ptr [esp + 0x190]
            add esp, 0xc
            _emit 0xd9
        _emit 0x03
            mov eax, dword ptr [ecx]
            lea edx, [esp + 0x20]
            add eax, 0x2c
            push eax
            push edx
            fsub dword ptr [eax + 0x24]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ebx + 4]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [ebx + 8]
            fsub dword ptr [eax + 0x2c]
            lea eax, [esp + 0x98]
            push eax
            fstp dword ptr [esp + 0x34]
            call BrMatrix34TApplyV
            add esp, 0xc
            lea ecx, [esp + 0x10]
            lea edx, [esp + 0x78]
            lea eax, [esp + 0x60]
            push ecx
            mov ecx, dword ptr [esp + 0x18c]
            push edx
            push eax
            push ecx
            lea edx, [esp + 0xa0]
            lea ecx, [esp + 0x94]
            call ShapeRayCastWithSphere
            test eax, eax
            jle L004244e0
            cmp eax, 0x40
            jle L004244aa
            mov dword ptr [esp + 0x10], 0x3f8ccccd
    L004244aa:
            mov edx, dword ptr [esp + 0x194]
            mov eax, dword ptr [esp + 0x184]
            push 0
            push edx
            push 2
            push eax
            mov eax, dword ptr [esp + 0x20]
            push esi
            lea ecx, [esp + 0x8c]
            push 0
            push ecx
            mov ecx, dword ptr [esp + 0x1a8]
            lea edx, [esp + 0x7c]
            push eax
            call FUN_00422fe0
            mov esi, eax
    L004244e0:
            mov dword ptr [esp + 0x190], esi
    L004244e7:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L004245f0
            mov ecx, dword ptr [esp + 0x184]
            lea edx, [esp + 0x20]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [ecx + 0xb0]
            lea eax, [ecx + 0x8c]
            push eax
            push edx
            fstp dword ptr [esp + 0x28]
            fld dword ptr [edi + 4]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [edi + 8]
            fsub dword ptr [eax + 0x2c]
            lea eax, [esp + 0x80]
            push eax
            fstp dword ptr [esp + 0x34]
            call BrMatrix34TApplyV
            mov ecx, dword ptr [esp + 0x190]
            add esp, 0xc
            _emit 0xd9
        _emit 0x07
            mov eax, dword ptr [ecx]
            lea edx, [esp + 0x38]
            add eax, 0x2c
            push eax
            push edx
            fsub dword ptr [eax + 0x24]
            fstp dword ptr [esp + 0x40]
            fld dword ptr [edi + 4]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [edi + 8]
            fsub dword ptr [eax + 0x2c]
            lea eax, [esp + 0x68]
            push eax
            fstp dword ptr [esp + 0x4c]
            call BrMatrix34TApplyV
            add esp, 0xc
            lea ecx, [esp + 0x10]
            lea edx, [esp + 0x84]
            lea eax, [esp + 0x90]
            push ecx
            mov ecx, dword ptr [esp + 0x18c]
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x70]
            lea ecx, [esp + 0x88]
            call ShapeRayCastWithSphere
            test eax, eax
            jle L004245e9
            cmp eax, 0x40
            jle L004245b0
            mov dword ptr [esp + 0x10], 0x3f8ccccd
    L004245b0:
            mov edx, dword ptr [esp + 0x194]
            mov eax, dword ptr [esp + 0x184]
            push 0
            push edx
            push 2
            push eax
            mov eax, dword ptr [esp + 0x20]
            push esi
            lea ecx, [esp + 0x98]
            push 0
            push ecx
            mov ecx, dword ptr [esp + 0x1a8]
            lea edx, [esp + 0xac]
            push eax
            call FUN_00422fe0
            mov esi, eax
    L004245e9:
            mov dword ptr [esp + 0x190], esi
    L004245f0:
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 4]
            fxch st(2)
            fsub dword ptr [ebx + 8]
            fld dword ptr [gFLOAT_00589968]
            fld dword ptr [gFLOAT_00589968]
            fxch st(3)
            fstp dword ptr [esp + 0x6c]
            mov esi, dword ptr [esp + 0x198]
            mov eax, dword ptr [esp + 0x194]
            fxch st(3)
            fstp dword ptr [esp + 0x70]
            xor ebp, ebp
            mov dword ptr [esp + 0xc0], eax
            fstp dword ptr [esp + 0x74]
            cmp word ptr [esi + 0x702], bp
            mov dword ptr [esp + 0x120], eax
            fxch st(1)
            fstp dword ptr [esp + 0xb4]
            mov dword ptr [esp + 0x14], 0xffffffff
            mov dword ptr [esp + 0x10], ebp
            fstp dword ptr [esp + 0x114]
            jbe L004247a7
    L00424669:
            mov ecx, dword ptr [esi + 0x704]
            mov edx, dword ptr [esp + 0x10]
            xor eax, eax
            push 0
            mov al, byte ptr [ecx + edx*2]
            lea ecx, [ecx + edx*2]
            xor edx, edx
            mov dl, byte ptr [ecx + 1]
            lea ecx, [eax + 0x40]
            lea eax, [eax + eax*2]
            lea ecx, [ecx + ecx*2]
            lea eax, [esi + eax*4]
            fld dword ptr [esi + ecx*4]
            _emit 0xd8
        _emit 0x20
            lea edi, [esi + ecx*4]
            lea ecx, [edx + edx*2]
            add edx, 0x40
            lea ecx, [esi + ecx*4]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [eax + 0x304]
            fsub dword ptr [eax + 4]
            lea edx, [edx + edx*2]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [eax + 0x308]
            fsub dword ptr [eax + 8]
            fstp dword ptr [esp + 0x60]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x20
            fstp dword ptr [esp + 0x48]
            fld dword ptr [ecx + 4]
            fsub dword ptr [eax + 4]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [ecx + 8]
            fsub dword ptr [eax + 8]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esi + edx*4]
            _emit 0xd8
        _emit 0x27
            mov edx, dword ptr [esp + 0x188]
            push edx
            lea edx, [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [ecx + 0x304]
            fsub dword ptr [eax + 0x304]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [ecx + 0x308]
            fsub dword ptr [eax + 0x308]
            fld dword ptr [esp + 0x34]
            fsub dword ptr [esp + 0x4c]
            lea ecx, [ebp + ebp*2]
            shl ecx, 5
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fsub dword ptr [esp + 0x50]
            lea edi, [esp + ecx + 0xbc]
            mov ecx, dword ptr [esp + 0x198]
            push ecx
            push edi
            push edx
            lea ecx, [esp + 0x68]
            fstp dword ptr [esp + 0x44]
            lea edx, [esp + 0x58]
            push ecx
            fsub dword ptr [esp + 0x64]
            push edx
            push eax
            lea edx, [esp + 0x8c]
            mov ecx, ebx
            fstp dword ptr [esp + 0x54]
            call FUN_00424990
            test eax, eax
            je L00424789
            xor ecx, ecx
            mov eax, dword ptr [esp + 0x10]
            test ebp, ebp
            _emit 0xd9
        _emit 0x07
            sete cl
            mov dword ptr [esp + 0x14], eax
            lea edx, [ecx + ecx*2]
            shl edx, 5
            fcomp dword ptr [esp + edx + 0xb4]
            fnstsw ax
            test ah, 1
            je L00424789
            mov ebp, ecx
    L00424789:
            mov eax, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x702]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L00424669
            mov edi, dword ptr [esp + 0x50]
    L004247a7:
            fld dword ptr [esp + 0xb4]
            fcomp dword ptr [gFLOAT_00589968]
            fnstsw ax
            test ah, 1
            je L00424961
            mov ebp, dword ptr [esp + 0x194]
            fld dword ptr [ebp + 0x3c]
            fld dword ptr [ebp + 0x38]
            fld dword ptr [ebp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0xf4]
            fxch st(1)
            fmul dword ptr [esp + 0xf0]
            fxch st(2)
            fmul dword ptr [esp + 0xec]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            je L004248ab
            mov edx, dword ptr [esp + 0x184]
            lea eax, [esp + 0x20]
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [edx + 0xb0]
            lea esi, [edx + 0x8c]
            lea ecx, [esp + 0xa8]
            push esi
            push eax
            push ecx
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [ebx + 4]
            fsub dword ptr [esi + 0x28]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [ebx + 8]
            fsub dword ptr [esi + 0x2c]
            fstp dword ptr [esp + 0x34]
            call BrMatrix34TApplyV
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esi + 0x24]
            add esp, 0xc
            lea edx, [esp + 0x20]
            lea eax, [esp + 0x9c]
            push esi
            push edx
            fstp dword ptr [esp + 0x28]
            fld dword ptr [edi + 4]
            fsub dword ptr [esi + 0x28]
            push eax
            fstp dword ptr [esp + 0x30]
            fld dword ptr [edi + 8]
            fsub dword ptr [esi + 0x2c]
            fstp dword ptr [esp + 0x34]
            call BrMatrix34TApplyV
            mov eax, dword ptr [esp + 0x194]
            add esp, 0xc
            lea ecx, [esp + 0x18]
            lea edx, [esp + 0x174]
            push 0
            push ecx
            push edx
            push eax
            lea edx, [esp + 0xac]
            lea ecx, [esp + 0xb8]
            call ShapeRayCast
            test eax, eax
            jne L00424961
    L004248ab:
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [gCollision_face_mask__raycast]
            mov edx, 1
            lea eax, [esp + 0xd4]
            shl edx, cl
            mov ecx, dword ptr [esp + 0x184]
            push eax
            push ebp
            push 0
            push ecx
            mov ecx, dword ptr [esp + 0xc4]
            or esi, edx
            mov edx, dword ptr [esp + 0x1a0]
            push edx
            lea eax, [esp + 0xf4]
            mov dword ptr [gCollision_face_mask__raycast], esi
            mov esi, dword ptr [esp + 0x1a0]
            push 0
            push eax
            push ecx
            lea edx, [esp + 0xe8]
            mov ecx, esi
            call FUN_00422fe0
            fld dword ptr [esp + 0x114]
            fcomp dword ptr [gFLOAT_00589968]
            mov ecx, eax
            fnstsw ax
            test ah, 1
            je L00424952
            mov eax, dword ptr [esp + 0x184]
            lea edx, [esp + 0x134]
            push edx
            push ebp
            push 0
            push eax
            mov eax, dword ptr [esp + 0x124]
            push ecx
            lea ecx, [esp + 0x154]
            push 0
            push ecx
            lea edx, [esp + 0x144]
            push eax
            mov ecx, esi
            call FUN_00422fe0
            mov ecx, eax
    L00424952:
            mov eax, ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x170
            ret 0x18
    L00424961:
            mov eax, dword ptr [esp + 0x190]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x170
            ret 0x18
    L00424975:
            mov eax, dword ptr [esp + 0x190]
            pop edi
            pop esi
            pop ebp
            fstp st(0)
            pop ebx
            add esp, 0x170
            ret 0x18
            nop
            nop
            nop
            nop
            nop
    }
}
