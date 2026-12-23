/* Original assembly of ComputeCarImpact. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043ace0
float C2_NAKED C2_HOOK_FASTCALL ComputeCarImpact(register tCar_spec* pCar, register int pDelta, float* pOut) {
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            mov esi, edx
            push edi
            mov ecx, dword ptr [ebp + 0x18a4]
            mov eax, dword ptr [ebp + 0xe24]
            add ecx, esi
            mov dword ptr [esp + 0x18], esi
            test eax, eax
            mov dword ptr [ebp + 0x18a4], ecx
            jne L0043b240
            test ebp, ebp
            je L0043b240
            cmp dword ptr [ebp + 0xc], 7
            jl L0043b240
            mov ecx, dword ptr [ebp + 0x18d4]
            test ecx, ecx
            mov dword ptr [esp + 0x14], ecx
            je L0043b240
            mov al, byte ptr [ecx + 0x4b8]
            test al, al
            jne L0043b240
            mov eax, dword ptr [gAusterity_mode]
            test eax, eax
            jne L0043b240
            mov al, byte ptr [ecx + 0x144]
            test al, al
            je L0043ad69
            mov eax, dword ptr [esp + 0x34]
            mov ecx, ebp
            push eax
            call DoCrushNetwork
            fstp dword ptr [esp + 0x14]
            jmp L0043b203
    L0043ad69:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0043ad7b
            cmp eax, 2
            jne L0043b045
    L0043ad7b:
            mov eax, dword ptr [ecx + 0x2b0]
            xor ebx, ebx
            test eax, eax
            jle L0043aef2
            lea edi, [ecx + 0x2b4]
    L0043ad91:
            mov ecx, dword ptr [edi + 0xc]
            test ecx, ecx
            je L0043aeda
            mov edx, dword ptr [edi + 4]
            test edx, edx
            je L0043aeda
            mov eax, dword ptr [edx + 0x60]
            test eax, eax
            je L0043aeda
            mov esi, dword ptr [eax]
            test esi, esi
            je L0043aeda
            mov esi, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [ecx + 8]
            fld dword ptr [ecx + 0xc]
            lea eax, [eax + eax*4]
            fld dword ptr [esi + eax*8]
            fld dword ptr [esi + eax*8 + 4]
            fld dword ptr [esi + eax*8 + 8]
            lea eax, [esi + eax*8]
            fld dword ptr [ecx + 0x14]
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(1)
            fsub dword ptr [ecx + 0x10]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gCrushReattachDistanceSquared]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0043aeda
            xor eax, eax
            mov ax, word ptr [ecx + 0xa]
            fld dword ptr [ecx + 0x18]
            lea eax, [eax + eax*4]
            fld dword ptr [esi + eax*8]
            fld dword ptr [esi + eax*8 + 4]
            fld dword ptr [esi + eax*8 + 8]
            lea eax, [esi + eax*8]
            fld dword ptr [ecx + 0x20]
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(1)
            fsub dword ptr [ecx + 0x1c]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gCrushReattachDistanceSquared]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0043aeda
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0043aece
            mov ecx, dword ptr [gCount_net_crush_reattach_bit_list]
            xor esi, esi
            xor eax, eax
            test ecx, ecx
            jle L0043aebe
            mov edx, dword ptr [edi]
            mov ecx, offset gNet_crush_reattach_bit_list
    L0043aea7:
            cmp dword ptr [ecx], edx
            je L0043aeb9
            inc eax
            add ecx, 0xc
            cmp eax, dword ptr [gCount_net_crush_reattach_bit_list]
            jl L0043aea7
            jmp L0043aebe
    L0043aeb9:
            mov esi, 1
    L0043aebe:
            test esi, esi
            jne L0043aeda
            mov edx, dword ptr [edi + 8]
            mov ecx, ebp
            call FUN_0043b250
            jmp L0043aeda
    L0043aece:
            mov ecx, dword ptr [edi]
            push 0
            push ecx
            mov ecx, ebp
            call ReAttachBit
    L0043aeda:
            mov ecx, dword ptr [esp + 0x14]
            inc ebx
            add edi, 0x14
            cmp ebx, dword ptr [ecx + 0x2b0]
            jl L0043ad91
            mov esi, dword ptr [esp + 0x18]
    L0043aef2:
            mov eax, dword ptr [ecx + 0x270]
            xor ebx, ebx
            test eax, eax
            jle L0043b03a
            lea edi, [ecx + 0x27c]
    L0043af08:
            mov ecx, dword ptr [edi + 4]
            test ecx, ecx
            je L0043b022
            mov edx, dword ptr [edi - 4]
            test edx, edx
            je L0043b022
            mov eax, dword ptr [edx + 0x60]
            test eax, eax
            je L0043b022
            mov esi, dword ptr [eax]
            test esi, esi
            je L0043b022
            mov esi, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [ecx + 8]
            fld dword ptr [ecx + 0xc]
            lea eax, [eax + eax*4]
            fld dword ptr [esi + eax*8]
            fld dword ptr [esi + eax*8 + 4]
            fld dword ptr [esi + eax*8 + 8]
            lea eax, [esi + eax*8]
            fld dword ptr [ecx + 0x14]
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(1)
            fsub dword ptr [ecx + 0x10]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gCrushReattachDistanceSquared]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0043b022
            xor eax, eax
            mov ax, word ptr [ecx + 0xa]
            fld dword ptr [ecx + 0x18]
            lea eax, [eax + eax*4]
            fld dword ptr [esi + eax*8]
            fld dword ptr [esi + eax*8 + 4]
            fld dword ptr [esi + eax*8 + 8]
            lea eax, [esi + eax*8]
            fld dword ptr [ecx + 0x20]
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(1)
            fsub dword ptr [ecx + 0x1c]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gCrushReattachDistanceSquared]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0043b022
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0043b014
            mov edx, dword ptr [edi]
            mov ecx, ebp
            call FUN_0043b250
            jmp L0043b022
    L0043b014:
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [edi - 8]
            push ecx
            push eax
            mov ecx, ebp
            call ReAttachBit
    L0043b022:
            mov ecx, dword ptr [esp + 0x14]
            inc ebx
            add edi, 0x14
            cmp ebx, dword ptr [ecx + 0x270]
            jl L0043af08
            mov esi, dword ptr [esp + 0x18]
    L0043b03a:
            mov ecx, dword ptr [ebp + 0x18d4]
            call MungeDetachLists
    L0043b045:
            mov eax, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x18], esi
            mov dword ptr [esp + 0x1c], 0
            lea edx, [esp + 0x20]
            fild qword ptr [esp + 0x18]
            mov dword ptr [eax], 0
            mov ecx, dword ptr [ebp + 8]
            push edx
            mov edx, offset FUN_0043b400
            fmul dword ptr [gCrushRepairStepFactor]
            mov dword ptr [esp + 0x24], ebp
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x30], 0
            fstp dword ptr [esp + 0x28]
            call PhysicsObjectRecurse
            mov ecx, ebp
            mov eax, dword ptr [esp + 0x24]
            push eax
            call SmoothCarCrushShapePoints
            xor esi, esi
            mov ebx, dword ptr [esp + 0x14]
            mov eax, dword ptr [ebx + 0x2b0]
            test eax, eax
            jle L0043b0cc
            lea edi, [ebx + 0x2b4]
    L0043b0ad:
            lea ecx, [esp + 0x20]
            mov edx, offset FUN_0043b2e0
            push ecx
            mov ecx, dword ptr [edi]
            call DRActorEnumRecurse
            mov eax, dword ptr [ebx + 0x2b0]
            inc esi
            add edi, 0x14
            cmp esi, eax
            jl L0043b0ad
    L0043b0cc:
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gCrushZero]
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x14], edx
            fnstsw ax
            test ah, 0x40
            je L0043b203
            mov ecx, ebp
            call RepairAllSmashes
            mov ecx, ebp
            call TotallyRepairCarCollisionShapes
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0043b10e
            cmp eax, 2
            jne L0043b17e
            mov ecx, ebp
            call FUN_0043b2a0
            jmp L0043b17e
    L0043b10e:
            mov eax, dword ptr [ebx + 0x2b0]
            xor edi, edi
            test eax, eax
            jle L0043b13d
            lea esi, [ebx + 0x2b8]
    L0043b120:
            mov eax, dword ptr [esi - 4]
            mov edx, dword ptr [esi]
            push 0
            push eax
            mov ecx, ebp
            call ReAttachBit
            mov eax, dword ptr [ebx + 0x2b0]
            inc edi
            add esi, 0x14
            cmp edi, eax
            jl L0043b120
    L0043b13d:
            mov eax, dword ptr [ebx + 0x270]
            xor edi, edi
            cmp eax, edi
            mov dword ptr [ebx + 0x2b0], edi
            jle L0043b174
            lea esi, [ebx + 0x274]
    L0043b155:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi]
            push ecx
            push edx
            mov edx, dword ptr [esi + 4]
            mov ecx, ebp
            call ReAttachBit
            mov eax, dword ptr [ebx + 0x270]
            inc edi
            add esi, 0x14
            cmp edi, eax
            jl L0043b155
    L0043b174:
            mov dword ptr [ebx + 0x270], 0
    L0043b17e:
            mov ecx, dword ptr [ebp + 0xe0c]
            push ebp
            mov edx, offset MakeCarModelsMaterialsSingleSided
            call DRActorEnumRecurse
            mov edx, ebp
            xor ecx, ecx
            call PipeSingleDSModel
            mov eax, dword ptr [esp + 0x34]
            xor ecx, ecx
            mov dword ptr [gCount_toggled_doors], ecx
            mov dword ptr [gCount_crush_detach_list], ecx
            fld dword ptr [eax]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            je L0043b1fb
            cmp dword ptr [gNet_mode], ecx
            je L0043b1d1
            cmp dword ptr [ebx + 0x270], ecx
            jg L0043b1fb
            cmp dword ptr [ebx + 0x2b0], ecx
            jg L0043b1fb
    L0043b1d1:
            mov ecx, dword ptr [ebp + 8]
            push ebp
            mov edx, offset BattenDownTheObjects
            call PhysicsObjectRecurse
            cmp dword ptr [ebp + 0xc], 8
            jne L0043b1ef
            add dword ptr [ebp + 0x18a4], 0x186a0
    L0043b1ef:
            mov dword ptr [ebp + 0xe24], 1
            jmp L0043b203
    L0043b1fb:
            mov dword ptr [esp + 0x14], 0x34000000
    L0043b203:
            mov ecx, ebp
            call SwapShapesIfPossible
            test eax, eax
            je L0043b232
            cmp dword ptr [ebp + 0xc], 8
            jne L0043b232
            mov ecx, 6
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
    L0043b232:
            fld dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 4
    L0043b240:
            fld dword ptr [gCrushZero]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 4
    }
}
