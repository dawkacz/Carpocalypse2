/* Original assembly of FUN_004be550. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004be550
C2_NAKED tPhysics_object* C2_HOOK_FASTCALL FUN_004be550(br_vector3* pAngular_delta, br_vector3* pLinear_delta, br_vector3* pAngular_delta_other, br_vector3* pLinear_delta_other, const br_vector3* pImpulse, tPhysics_object* pObject) {
    __asm {
            sub esp, 0x4c
            push ebx
            mov ebx, dword ptr [esp + 0x60]
            push ebp
            mov ebp, edx
            mov eax, dword ptr [ebx + 0x19c]
            push esi
            xor edx, edx
            push edi
            test ah, 8
            mov dword ptr [esp + 0x10], ebp
            mov edi, ecx
            jne L004be58f
            fld dword ptr [ebx + 8]
            mov eax, dword ptr [esp + 0x68]
            fdivr dword ptr [eax]
            fstp dword ptr [edi]
            fld dword ptr [eax + 4]
            fdiv dword ptr [ebx + 0xc]
            fstp dword ptr [edi + 4]
            fld dword ptr [eax + 8]
            fdiv dword ptr [ebx + 0x10]
            fstp dword ptr [edi + 8]
            jmp L004be597
    L004be58f:
            mov dword ptr [edi], edx
            mov dword ptr [edi + 4], edx
            mov dword ptr [edi + 8], edx
    L004be597:
            mov ecx, dword ptr [ebx + 0x1e4]
            cmp ecx, edx
            jne L004be5b9
            push edx
            push edx
            push edx
            push ebp
            call BrVector3SetFloat
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 0x10
    L004be5b9:
            mov esi, dword ptr [ecx + 4]
            mov eax, dword ptr [ebx + 0x230]
            cmp esi, eax
            jne L004be924
            mov eax, dword ptr [ebx + 0x188]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fxch st(2)
            fsub dword ptr [ebx + 0x14]
            fxch st(1)
            fsub dword ptr [ebx + 0x18]
            fxch st(2)
            fsub dword ptr [ebx + 0x1c]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [edi]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x40]
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [edi]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(2)
            fsubp st(3), st(0)
            fld dword ptr [eax + 0x3c]
            fmulp st(3), st(0)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fmul dword ptr [eax + 0x38]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esp + 0x44]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fxch st(2)
            fmul dword ptr [edi]
            fxch st(1)
            fmul dword ptr [edi + 4]
            fxch st(2)
            fmul dword ptr [edi + 8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esp + 0x48]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fmul dword ptr [edi]
            fxch st(1)
            fmul dword ptr [edi + 4]
            fxch st(2)
            fmul dword ptr [edi + 8]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            faddp st(2), st(0)
            add ecx, 8
            lea eax, [esp + 0x44]
            push ecx
            lea ecx, [esp + 0x30]
            faddp st(1), st(0)
            push eax
            push ecx
            fchs
            fstp dword ptr [esp + 0x58]
            call BrMatrix34ApplyV
            fld dword ptr [ebx + 4]
            mov edx, dword ptr [ebx + 0x188]
            add esp, 0xc
            fdivr dword ptr [esp + 0x2c]
            fld dword ptr [edx + 0x38]
            fmul st(0), st(1)
            fstp dword ptr [ebp]
            mov eax, dword ptr [ebx + 0x188]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(1)
            mov eax, dword ptr [esp + 0x64]
            fstp dword ptr [ebp + 4]
            mov ecx, dword ptr [ebx + 0x188]
            fld dword ptr [ecx + 0x40]
            fmul st(0), st(1)
            fstp dword ptr [ebp + 8]
            mov edx, dword ptr [ebx + 0x188]
            fstp st(0)
            fld dword ptr [esi + 4]
            fdivr dword ptr [esp + 0x2c]
            fld dword ptr [edx + 0x44]
            fxch st(1)
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fstp dword ptr [eax]
            mov ecx, dword ptr [ebx + 0x188]
            fld dword ptr [ecx + 0x48]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov edx, dword ptr [ebx + 0x188]
            fld dword ptr [edx + 0x4c]
            fmul st(0), st(1)
            lea ecx, [esp + 0x14]
            mov edx, 3
            sub ecx, edi
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [ebx + 0x188]
            fstp st(0)
            fld dword ptr [eax + 0x20]
            fmul dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 0x24]
            fmul dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [eax + 0x28]
            fmul dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x40]
            fld dword ptr [eax + 0x2c]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [eax + 0x34]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fadd dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fld dword ptr [eax + 0x38]
            fmul dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x3c]
            fmul dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x2c]
            lea eax, [ebx + 8]
            fstp dword ptr [esp + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x28]
            fxch st(4)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(1)
            fadd dword ptr [esp + 0x3c]
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x58]
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp st(0)
    L004be81d:
            fld dword ptr [ecx + edi]
            fdiv dword ptr [eax]
            add eax, 4
            add edi, 4
            dec edx
            fadd dword ptr [edi - 4]
            fstp dword ptr [edi - 4]
            jne L004be81d
            lea eax, [ebx + 0x8c]
            lea ecx, [esp + 0x38]
            push eax
            lea edx, [esp + 0x18]
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov edi, dword ptr [esp + 0x6c]
            add esp, 0xc
            lea eax, [esi + 0x8c]
            lea ecx, [esp + 0x14]
            push eax
            push ecx
            push edi
            call BrMatrix34TApplyV
            mov ebx, dword ptr [ebx + 0x188]
            add esp, 0xc
            mov eax, edi
            lea ecx, [esi + 8]
            fld dword ptr [ebx + 0x44]
            fld dword ptr [ebx + 0x14]
            fld dword ptr [ebx + 0x18]
            fld dword ptr [ebx + 0x1c]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fsub dword ptr [esi + 0x14]
            fxch st(1)
            fsub dword ptr [esi + 0x18]
            fxch st(3)
            fsub dword ptr [esi + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ebx + 0x48]
            fmul dword ptr [esp + 0x2c]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ebx + 0x4c]
            fmul dword ptr [esp + 0x2c]
            fxch st(4)
            fst dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fst dword ptr [esp + 0x28]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x28]
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            fsubp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x14]
            fxch st(4)
            fadd dword ptr [edi]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [edi]
            fsubp st(3), st(0)
            mov edx, 3
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [edi + 4]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fsubp st(2), st(0)
            fstp dword ptr [edi + 4]
            fadd dword ptr [edi + 8]
            fstp dword ptr [edi + 8]
    L004be906:
            fld dword ptr [eax]
            fdiv dword ptr [ecx]
            add ecx, 4
            add eax, 4
            dec edx
            fchs
            fstp dword ptr [eax - 4]
            jne L004be906
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 0x10
    L004be924:
            mov eax, dword ptr [esi + 0x188]
            lea ecx, [ebx + 0x8c]
            push ecx
            lea edx, [esp + 0x3c]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x1c]
            fxch st(2)
            fsub dword ptr [ebx + 0x14]
            fxch st(1)
            fsub dword ptr [ebx + 0x18]
            fxch st(2)
            fsub dword ptr [ebx + 0x1c]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edi]
            fxch st(4)
            fstp dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x4c]
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [edi]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(2)
            fsubp st(3), st(0)
            fld dword ptr [eax + 0x48]
            fmulp st(3), st(0)
            push edi
            push edx
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fmul dword ptr [eax + 0x44]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x50]
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [esi + 0x8c]
            lea ecx, [esp + 0x38]
            lea edx, [esp + 0x14]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov eax, dword ptr [esi + 0x188]
            add esp, 0xc
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            lea ecx, [esp + 0x44]
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp + 0x48]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x4c]
            mov eax, dword ptr [esi + 0x1e4]
            add eax, 8
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esi + 4]
            mov ecx, dword ptr [esi + 0x188]
            mov eax, dword ptr [esp + 0x70]
            fdivr dword ptr [esp + 0x38]
            mov ebp, dword ptr [esp + 0x6c]
            add esp, 0xc
            fld dword ptr [ecx + 0x38]
            fmul st(0), st(1)
            fstp dword ptr [eax]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x3c]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x40]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            mov edx, dword ptr [esi + 0x188]
            fstp st(0)
            fld dword ptr [ebx + 4]
            fdivr dword ptr [esp + 0x2c]
            fld dword ptr [edx + 0x44]
            fxch st(1)
            fchs
            fxch st(1)
            mov eax, dword ptr [esp + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x48]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x4c]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [esi + 0x188]
            fstp st(0)
            fld dword ptr [eax + 0x20]
            fmul dword ptr [esp + 0x30]
            lea eax, [esi + 0x8c]
            push eax
            lea eax, [esp + 0x18]
            fstp dword ptr [ebp]
            mov ecx, dword ptr [esi + 0x188]
            push ebp
            push eax
            fld dword ptr [ecx + 0x24]
            fmul dword ptr [esp + 0x3c]
            fstp dword ptr [ebp + 4]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x28]
            fmul dword ptr [esp + 0x3c]
            fstp dword ptr [ebp + 8]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x2c]
            fmul dword ptr [esp + 0x40]
            fadd dword ptr [ebp]
            fstp dword ptr [ebp]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x30]
            fmul dword ptr [esp + 0x40]
            fadd dword ptr [ebp + 4]
            fstp dword ptr [ebp + 4]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x34]
            fmul dword ptr [esp + 0x40]
            fadd dword ptr [ebp + 8]
            fstp dword ptr [ebp + 8]
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [ebx + 0x8c]
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x38]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov eax, dword ptr [esi + 0x188]
            add esp, 0xc
            fld dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x44]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0x188]
            add ebx, 8
            fld dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x48]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            mov edx, dword ptr [esi + 0x188]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [edx + 0x4c]
            fmul dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(4)
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x38]
            fxch st(3)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fadd dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fsubp st(1), st(0)
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x40]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fsub dword ptr [esi + 0x14]
            fxch st(1)
            fsub dword ptr [esi + 0x18]
            fxch st(3)
            fsub dword ptr [esi + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0x188]
            lea eax, [esp + 0x38]
            fld dword ptr [ecx + 0x3c]
            fmul dword ptr [esp + 0x2c]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            mov edx, dword ptr [esi + 0x188]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edx + 0x40]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fst dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            sub eax, edi
            mov ecx, 3
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [ebp]
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(3)
            fstp dword ptr [ebp]
            fxch st(2)
            fadd dword ptr [ebp + 4]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fsubp st(2), st(0)
            fstp dword ptr [ebp + 4]
            fadd dword ptr [ebp + 8]
            fstp dword ptr [ebp + 8]
    L004becae:
            fld dword ptr [eax + edi]
            fdiv dword ptr [ebx]
            add ebx, 4
            add edi, 4
            dec ecx
            fsubr dword ptr [edi - 4]
            fstp dword ptr [edi - 4]
            jne L004becae
            lea eax, [esi + 8]
            mov ecx, 3
    L004becca:
            fld dword ptr [ebp]
            fdiv dword ptr [eax]
            add eax, 4
            add ebp, 4
            dec ecx
            fstp dword ptr [ebp - 4]
            jne L004becca
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 0x10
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
