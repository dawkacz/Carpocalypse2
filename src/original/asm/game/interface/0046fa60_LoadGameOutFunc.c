/* Original assembly of LoadGameOutFunc. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046fa60
int C2_NAKED C2_HOOK_FASTCALL LoadGameOutFunc(tFrontend_spec* pFrontend) {
    __asm {
            push esi
            push edi
            mov edi, offset gFrontend_billboard_actors
    L0046fa67:
            mov esi, dword ptr [edi]
            test esi, esi
            je L0046fae0
            mov eax, dword ptr [esi + 0x1c]
            mov eax, dword ptr [eax + 0x40]
            test eax, eax
            je L0046fa8f
            push eax
            call BrMapRemove
            mov ecx, dword ptr [esi + 0x1c]
            add esp, 4
            mov edx, dword ptr [ecx + 0x40]
            push edx
            call BrPixelmapFree
            add esp, 4
    L0046fa8f:
            mov eax, dword ptr [esi + 0x1c]
            test eax, eax
            je L0046faab
            push eax
            call BrMaterialRemove
            mov eax, dword ptr [esi + 0x1c]
            add esp, 4
            push eax
            call BrMaterialFree
            add esp, 4
    L0046faab:
            mov eax, dword ptr [esi + 0x18]
            test eax, eax
            je L0046fac7
            push eax
            call BrModelRemove
            mov ecx, dword ptr [esi + 0x18]
            add esp, 4
            push ecx
            call BrModelFree
            add esp, 4
    L0046fac7:
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L0046fad7
            push esi
            call BrActorRemove
            add esp, 4
    L0046fad7:
            push esi
            call BrActorFree
            add esp, 4
    L0046fae0:
            add edi, 4
            cmp edi, offset gNet_settings
            jl L0046fa67
            mov edx, dword ptr [gFrontend_menu_camera]
            push edx
            call BrActorFree
            add esp, 4
            mov dword ptr [gFrontend_menu_camera], 0
            call EndSavedGamesList
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbf
            call DRS3StartSound
            xor eax, eax
            pop edi
            pop esi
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
            nop
            nop
            nop
    }
}
