/* Original assembly of FUN_00430e30. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00430e30
int C2_NAKED C2_HOOK_FASTCALL FUN_00430e30(tPhysics_joint_data* pJoint_data, float* pForces, int pCount) {
    __asm {
            sub esp, 0x70
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x80]
            mov eax, 0x28
            push edi
            cmp esi, eax
            mov dword ptr [esp + 0x3c], edx
            mov dword ptr [esp + 0x40], ecx
            jle L00430e56
            mov dword ptr [esp + 0x84], eax
    L00430e56:
            mov eax, dword ptr [esp + 0x84]
            mov dword ptr [esp + 0x1c], 0
            test eax, eax
            jle L004312ff
            lea ebx, [ecx + 4]
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x18], ebx
    L00430e78:
            fld dword ptr [edx]
            fcomp dword ptr [gFLOAT_00589a58]
            fnstsw ax
            test ah, 1
            jne L00431284
            mov eax, dword ptr [ebx + 4]
            test eax, eax
            jne L00431284
            mov eax, dword ptr [ebx + 0x58]
            test eax, eax
            jne L00431284
            mov eax, dword ptr [ebx]
            test eax, eax
            je L00431284
            mov edi, dword ptr [eax + 0x23c]
            test edi, edi
            mov dword ptr [esp + 0x24], edi
            je L00431284
            cmp byte ptr [eax + 0x238], 1
            jne L00431284
            test edi, edi
            je L00431284
            cmp dword ptr [edi + 0xc], 5
            jle L00431284
            mov eax, dword ptr [edi + 0x18d4]
            test eax, eax
            je L00431284
            mov cl, byte ptr [eax + 0x4b8]
            test cl, cl
            jne L00431284
            mov ecx, dword ptr [edi + 0x1b4]
            test ecx, ecx
            jne L00431284
            fld dword ptr [edi + 0x18d0]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [eax + 0x4bc]
            fld dword ptr [ecx + 4]
            fxch st(1)
            fmulp st(2), st(0)
            mov dword ptr [esp + 0x34], ecx
            fmul dword ptr [gMin_force_to_split_XZ_per_tonne]
            fxch st(1)
            fdivp st(1), st(0)
            fld dword ptr [edx]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fcomp dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 1
            jne L00431284
            xor esi, esi
            xor eax, eax
            mov si, word ptr [ecx + 0x174]
            mov ax, word ptr [ecx + 0x176]
            cmp esi, eax
            mov dword ptr [esp + 0x10], 0
            mov dword ptr [esp + 0x14], esi
            jge L0043104f
            lea esi, [esi + esi*4]
            lea ecx, [esp + 0x44]
            shl esi, 4
            mov dword ptr [esp + 0x20], ecx
            add esi, offset gFace_list__car
    L00430f7b:
            cmp dword ptr [esp + 0x10], 2
            jge L0043105a
            xor edi, edi
            add ebx, 0x1c
            mov dword ptr [esp + 0x30], ebx
            lea ebx, [esi + 4]
    L00430f92:
            lea ebp, [edi + 1]
            mov ecx, 3
            mov eax, ebp
            cdq
            idiv ecx
            mov ecx, dword ptr [esp + 0x30]
            lea edx, [edx + edx*2]
            lea eax, [esi + edx*4 + 4]
            mov edx, ebx
            push eax
            call PointEdgeDistSq
            fcomp dword ptr [gFLOAT_00589ab4]
            fnstsw ax
            test ah, 1
            jne L00430fcb
            mov edi, ebp
            add ebx, 0xc
            cmp edi, 3
            jl L00430f92
            jmp L00431026
    L00430fcb:
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            inc edx
            mov dword ptr [eax], ecx
            mov dword ptr [esp + 0x10], edx
            add eax, 4
            lea edx, [edi + edi*2]
            lea ecx, [edi + 1]
            mov dword ptr [esp + 0x20], eax
            mov eax, ecx
            lea ebp, [esi + edx*4]
            cdq
            fld dword ptr [ebp + 4]
            mov edi, 3
            lea ecx, [ecx + ecx*2]
            idiv edi
            lea eax, [edx + edx*2]
            fsub dword ptr [esi + eax*4 + 4]
            lea eax, [esi + eax*4]
            fstp dword ptr [esp + 0x64]
            fld dword ptr [ebp + 8]
            fsub dword ptr [eax + 8]
            lea eax, [edx + 1]
            lea edx, [eax + eax*2]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [esi + ecx*4]
            fsub dword ptr [esi + edx*4]
            fstp dword ptr [esp + 0x6c]
    L00431026:
            mov edx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x18]
            xor ecx, ecx
            inc eax
            mov cx, word ptr [edx + 0x176]
            add esi, 0x50
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00430f7b
    L0043104f:
            cmp dword ptr [esp + 0x10], 2
            jl L00431284
    L0043105a:
            mov ecx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x44]
            fld qword ptr [gDOUBLE_00589ab8]
            lea ecx, [ecx + ecx*4]
            lea eax, [eax + eax*4]
            shl ecx, 4
            fcos
            shl eax, 4
            fld dword ptr [ecx + gFace_list__car+0x34]
            fld dword ptr [eax + gFace_list__car+0x34]
            fld dword ptr [ecx + gFace_list__car+0x38]
            fld dword ptr [eax + gFace_list__car+0x38]
            fld dword ptr [ecx + gFace_list__car+0x3c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + gFace_list__car+0x3c]
            fxch st(1)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x34]
            fcompp
            fnstsw ax
            test ah, 0x41
            je L00431284
            mov eax, dword ptr [edi + 8]
            lea ecx, [esp + 0x64]
            lea edx, [esp + 0x58]
            mov eax, dword ptr [eax]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [ebx + 0x30]
            fld dword ptr [ebx + 0x2c]
            fld dword ptr [ebx + 0x30]
            fld dword ptr [ebx + 0x28]
            fld dword ptr [ebx + 0x2c]
            fld dword ptr [ebx + 0x28]
            fxch st(5)
            fmul dword ptr [esp + 0x68]
            fxch st(4)
            fmul dword ptr [esp + 0x6c]
            add esp, 0xc
            fsubp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fld st(3)
            fmul st(0), st(4)
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(5)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fsubp st(1), st(0)
            fld st(0)
            fmul st(0), st(1)
            fxch st(2)
            fsubp st(5), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fld st(3)
            fmul st(0), st(4)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L0043116d
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            fstp dword ptr [esp + 0x78]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L0043118d
    L0043116d:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x70], 0x3f800000
            mov dword ptr [esp + 0x74], 0
            mov dword ptr [esp + 0x78], 0
    L0043118d:
            fld dword ptr [esp + 0x70]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            je L004311b7
            fld dword ptr [esp + 0x78]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            jne L00431284
    L004311b7:
            fld dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x70]
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [esp + 0x78]
            mov eax, dword ptr [edi + 8]
            fld dword ptr [ebx + 0x10]
            fadd dword ptr [eax + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ebx + 0x18]
            fld dword ptr [ebx + 0x14]
            fxch st(3)
            fsqrt
            fxch st(1)
            fadd dword ptr [eax + 0x1c]
            fxch st(3)
            fadd dword ptr [eax + 0x18]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fld st(1)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fld st(4)
            fld st(4)
            fxch st(1)
            fmul dword ptr [esp + 0x78]
            fxch st(1)
            fcomp dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fnstsw ax
            fstp dword ptr [esp + 0x7c]
            test ah, 0x41
            fxch st(2)
            fxch st(1)
            jne L00431243
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [esp + 0x78]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x50]
            jmp L00431255
    L00431243:
            fstp st(0)
            mov dword ptr [esp + 0x4c], 0x3f800000
            mov dword ptr [esp + 0x50], 0
    L00431255:
            fld dword ptr [esp + 0x4c]
            fmul st(0), st(2)
            fld dword ptr [esp + 0x50]
            fmul st(0), st(2)
            lea ecx, [esp + 0x70]
            lea edx, [esp + 0x4c]
            push ecx
            push 0
            faddp st(1), st(0)
            push edx
            xor edx, edx
            mov ecx, edi
            fstp dword ptr [esp + 0x60]
            fstp st(0)
            fstp st(0)
            call SplitCheck
            test eax, eax
            jne L004312ba
    L00431284:
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x84]
            inc eax
            add edx, 4
            add ebx, 0x60
            cmp eax, ecx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x18], ebx
            jl L00430e78
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x70
            ret 4
    L004312ba:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x38], eax
            mov eax, dword ptr [esp + 0x84]
            push ecx
            mov ecx, dword ptr [esp + 0x44]
            lea edx, [esp + 0x3c]
            push 1
            push edx
            mov edx, dword ptr [esp + 0x48]
            push eax
            call ScaleCollisionImpulses
            lea edx, [esp + 0x70]
            mov ecx, edi
            push 1
            call FUN_0042e2e0
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x70
            ret 4
    L004312ff:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x70
            ret 4
            nop
            nop
            nop
            nop
            nop
    }
}
