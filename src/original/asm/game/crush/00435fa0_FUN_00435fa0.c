/* Original assembly of FUN_00435fa0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00435fa0
void C2_NAKED C2_HOOK_FASTCALL FUN_00435fa0(tCar_spec* pCar) {
    __asm {
            sub esp, 0x20
            push ebx
            push esi
            push edi
            mov edi, ecx
            mov esi, offset gCrush_panel_ids
    L00435fad:
            mov eax, dword ptr [edi + 0x18d4]
            mov ecx, 1
            mov edx, dword ptr [eax + 0x578]
            call IRandomBetween
            mov dword ptr [esi], eax
            add esi, 4
            cmp esi, offset gMin_force_to_split_XZ_per_tonne
            jl L00435fad
            mov eax, dword ptr [edi + 0xe0c]
            mov ebx, eax
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L00435ffa
    L00435fdf:
            mov esi, dword ptr [ecx]
            push edi
            mov edx, offset PredicateSpamPanel
            call DRActorRecurseWithPredicate
            test eax, eax
            jne L00436164
            test esi, esi
            mov ecx, esi
            jne L00435fdf
    L00435ffa:
            mov eax, dword ptr [ebx + 0x60]
            test eax, eax
            je L00436164
            mov eax, dword ptr [eax + 8]
            test eax, eax
            je L00436164
            mov ecx, dword ptr [eax + 0x34]
            test ecx, ecx
            je L00436164
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 0x20]
            mov eax, offset gCrush_panel_ids
    L00436027:
            cmp dword ptr [eax], ecx
            je L00436037
            add eax, 4
            cmp eax, offset gMin_force_to_split_XZ_per_tonne
            jl L00436027
            jmp L0043603c
    L00436037:
            mov edx, 1
    L0043603c:
            test edx, edx
            je L00436164
            push 0
            mov edx, ebx
            mov ecx, edi
            call DetachBit
            mov esi, eax
            test esi, esi
            je L00436164
            mov eax, dword ptr [edi + 8]
            lea ecx, [esp + 0x20]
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
            lea edx, [esp + 0x18]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fsub dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x34]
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
            jne L004360dd
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L004360f7
    L004360dd:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
            fld dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
    L004360f7:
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
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esi + 0x68]
            fstp dword ptr [esi + 0x6c]
            fxch st(1)
            fstp dword ptr [esi + 0x70]
            mov eax, dword ptr [edi + 8]
            fstp st(0)
            fld dword ptr [eax + 0x68]
            fadd st(0), st(1)
            fstp dword ptr [esi + 0x68]
            mov ecx, dword ptr [edi + 8]
            fstp st(0)
            fld dword ptr [ecx + 0x6c]
            fadd dword ptr [esp + 0xc]
            fstp dword ptr [esi + 0x6c]
            mov edx, dword ptr [edi + 8]
            fld dword ptr [edx + 0x70]
            fadd dword ptr [esp + 0x10]
            fstp dword ptr [esi + 0x70]
    L00436164:
            pop edi
            pop esi
            pop ebx
            add esp, 0x20
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
