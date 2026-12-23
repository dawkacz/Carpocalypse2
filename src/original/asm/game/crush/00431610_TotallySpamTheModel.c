/* Original assembly of TotallySpamTheModel. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00431610
void C2_NAKED C2_HOOK_FASTCALL TotallySpamTheModel(tCar_spec* pCar_spec, float pDamage) {
    __asm {
            mov eax, dword ptr [gCrush_spam_gate]
            sub esp, 0x8c
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            jne L00431de4
            mov eax, dword ptr [gCrush_deferred]
            test eax, eax
            je L004316b9
            mov edx, dword ptr [gCount_car_damage_crush_list]
            cmp edx, 8
            je L00431de4
            xor ecx, ecx
            test edx, edx
            jle L0043165c
            mov eax, offset gCar_damage_crush_list
    L00431650:
            cmp dword ptr [eax], ebp
            je L00431685
            inc ecx
            add eax, 8
            cmp ecx, edx
            jl L00431650
    L0043165c:
            fld dword ptr [esp + 0xa0]
            mov dword ptr [edx*8 + gCar_damage_crush_list], ebp
            fstp dword ptr [edx*8 + gCar_damage_crush_list+0x4]
            inc edx
            mov dword ptr [gCount_car_damage_crush_list], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
    L00431685:
            fld dword ptr [esp + 0xa0]
            fcomp dword ptr [ecx*8 + gCar_damage_crush_list+0x4]
            fnstsw ax
            test ah, 0x41
            jne L00431de4
            fld dword ptr [esp + 0xa0]
            fstp dword ptr [ecx*8 + gCar_damage_crush_list+0x4]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
    L004316b9:
            mov eax, dword ptr [ebp + 0x18d4]
            test eax, eax
            je L00431de4
            mov ecx, dword ptr [ebp + 0x1b4]
            test ecx, ecx
            jne L00431de4
            mov cl, byte ptr [eax + 0x4b8]
            test cl, cl
            jne L00431de4
            mov cl, byte ptr [eax + 0x144]
            test cl, cl
            jne L00431de4
            mov ecx, dword ptr [gNet_mode]
            test ecx, ecx
            je L0043171b
            mov eax, dword ptr [eax + 0x574]
            push eax
            call srand
            add esp, 4
            call rand
            mov ecx, dword ptr [ebp + 0x18d4]
            mov dword ptr [ecx + 0x574], eax
    L0043171b:
            mov esi, offset gCrush_panel_ids
    L00431720:
            mov edx, dword ptr [ebp + 0x18d4]
            mov ecx, 1
            mov edx, dword ptr [edx + 0x578]
            call IRandomBetween
            mov dword ptr [esi], eax
            add esi, 4
            cmp esi, offset gMin_force_to_split_XZ_per_tonne
            jl L00431720
            mov eax, dword ptr [ebp + 0xe0c]
            mov edi, eax
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L0043176d
    L00431752:
            mov esi, dword ptr [ecx]
            push ebp
            mov edx, offset PredicateSpamPanel
            call DRActorRecurseWithPredicate
            test eax, eax
            jne L004318d7
            test esi, esi
            mov ecx, esi
            jne L00431752
    L0043176d:
            mov eax, dword ptr [edi + 0x60]
            test eax, eax
            je L004318d7
            mov eax, dword ptr [eax + 8]
            test eax, eax
            je L004318d7
            mov ecx, dword ptr [eax + 0x34]
            test ecx, ecx
            je L004318d7
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 0x20]
            mov eax, offset gCrush_panel_ids
    L0043179a:
            cmp dword ptr [eax], ecx
            je L004317aa
            add eax, 4
            cmp eax, offset gMin_force_to_split_XZ_per_tonne
            jl L0043179a
            jmp L004317af
    L004317aa:
            mov edx, 1
    L004317af:
            test edx, edx
            je L004318d7
            push 0
            mov edx, edi
            mov ecx, ebp
            call DetachBit
            mov esi, eax
            test esi, esi
            je L004318d7
            mov eax, dword ptr [ebp + 8]
            lea ecx, [esp + 0x30]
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
            lea edx, [esp + 0x1c]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esp + 0x3c]
            fxch st(1)
            fsub dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x2c]
            fsub dword ptr [esp + 0x44]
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
            jne L00431850
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L0043186a
    L00431850:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
            fld dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
    L0043186a:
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
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esi + 0x68]
            fstp dword ptr [esi + 0x6c]
            fxch st(1)
            fstp dword ptr [esi + 0x70]
            mov eax, dword ptr [ebp + 8]
            fstp st(0)
            fld dword ptr [eax + 0x68]
            fadd st(0), st(1)
            fstp dword ptr [esi + 0x68]
            mov ecx, dword ptr [ebp + 8]
            fstp st(0)
            fld dword ptr [ecx + 0x6c]
            fadd dword ptr [esp + 0x10]
            fstp dword ptr [esi + 0x6c]
            mov edx, dword ptr [ebp + 8]
            fld dword ptr [edx + 0x70]
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x70]
    L004318d7:
            fld dword ptr [esp + 0xa0]
            fmul dword ptr [gMatchFloat_00589ac4]
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov dword ptr [esp + 0x48], 1
            mov dword ptr [esp + 0x98], ecx
            fstp dword ptr [esp + 0x88]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x38]
            fxch st(5)
            fsub dword ptr [gUNK_00589a44]
            mov dword ptr [esp + 0x14], 0xa
            fstp dword ptr [esp + 0x30]
            fxch st(3)
            fsub dword ptr [gUNK_00589a44]
            fxch st(2)
            fsub dword ptr [gUNK_00589a44]
            fxch st(1)
            fsub dword ptr [gUNK_00589a48]
            fxch st(3)
            fsub dword ptr [gUNK_00589a48]
            fxch st(4)
            fsub dword ptr [gUNK_00589a48]
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
    L0043196b:
            mov edx, 5
            xor ecx, ecx
            call IRandomBetween
            mov ecx, eax
            sar ecx, 1
            and eax, 1
            lea esi, [ecx*4]
            je L0043198d
            fld dword ptr [esp + esi + 0x30]
            jmp L00431991
    L0043198d:
            fld dword ptr [esp + esi + 0x3c]
    L00431991:
            fstp dword ptr [esp + esi + 0x4c]
            test eax, eax
            je L0043199f
            fld dword ptr [esp + esi + 0x3c]
            jmp L004319a3
    L0043199f:
            fld dword ptr [esp + esi + 0x30]
    L004319a3:
            lea eax, [ecx + 1]
            mov ecx, 3
            cdq
            fstp dword ptr [esp + esi + 0x8c]
            idiv ecx
            mov edi, edx
            lea esi, [edi*4]
            fld dword ptr [esp + esi + 0x30]
            fld dword ptr [esp + esi + 0x3c]
            fstp dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x10]
            push ebx
            push edx
            call SRandomBetween
            fstp dword ptr [esp + esi + 0x4c]
            mov eax, dword ptr [esp + 0x10]
            push ebx
            push eax
            call SRandomBetween
            lea eax, [edi + 1]
            mov ecx, 3
            cdq
            fstp dword ptr [esp + esi + 0x8c]
            idiv ecx
            lea esi, [edx*4]
            fld dword ptr [esp + esi + 0x30]
            fld dword ptr [esp + esi + 0x3c]
            fstp dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x10]
            push edi
            push ebx
            call SRandomBetween
            fstp dword ptr [esp + esi + 0x4c]
            push edi
            push ebx
            call SRandomBetween
            fstp dword ptr [esp + esi + 0x8c]
            fld dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x8c]
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fsub dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x94]
            fsub dword ptr [esp + 0x54]
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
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
            jne L00431ab1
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
            fstp dword ptr [esp + 0x8c]
            fxch st(1)
            fstp dword ptr [esp + 0x90]
            fstp dword ptr [esp + 0x94]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L00431ada
    L00431ab1:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x8c], 0x3f800000
            mov dword ptr [esp + 0x90], 0
            mov dword ptr [esp + 0x94], 0
    L00431ada:
            mov ecx, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x4c]
            mov eax, dword ptr [esp + 0x50]
            mov esi, dword ptr [ebp + 0x10]
            mov dword ptr [esp + 0x84], ecx
            mov ecx, dword ptr [ebp + 0x18d4]
            test ecx, ecx
            mov dword ptr [esp + 0x7c], edx
            mov dword ptr [esp + 0x80], eax
            je L00431bc9
            mov eax, dword ptr [ebp + 0x1b4]
            test eax, eax
            jne L00431bc9
            mov al, byte ptr [ecx + 0x4b8]
            test al, al
            jne L00431bc9
            fld dword ptr [esp + 0x88]
            fld dword ptr [esp + 0x88]
            fcomp dword ptr [gMax_crush_force]
            lea edx, [esp + 0x48]
            mov dword ptr [esp + 0x18], ebp
            mov dword ptr [esp + 0x1c], edx
            fnstsw ax
            test ah, 0x41
            jne L00431b54
            fstp st(0)
            fld dword ptr [gMax_crush_force]
    L00431b54:
            fild dword ptr [esp + 0x48]
            fdivr st(0), st(1)
            fstp dword ptr [esp + 0x20]
            mov al, byte ptr [ecx + 0x144]
            test al, al
            fstp st(0)
            je L00431b92
            mov ecx, 3
            call ARStartPipingSession
            mov ecx, dword ptr [ebp + 0xe0c]
            lea eax, [esp + 0x18]
            push eax
            push offset CrushCarModelCbfn
            xor edx, edx
            call DRActorEnumRecurseWithSnart
            call AREndPipingSession
            jmp L00431bc9
    L00431b92:
            lea edx, [esp + 0x18]
            mov ecx, ebp
            call InitialiseSpamCrush
            mov ecx, 3
            call ARStartPipingSession
            lea ecx, [esp + 0x18]
            xor edx, edx
            push ecx
            push offset CrushCarActorCbfn
            mov ecx, esi
            call DRActorEnumRecurseWithSnart
            call AREndPipingSession
            mov dword ptr [ebp + 0xe24], 0
    L00431bc9:
            mov eax, dword ptr [esp + 0x14]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0043196b
            mov edx, dword ptr [ebp + 0x18d4]
            mov al, byte ptr [edx + 0x144]
            test al, al
            jne L00431de4
            mov ecx, ebp
            call GetAverageCrushLevel
            cmp eax, 0x4b
            jge L00431de4
            mov eax, dword ptr [ebp + 0x18d4]
            fld dword ptr [eax + 0x4bc]
            fmul dword ptr [gMatchFloat_00589ac8]
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L00431c32
            mov ecx, ebp
            call DeleteFarCrushes
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
    L00431c32:
            mov ecx, dword ptr [ebp + 0x18d4]
            fld dword ptr [ecx + 0x148]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L00431de4
            mov edx, 8
            mov ecx, 1
            call IRandomBetween
            dec eax
            cmp eax, 7
            ja L00431de4
            jmp dword ptr [eax*4 + 0x431df4]
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x18d4]
            mov dword ptr [esp + 0x18], 0
            push 0
            fld dword ptr [eax + 0x34]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [edx + 0x14c]
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 0x38]
            lea ecx, [esp + 0x1c]
            push eax
            push ecx
            push 0
            push 0
            mov edx, 0xe002
            mov ecx, ebp
            call BendCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x18d4]
            mov dword ptr [esp + 0x18], 0
            push 0
            fld dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [edx + 0x14c]
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 0x38]
            lea ecx, [esp + 0x1c]
            push eax
            push ecx
            push 0
            push 0
            mov edx, 0x1ffe
            mov ecx, ebp
            call BendCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x18d4]
            push 0
            lea ecx, [esp + 0x1c]
            fld dword ptr [eax + 0x24]
            fstp dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x20], 0
            fld dword ptr [edx + 0x14c]
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 0x38]
            xor edx, edx
            push eax
            push ecx
            push 0
            push 0xe002
            mov ecx, ebp
            call BendCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x18d4]
            push 0
            lea ecx, [esp + 0x1c]
            fld dword ptr [eax + 0x30]
            fstp dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x20], 0
            fld dword ptr [edx + 0x14c]
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 0x38]
            xor edx, edx
            push eax
            push ecx
            push 0
            push 0x1ffe
            mov ecx, ebp
            call BendCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
            mov eax, dword ptr [ebp + 8]
            mov esi, dword ptr [ebp + 0x18d4]
            push 0
            lea edi, [esp + 0x1c]
            fld dword ptr [eax + 0x24]
            fadd dword ptr [eax + 0x30]
            xor edx, edx
            mov ecx, ebp
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x28]
            fadd dword ptr [eax + 0x34]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x150]
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 0x2c]
            push eax
            push edi
            push 0x1ffe
            push edx
            call BendCar
    L00431de4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
            lea ecx, [ecx]
            _emit 0x6f
            _emit 0x1c
            _emit 0x43
            _emit 0x00
            _emit 0xb9
            _emit 0x1c
            _emit 0x43
            _emit 0x00
            _emit 0x03
            _emit 0x1d
            _emit 0x43
            _emit 0x00
            _emit 0x4d
            _emit 0x1d
            _emit 0x43
            _emit 0x00
            _emit 0x97
            _emit 0x1d
            _emit 0x43
            _emit 0x00
            _emit 0x97
            _emit 0x1d
            _emit 0x43
            _emit 0x00
            _emit 0x97
            _emit 0x1d
            _emit 0x43
            _emit 0x00
            _emit 0x97
            _emit 0x1d
            _emit 0x43
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
