/* Original assembly of FUN_0049cb00. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049cb00
void C2_NAKED C2_HOOK_FASTCALL FUN_0049cb00(tPhysics_object* pObject, br_matrix34* pMatrix, br_matrix34* pParent_matrix) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov eax, dword ptr [esi + 0x188]
            lea ecx, [esp + 0x10]
            lea ebx, [esi + 0x68]
            push edi
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fxch st(2)
            fsub dword ptr [esi + 0x14]
            fxch st(1)
            fsub dword ptr [esi + 0x18]
            fxch st(2)
            fsub dword ptr [esi + 0x1c]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esi + 0x78]
            fxch st(5)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x74]
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(4)
            push ecx
            push ebx
            fsubp st(2), st(0)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            fxch st(4)
            fmul dword ptr [esp + 0x34]
            fxch st(4)
            fsubp st(3), st(0)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            call BrMatrix34ApplyV
            mov ebp, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esi + 0x188]
            add esp, 0xc
            test ebp, ebp
            je L0049ccb6
            fld dword ptr [ecx + 0x1c]
            mov eax, dword ptr [esi + 0x228]
            lea edx, [esp + 0x10]
            fld dword ptr [ecx + 0x18]
            fsub dword ptr [eax + 0x18]
            fxch st(1)
            fsub dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x7c]
            fld dword ptr [eax + 0x78]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            fld dword ptr [ecx + 0x14]
            fsub dword ptr [eax + 0x14]
            fxch st(1)
            fsubp st(2), st(0)
            push edi
            lea ecx, [esp + 0x20]
            push edx
            push ecx
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x7c]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul st(0), st(2)
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x74]
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 0x228]
            mov edx, dword ptr [esi + 0x188]
            add esp, 0xc
            add edx, 8
            fld dword ptr [eax + 0x68]
            fadd dword ptr [esp + 0x1c]
            lea ecx, [esp + 0x10]
            push edi
            push edx
            push ecx
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x6c]
            fadd dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fadd dword ptr [ebx]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x70]
            fadd dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fadd dword ptr [esi + 0x6c]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fadd dword ptr [esi + 0x70]
            fxch st(2)
            fstp dword ptr [ebx]
            fstp dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x70]
            call BrMatrix34ApplyV
            add esp, 0xc
            mov edx, dword ptr [esi + 0x188]
            push ebp
            add edx, 0x14
            lea eax, [esp + 0x20]
            push edx
            push eax
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x1c]
            add esp, 0xc
            fstp dword ptr [edi + 0x24]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x14]
            fstp dword ptr [edi + 0x28]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [edi + 0x2c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 4
    L0049ccb6:
            add ecx, 8
            push edi
            lea edx, [esp + 0x14]
            push ecx
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esi + 0x17c]
            fsub dword ptr [esp + 0x1c]
            add esp, 0xc
            fstp dword ptr [edi + 0x24]
            fld dword ptr [esi + 0x180]
            fsub dword ptr [esp + 0x14]
            fstp dword ptr [edi + 0x28]
            fld dword ptr [esi + 0x184]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [edi + 0x2c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
