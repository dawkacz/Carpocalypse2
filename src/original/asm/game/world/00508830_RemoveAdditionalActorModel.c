/* Original assembly of RemoveAdditionalActorModel. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00508830
intptr_t C2_NAKED C2_HOOK_CDECL RemoveAdditionalActorModel(br_actor* pActor, void* pArg) {
    __asm {
            mov ecx, dword ptr [gNumber_of_additional_models]
            push esi
            push edi
            xor edi, edi
            test ecx, ecx
            jle L005088a2
            mov esi, dword ptr [esp + 0xc]
            mov eax, offset gAdditional_models
            mov edx, dword ptr [esi + 0x18]
    L0050884a:
            cmp edx, dword ptr [eax]
            je L0050885b
            inc edi
            add eax, 4
            cmp edi, ecx
            jl L0050884a
            xor eax, eax
            pop edi
            pop esi
            ret
    L0050885b:
            push edx
            call BrModelRemove
            mov eax, dword ptr [esi + 0x18]
            add esp, 4
            push eax
            call BrModelFree
            mov eax, dword ptr [gNumber_of_additional_models]
            lea esi, [edi*4 + gAdditional_models+0x4]
            mov ecx, eax
            add esp, 4
            sub ecx, edi
            lea edi, [edi*4 + gAdditional_models]
            lea ecx, [ecx*4 - 4]
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            dec eax
            rep movsb
            mov dword ptr [gNumber_of_additional_models], eax
    L005088a2:
            pop edi
            pop esi
            xor eax, eax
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
    }
}
