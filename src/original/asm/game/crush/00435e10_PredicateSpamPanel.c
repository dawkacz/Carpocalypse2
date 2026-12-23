/* Original assembly of PredicateSpamPanel. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00435e10
int C2_NAKED C2_HOOK_CDECL PredicateSpamPanel(br_actor* pActor, tCar_spec* pCar) {
    __asm {
            mov edx, dword ptr [esp + 4]
            sub esp, 0x18
            mov eax, dword ptr [edx + 0x60]
            push esi
            test eax, eax
            push edi
            je L00435f8d
            mov eax, dword ptr [eax + 8]
            test eax, eax
            je L00435f8d
            mov ecx, dword ptr [eax + 0x34]
            test ecx, ecx
            je L00435f8d
            xor ecx, ecx
            xor esi, esi
            mov cl, byte ptr [eax + 0x20]
            mov eax, offset gCrush_panel_ids
    L00435e46:
            cmp dword ptr [eax], ecx
            je L00435e56
            add eax, 4
            cmp eax, offset gMin_force_to_split_XZ_per_tonne
            jl L00435e46
            jmp L00435e5b
    L00435e56:
            mov esi, 1
    L00435e5b:
            test esi, esi
            je L00435f8d
            mov edi, dword ptr [esp + 0x28]
            push 0
            mov ecx, edi
            call DetachBit
            mov esi, eax
            test esi, esi
            je L00435f8d
            mov eax, dword ptr [edi + 8]
            lea ecx, [esp + 0x14]
            mov edx, dword ptr [eax]
            add eax, 0x14
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esi + 0x14]
            push eax
            lea edx, [esp + 0xc]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [esp + 0x28]
            add esp, 0xc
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
            jne L00435efe
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L00435f18
    L00435efe:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
            fld dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
    L00435f18:
            fld st(0)
            fxch st(3)
            fmul dword ptr [gFLOAT_00589ac0]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589ac0]
            fxch st(3)
            fmul dword ptr [gFLOAT_00589ac0]
            fxch st(2)
            fadd dword ptr [esi + 0x68]
            fxch st(3)
            fadd dword ptr [esi + 0x6c]
            fxch st(2)
            fadd dword ptr [esi + 0x70]
            fld st(3)
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(3)
            fstp dword ptr [esi + 0x68]
            xor eax, eax
            fstp dword ptr [esi + 0x6c]
            fxch st(1)
            fstp dword ptr [esi + 0x70]
            mov ecx, dword ptr [edi + 8]
            fstp st(0)
            fld dword ptr [ecx + 0x68]
            fadd st(0), st(1)
            fstp dword ptr [esi + 0x68]
            mov edx, dword ptr [edi + 8]
            fstp st(0)
            fld dword ptr [edx + 0x6c]
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [esi + 0x6c]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [ecx + 0x70]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esi + 0x70]
            pop edi
            pop esi
            add esp, 0x18
            ret
    L00435f8d:
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x18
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
    }
}
