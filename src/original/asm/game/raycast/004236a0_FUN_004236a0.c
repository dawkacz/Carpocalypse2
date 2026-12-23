/* Original assembly of FUN_004236a0. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004236a0
int C2_NAKED C2_HOOK_FASTCALL FUN_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision) {
    __asm {
            mov eax, dword ptr [edx]
            sub esp, 0x90
            cmp eax, 4
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            je L00423beb
            lea eax, [ebx + 0x8c]
            lea ecx, [esp + 0x30]
            push eax
            lea eax, [ebx + 0x14]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edi, dword ptr [esp + 0xbc]
            add esp, 0xc
            mov dword ptr [esp + 0x2c], 0
            cmp word ptr [edi + 0x702], 0
            jbe L00423beb
            jmp L004236f5
    L004236ee:
            mov edi, dword ptr [esp + 0xb0]
    L004236f5:
            mov edx, dword ptr [edi + 0x704]
            mov eax, dword ptr [esp + 0x2c]
            xor ecx, ecx
            mov cl, byte ptr [edx + eax*2]
            lea eax, [edx + eax*2]
            xor edx, edx
            mov dword ptr [esp + 0x50], ecx
            mov dl, byte ptr [eax + 1]
            lea ecx, [ecx + ecx*2]
            mov ebp, edx
            xor edx, edx
            mov dx, word ptr [ebx + 0x176]
            lea eax, [ebp + ebp*2]
            fld dword ptr [edi + eax*4]
            fsub dword ptr [edi + ecx*4]
            lea esi, [edi + eax*4]
            lea edi, [edi + ecx*4]
            xor eax, eax
            lea ecx, [esp + 0x10]
            mov ax, word ptr [ebx + 0x174]
            fstp dword ptr [esp + 0x70]
            fld dword ptr [esi + 4]
            fsub dword ptr [edi + 4]
            sub edx, eax
            lea eax, [eax + eax*4]
            shl eax, 4
            add eax, offset gFace_list__car
            push edx
            fstp dword ptr [esp + 0x78]
            fld dword ptr [esi + 8]
            fsub dword ptr [edi + 8]
            push eax
            lea edx, [esp + 0x68]
            push ecx
            lea eax, [esp + 0x28]
            push edx
            push eax
            fstp dword ptr [esp + 0x8c]
            lea edx, [esp + 0x84]
            mov ecx, edi
            call RayCastThruFaceList
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x26
            test eax, eax
            mov dword ptr [esp + 0x3c], eax
            fstp dword ptr [esp + 0x64]
            fld dword ptr [edi + 4]
            fsub dword ptr [esi + 4]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [edi + 8]
            fsub dword ptr [esi + 8]
            fstp dword ptr [esp + 0x6c]
            jne L0042389f
            mov ax, word ptr [ebx + 0x174]
            xor ecx, ecx
            mov cx, word ptr [ebx + 0x176]
            lea edx, [eax + eax*4]
            sub ecx, eax
            shl edx, 4
            add edx, offset gFace_list__car
            push ecx
            lea eax, [esp + 0x14]
            push edx
            lea ecx, [esp + 0x68]
            push eax
            lea edx, [esp + 0x28]
            push ecx
            push edx
            lea edx, [esp + 0x78]
            mov ecx, esi
            call RayCastThruFaceList
            test eax, eax
            mov dword ptr [esp + 0x3c], eax
            je L00423bca
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x38]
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
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L0042383f
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L00423859
    L0042383f:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058996c]
            fld dword ptr [gFLOAT_00589978]
            fld dword ptr [gFLOAT_00589978]
    L00423859:
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_005899b8]
            fnstsw ax
            test ah, 1
            jne L00423bca
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0xb0]
            mov dword ptr [ecx + eax*4 + 0x600], 1
            jmp L00423aa6
    L0042389f:
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x38]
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
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L004238f2
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L0042390c
    L004238f2:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058996c]
            fld dword ptr [gFLOAT_00589978]
            fld dword ptr [gFLOAT_00589978]
    L0042390c:
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [ebx + 0x174]
            mov dx, word ptr [ebx + 0x176]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            sub edx, eax
            lea eax, [eax + eax*4]
            shl eax, 4
            add eax, offset gFace_list__car
            push edx
            faddp st(1), st(0)
            lea ecx, [esp + 0x58]
            push eax
            lea edx, [esp + 0x48]
            push ecx
            lea eax, [esp + 0x50]
            push edx
            fstp dword ptr [esp + 0x38]
            push eax
            lea edx, [esp + 0x78]
            mov ecx, esi
            call RayCastThruFaceList
            test eax, eax
            je L00423a7f
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fsub dword ptr [esp + 0x54]
            fxch st(1)
            fsub dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x38]
            fsub dword ptr [esp + 0x5c]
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
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L004239bc
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L004239d6
    L004239bc:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058996c]
            fld dword ptr [gFLOAT_00589978]
            fld dword ptr [gFLOAT_00589978]
    L004239d6:
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x4c]
            fxch st(3)
            fcomp dword ptr [gFLOAT_005899bc]
            faddp st(1), st(0)
            fxch st(1)
            fnstsw ax
            faddp st(1), st(0)
            fxch st(1)
            fstp st(0)
            test ah, 1
            je L00423a18
            fcom dword ptr [gFLOAT_005899bc]
            fnstsw ax
            test ah, 1
            jne L00423bc8
    L00423a18:
            fcomp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 0x41
            jne L00423a6b
            mov ecx, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x58]
            mov eax, dword ptr [esp + 0x5c]
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [esp + 0xb0]
            mov dword ptr [esp + 0x20], edx
            mov edx, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [ecx + edx*4 + 0x600], 1
            jmp L00423aa6
    L00423a6b:
            mov eax, dword ptr [esp + 0xb0]
            mov dword ptr [eax + ebp*4 + 0x600], 1
            jmp L00423aa6
    L00423a7f:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_005899b8]
            fnstsw ax
            test ah, 0x41
            jne L00423bca
            mov ecx, dword ptr [esp + 0xb0]
            mov dword ptr [ecx + ebp*4 + 0x600], 1
    L00423aa6:
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fsub dword ptr [ebx + 0xb0]
            fxch st(1)
            fsub dword ptr [ebx + 0xb4]
            fxch st(2)
            fsub dword ptr [ebx + 0xb8]
            fxch st(1)
            fstp dword ptr [esp + 0x88]
            lea esi, [ebx + 0x8c]
            lea edx, [esp + 0x88]
            fxch st(1)
            fstp dword ptr [esp + 0x8c]
            push esi
            lea eax, [esp + 0x98]
            fstp dword ptr [esp + 0x94]
            push edx
            push eax
            call BrMatrix34TApplyV
            mov ecx, dword ptr [ebx]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0x94]
            push ecx
            lea eax, [esp + 0x80]
            push edx
            push eax
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [esp + 0x88]
            fxch st(1)
            fsub dword ptr [esp + 0x8c]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esp + 0x90]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            add esp, 0xc
            fst dword ptr [esp + 0x40]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 0x41
            jne L00423bb9
            lea ecx, [esp + 0x1c]
            push esi
            lea edx, [esp + 0x48]
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0xb4]
            mov edx, dword ptr [esp + 0x4c]
            add esp, 0xc
            push 0
            push eax
            push 1
            push ebx
            push ecx
            mov ecx, dword ptr [esp + 0xb8]
            lea eax, [esp + 0x58]
            push edx
            push eax
            lea edx, [esp + 0xb0]
            push 0
            call FUN_00422fe0
            mov dword ptr [esp + 0xa8], eax
    L00423bb9:
            mov ecx, dword ptr [esp + 0xb8]
            mov dword ptr [ecx], 1
            jmp L00423bca
    L00423bc8:
            fstp st(0)
    L00423bca:
            mov ecx, dword ptr [esp + 0xb0]
            mov eax, dword ptr [esp + 0x2c]
            xor edx, edx
            inc eax
            mov dx, word ptr [ecx + 0x702]
            mov dword ptr [esp + 0x2c], eax
            cmp eax, edx
            jl L004236ee
    L00423beb:
            mov eax, dword ptr [esp + 0xa8]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
            ret 0x18
            nop
    }
}
