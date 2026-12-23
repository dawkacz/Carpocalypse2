/* Original assembly of DisposeCharacterInstances. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040b2e0
void C2_NAKED C2_HOOK_FASTCALL DisposeCharacterInstances(void) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov edi, offset gPed_remaps
    L0040b2e9:
            mov esi, dword ptr [edi]
            test esi, esi
            je L0040b30e
            mov eax, dword ptr [esi + 0x2c]
            test eax, eax
            je L0040b2ff
            push eax
            call BrMemFree
            add esp, 4
    L0040b2ff:
            push esi
            call BrMemFree
            add esp, 4
            mov dword ptr [edi], 0
    L0040b30e:
            add edi, 4
            cmp edi, offset gPed_personalities
            jl L0040b2e9
            mov esi, offset gPed_personalities
    L0040b31e:
            mov ecx, dword ptr [esi]
            test ecx, ecx
            je L0040b32f
            call DisposePedPersonality
            mov dword ptr [esi], 0
    L0040b32f:
            add esi, 4
            cmp esi, offset gPed_sin_table
            jl L0040b31e
            mov ebp, offset gPed_moves
    L0040b33f:
            mov esi, dword ptr [ebp]
            test esi, esi
            je L0040b394
            xor ebx, ebx
            cmp word ptr [esi + 0x28], bx
            jle L0040b370
            xor edi, edi
    L0040b350:
            mov eax, dword ptr [esi + 0x4c]
            mov eax, dword ptr [edi + eax + 0x30]
            test eax, eax
            je L0040b364
            push eax
            call BrMemFree
            add esp, 4
    L0040b364:
            movsx ecx, word ptr [esi + 0x28]
            inc ebx
            add edi, 0x34
            cmp ebx, ecx
            jl L0040b350
    L0040b370:
            mov eax, dword ptr [esi + 0x4c]
            test eax, eax
            je L0040b380
            push eax
            call BrMemFree
            add esp, 4
    L0040b380:
            test esi, esi
            je L0040b38d
            push esi
            call BrMemFree
            add esp, 4
    L0040b38d:
            mov dword ptr [ebp], 0
    L0040b394:
            add ebp, 4
            cmp ebp, offset gPedestrian_character_cloned_materials
            jl L0040b33f
            mov esi, offset gPed_forms
            xor ebx, ebx
    L0040b3a6:
            mov ecx, dword ptr [esi]
            cmp ecx, ebx
            je L0040b3b3
            call DisposePedForm
            mov dword ptr [esi], ebx
    L0040b3b3:
            add esi, 4
            cmp esi, offset gPed_overall_movement_disabled
            jl L0040b3a6
            mov eax, offset gPed_morphs+0x4
    L0040b3c3:
            mov dword ptr [eax], ebx
            add eax, 0x15c
            cmp eax, offset gMr_blendy
            jl L0040b3c3
            mov eax, dword ptr [gCount_pedestrian_personality_cloned_materials]
            xor edi, edi
            cmp eax, ebx
            jle L0040b404
            mov esi, offset gPedestrian_character_cloned_materials
    L0040b3e1:
            mov edx, dword ptr [esi]
            push edx
            call BrMaterialRemove
            mov eax, dword ptr [esi]
            add esp, 4
            push eax
            call BrMaterialFree
            mov eax, dword ptr [gCount_pedestrian_personality_cloned_materials]
            add esp, 4
            inc edi
            add esi, 4
            cmp edi, eax
            jl L0040b3e1
    L0040b404:
            pop edi
            pop esi
            mov dword ptr [gCount_pedestrian_personality_cloned_materials], ebx
            mov dword ptr [gPed_overall_movement_disabled], ebx
            pop ebp
            pop ebx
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
