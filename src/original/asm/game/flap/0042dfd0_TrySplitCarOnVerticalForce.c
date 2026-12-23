/* Original assembly of TrySplitCarOnVerticalForce. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042dfd0
int C2_NAKED C2_HOOK_FASTCALL TrySplitCarOnVerticalForce(tPhysics_joint_data* pJoint_data, float* pForces, int pCount) {
    __asm {
            sub esp, 0x184
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x194]
            push edi
            mov ebx, edx
            push esi
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x3c], ecx
            call FUN_00430e30
            test eax, eax
            je L0042e007
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x184
            ret 4
    L0042e007:
            cmp esi, 0x28
            mov dword ptr [esp + 0x10], esi
            jle L0042e018
            mov dword ptr [esp + 0x10], 0x28
    L0042e018:
            mov edx, dword ptr [esp + 0x10]
            test edx, edx
            jle L0042e02a
            mov ecx, edx
            xor eax, eax
            lea edi, [esp + 0x54]
            rep stosd
    L0042e02a:
            xor ebp, ebp
            test edx, edx
            mov dword ptr [esp + 0x34], ebp
            jle L0042e2cf
            mov eax, dword ptr [esp + 0x38]
            lea ecx, [esp + 0x58]
            fld dword ptr [esp + 0x20]
            lea esi, [eax + 4]
            mov eax, dword ptr [esp + 0x24]
            lea edx, [esp + 0x54]
            sub ecx, eax
            sub edx, eax
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x40], ecx
            mov dword ptr [esp + 0x3c], edx
            jmp L0042e069
    L0042e065:
            mov edx, dword ptr [esp + 0x3c]
    L0042e069:
            fld dword ptr [ebx]
            fcomp dword ptr [gFLOAT_00589a58]
            fnstsw ax
            test ah, 1
            jne L0042e25c
            cmp dword ptr [edx + ebx], 0
            jne L0042e25c
            mov eax, dword ptr [esi + 4]
            test eax, eax
            jne L0042e25c
            mov eax, dword ptr [esi]
            test eax, eax
            je L0042e25c
            mov edi, dword ptr [eax + 0x23c]
            test edi, edi
            mov dword ptr [esp + 0x2c], edi
            je L0042e25c
            cmp byte ptr [eax + 0x238], 1
            jne L0042e25c
            test edi, edi
            je L0042e25c
            cmp dword ptr [edi + 0xc], 5
            jle L0042e25c
            mov eax, dword ptr [edi + 0x18d4]
            test eax, eax
            je L0042e25c
            mov cl, byte ptr [eax + 0x4b8]
            test cl, cl
            jne L0042e25c
            mov ecx, dword ptr [edi + 0x1b4]
            test ecx, ecx
            jne L0042e25c
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [esp + 0x18], 1
            fld dword ptr [eax + 0x4c0]
            fsub dword ptr [ecx + 0x18]
            fld dword ptr [esi + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fcomp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 1
            je L0042e128
            mov dword ptr [esp + 0x18], 0
            jmp L0042e13f
    L0042e128:
            fstp st(0)
            fld dword ptr [ebx]
            mov dword ptr [esp + 0xf4], ebp
            mov dword ptr [esp + 0x1c], 1
            fst dword ptr [esp + 0x20]
    L0042e13f:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [edx + ebx], 1
            lea edx, [ebp + 1]
            cmp edx, eax
            jge L0042e1f9
            mov eax, dword ptr [esp + 0x40]
            mov edi, dword ptr [esp + 0x24]
            add esi, 0x60
            lea ecx, [eax + ebx]
            mov eax, dword ptr [esp + 0x1c]
            lea ebp, [esp + eax*4 + 0xf4]
            lea eax, [esp + 0x54]
            sub edi, eax
    L0042e174:
            fld dword ptr [edi + ecx]
            fcomp dword ptr [gFLOAT_00589a58]
            fnstsw ax
            test ah, 1
            jne L0042e1da
            cmp dword ptr [ecx], 0
            jne L0042e1da
            mov eax, dword ptr [esi + 4]
            test eax, eax
            jne L0042e1da
            mov eax, dword ptr [esi]
            mov ebx, dword ptr [esp + 0x2c]
            cmp dword ptr [eax + 0x23c], ebx
            jne L0042e1d6
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0042e1d0
            fld dword ptr [esi + 0x14]
            fcomp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 1
            je L0042e1be
            mov dword ptr [esp + 0x18], 0
            jmp L0042e1d0
    L0042e1be:
            mov ebx, dword ptr [esp + 0x1c]
            mov dword ptr [ebp], edx
            fadd dword ptr [edi + ecx]
            inc ebx
            add ebp, 4
            mov dword ptr [esp + 0x1c], ebx
    L0042e1d0:
            mov dword ptr [ecx], 1
    L0042e1d6:
            mov ebx, dword ptr [esp + 0x28]
    L0042e1da:
            mov eax, dword ptr [esp + 0x10]
            inc edx
            add esi, 0x60
            add ecx, 4
            cmp edx, eax
            jl L0042e174
            fst dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x2c]
            mov ebp, dword ptr [esp + 0x34]
    L0042e1f9:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0042e25c
            mov edx, dword ptr [edi + 8]
            mov ecx, dword ptr [edi + 0x18d4]
            fld dword ptr [edi + 0x18d0]
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 0x4bc]
            fmulp st(2), st(0)
            fmul dword ptr [gMin_force_to_split_Y_per_tonne]
            fxch st(1)
            fdivp st(1), st(0)
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x41
            jne L0042e25c
            mov ecx, dword ptr [ecx + 0x4c0]
            lea eax, [esp + 0x44]
            push eax
            push ecx
            push 0
            mov edx, 1
            mov ecx, edi
            fstp st(0)
            call SplitCheck
            test eax, eax
            jne L0042e28c
            fld dword ptr [esp + 0x20]
    L0042e25c:
            mov eax, dword ptr [esp + 0x10]
            inc ebp
            add esi, 0x60
            add ebx, 4
            cmp ebp, eax
            mov dword ptr [esp + 0x34], ebp
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x28], ebx
            jl L0042e065
            fstp st(0)
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x184
            ret 4
    L0042e28c:
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x14]
            lea ecx, [esp + 0xf8]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x44]
            push edx
            mov edx, dword ptr [esp + 0x34]
            call ScaleCollisionImpulses
            lea edx, [esp + 0x44]
            mov ecx, edi
            push 1
            call FUN_0042e2e0
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x184
            ret 4
    L0042e2cf:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x184
            ret 4
            nop
            nop
    }
}
