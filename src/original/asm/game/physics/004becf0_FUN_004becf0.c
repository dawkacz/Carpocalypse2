/* Original assembly of FUN_004becf0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004becf0
C2_NAKED tPhysics_object* C2_HOOK_FASTCALL FUN_004becf0(br_vector3* pAngular_delta, br_vector3* pLinear_delta, br_vector3* pAngular_delta_other, br_vector3* pLinear_delta_other, tPhysics_object* pObject) {
    __asm {
            sub esp, 0x48
            push ebx
            mov ebx, dword ptr [esp + 0x58]
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0x230]
            push edi
            mov edi, ecx
            mov ebp, edx
            mov ecx, dword ptr [ebx + 0x1e4]
            mov esi, dword ptr [ecx + 4]
            cmp esi, eax
            jne L004bf094
            mov eax, dword ptr [ebx + 0x188]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 8]
            fxch st(2)
            fsub dword ptr [ebx + 0x18]
            fxch st(1)
            fsub dword ptr [ebx + 0x1c]
            fxch st(2)
            fsub dword ptr [ebx + 0x14]
            fld dword ptr [edi + 8]
            fld dword ptr [edi + 4]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [edi]
            fld dword ptr [edi + 4]
            fmul dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [edi]
            fld dword ptr [edi + 8]
            fmul dword ptr [esp + 0x20]
            fsubp st(5), st(0)
            fxch st(4)
            fadd dword ptr [ebp]
            fstp dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fadd dword ptr [ebp + 4]
            fxch st(1)
            fadd dword ptr [ebp + 8]
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fxch st(4)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fchs
            fstp dword ptr [esp + 0x40]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fxch st(2)
            fmul dword ptr [edi]
            fxch st(1)
            fmul dword ptr [edi + 8]
            fxch st(2)
            fmul dword ptr [edi + 4]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            add ecx, 8
            push ecx
            lea ecx, [esp + 0x38]
            fchs
            fstp dword ptr [esp + 0x48]
            fstp st(0)
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [edi + 4]
            fld dword ptr [eax + 0x34]
            fxch st(3)
            fmul dword ptr [edi]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [edi + 8]
            lea eax, [esp + 0x44]
            push eax
            push ecx
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esp + 0x54]
            call BrMatrix34ApplyV
            fld dword ptr [ebx + 4]
            mov edx, dword ptr [ebx + 0x188]
            add esp, 0xc
            fdivr dword ptr [esp + 0x34]
            fld dword ptr [edx + 0x38]
            fmul st(0), st(1)
            fadd dword ptr [ebp]
            fstp dword ptr [ebp]
            mov eax, dword ptr [ebx + 0x188]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(1)
            fadd dword ptr [ebp + 4]
            fstp dword ptr [ebp + 4]
            mov ecx, dword ptr [ebx + 0x188]
            fld dword ptr [ecx + 0x40]
            fmul st(0), st(1)
            fadd dword ptr [ebp + 8]
            fstp dword ptr [ebp + 8]
            mov edx, dword ptr [ebx + 0x188]
            fstp st(0)
            fld dword ptr [esi + 4]
            fdivr dword ptr [esp + 0x34]
            fld dword ptr [edx + 0x44]
            fxch st(1)
            fchs
            fxch st(1)
            fmul st(0), st(1)
            mov eax, dword ptr [esp + 0x60]
            fstp dword ptr [eax]
            mov ecx, dword ptr [ebx + 0x188]
            fld dword ptr [ecx + 0x48]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov edx, dword ptr [ebx + 0x188]
            fld dword ptr [edx + 0x4c]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [ebx + 0x188]
            fstp st(0)
            fld dword ptr [eax + 0x20]
            fmul dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x24]
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x28]
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax + 0x2c]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [esp + 0x3c]
            fadd dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x34]
            fmul dword ptr [esp + 0x3c]
            fadd dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax + 0x38]
            fmul dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x3c]
            fmul dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(4)
            fsubp st(1), st(0)
            fxch st(3)
            fsubp st(2), st(0)
            fxch st(2)
            fst dword ptr [esp + 0x54]
            fadd dword ptr [esp + 0x30]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            lea ecx, [esp + 0x10]
            lea eax, [ebx + 8]
            fstp dword ptr [esp + 0x18]
            sub ecx, edi
            mov edx, 3
            fstp dword ptr [esp + 0x10]
    L004bef8d:
            fld dword ptr [ecx + edi]
            fdiv dword ptr [eax]
            add eax, 4
            add edi, 4
            dec edx
            fadd dword ptr [edi - 4]
            fstp dword ptr [edi - 4]
            jne L004bef8d
            lea eax, [ebx + 0x8c]
            lea ecx, [esp + 0x28]
            push eax
            lea edx, [esp + 0x14]
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov edi, dword ptr [esp + 0x68]
            add esp, 0xc
            lea eax, [esi + 0x8c]
            lea ecx, [esp + 0x10]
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
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esi + 0x14]
            fxch st(1)
            fsub dword ptr [esi + 0x18]
            fxch st(3)
            fsub dword ptr [esi + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ebx + 0x48]
            fmul dword ptr [esp + 0x34]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ebx + 0x4c]
            fmul dword ptr [esp + 0x34]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x24]
            fxch st(5)
            fstp dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x24]
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fsubp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fadd dword ptr [edi]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [edi]
            fsubp st(3), st(0)
            mov edx, 3
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [edi + 4]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fsubp st(2), st(0)
            fstp dword ptr [edi + 4]
            fadd dword ptr [edi + 8]
            fstp dword ptr [edi + 8]
    L004bf076:
            fld dword ptr [eax]
            fdiv dword ptr [ecx]
            add ecx, 4
            add eax, 4
            dec edx
            fchs
            fstp dword ptr [eax - 4]
            jne L004bf076
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret 0xc
    L004bf094:
            mov eax, dword ptr [esi + 0x188]
            lea edx, [esp + 0x28]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fsub dword ptr [ebx + 0x18]
            fld dword ptr [eax + 0x1c]
            fxch st(2)
            fsub dword ptr [ebx + 0x14]
            fxch st(2)
            fsub dword ptr [ebx + 0x1c]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fld dword ptr [edi + 4]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [edi]
            fld dword ptr [edi + 8]
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fadd dword ptr [ebp]
            fxch st(1)
            fmul dword ptr [edi]
            fsubp st(3), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fadd dword ptr [ebp + 4]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [eax + 0x44]
            fxch st(1)
            fadd dword ptr [ebp + 8]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [eax + 0x48]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            lea eax, [ebx + 0x8c]
            push eax
            push edi
            faddp st(1), st(0)
            push edx
            fstp dword ptr [esp + 0x4c]
            fstp st(0)
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [esi + 0x8c]
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x10]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov eax, dword ptr [esi + 0x188]
            add esp, 0xc
            lea ecx, [esp + 0x40]
            lea edx, [esp + 0x34]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x44]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x48]
            mov eax, dword ptr [esi + 0x1e4]
            add eax, 8
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esi + 4]
            mov ecx, dword ptr [esi + 0x188]
            mov eax, dword ptr [esp + 0x6c]
            fdivr dword ptr [esp + 0x40]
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
            fstp st(0)
            fld dword ptr [ebx + 4]
            fdivr dword ptr [esp + 0x34]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x44]
            fxch st(1)
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fadd dword ptr [ebp]
            fstp dword ptr [ebp]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x48]
            fmul st(0), st(1)
            fadd dword ptr [ebp + 4]
            fstp dword ptr [ebp + 4]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x4c]
            fmul st(0), st(1)
            lea ecx, [esp + 0x10]
            fadd dword ptr [ebp + 8]
            fstp dword ptr [ebp + 8]
            mov edx, dword ptr [esi + 0x188]
            mov ebp, dword ptr [esp + 0x5c]
            fstp st(0)
            fld dword ptr [edx + 0x20]
            fmul dword ptr [esp + 0x38]
            fstp dword ptr [ebp]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x24]
            fmul dword ptr [esp + 0x38]
            lea eax, [esi + 0x8c]
            push eax
            push ebp
            fstp dword ptr [ebp + 4]
            mov edx, dword ptr [esi + 0x188]
            push ecx
            fld dword ptr [edx + 0x28]
            fmul dword ptr [esp + 0x44]
            fstp dword ptr [ebp + 8]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x2c]
            fmul dword ptr [esp + 0x48]
            fadd dword ptr [ebp]
            fstp dword ptr [ebp]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x30]
            fmul dword ptr [esp + 0x48]
            fadd dword ptr [ebp + 4]
            fstp dword ptr [ebp + 4]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x34]
            fmul dword ptr [esp + 0x48]
            fadd dword ptr [ebp + 8]
            fstp dword ptr [ebp + 8]
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [ebx + 0x8c]
            lea ecx, [esp + 0x10]
            lea edx, [esp + 0x28]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x44]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi + 0x188]
            lea eax, [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fld dword ptr [ecx + 0x48]
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            mov edx, dword ptr [esi + 0x188]
            add esp, 0xc
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [edx + 0x4c]
            fmul dword ptr [esp + 0x34]
            add ebx, 8
            sub eax, edi
            fstp dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            mov ecx, 3
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fsubp st(1), st(0)
            fadd dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x30]
    L004bf38e:
            fld dword ptr [eax + edi]
            fdiv dword ptr [ebx]
            add ebx, 4
            add edi, 4
            dec ecx
            fsubr dword ptr [edi - 4]
            fstp dword ptr [edi - 4]
            jne L004bf38e
            mov ecx, dword ptr [esi + 0x188]
            lea eax, [esi + 8]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esi + 0x14]
            fxch st(1)
            fsub dword ptr [esi + 0x18]
            fxch st(3)
            fsub dword ptr [esi + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x3c]
            fmul dword ptr [esp + 0x34]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov edx, dword ptr [esi + 0x188]
            mov ecx, 3
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [edx + 0x40]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [ebp]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(3)
            fstp dword ptr [ebp]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [ebp + 4]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fsubp st(2), st(0)
            fstp dword ptr [ebp + 4]
            fst dword ptr [esp + 0x18]
            fadd dword ptr [ebp + 8]
            fstp dword ptr [ebp + 8]
    L004bf469:
            fld dword ptr [ebp]
            fdiv dword ptr [eax]
            add eax, 4
            add ebp, 4
            dec ecx
            fstp dword ptr [ebp - 4]
            jne L004bf469
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret 0xc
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
