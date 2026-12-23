/* Original assembly of RemoveRepulseLinksForCar. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004da910
void C2_NAKED C2_HOOK_FASTCALL RemoveRepulseLinksForCar(tCar_spec* pCar) {
    __asm {
            push esi
            push edi
            mov edi, ecx
            mov esi, offset gRepulse_links
    L004da919:
            cmp dword ptr [esi], 0
            je L004da947
            cmp dword ptr [esi + 0x20], edi
            je L004da928
            cmp dword ptr [esi + 0x24], edi
            jne L004da947
    L004da928:
            mov edx, dword ptr [gNon_track_actor]
            mov dword ptr [esi], 0
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, edx
            jne L004da947
            push eax
            call BrActorRemove
            add esp, 4
    L004da947:
            add esi, 0x28
            cmp esi, offset gRace_powerup_respawn_bools
            jl L004da919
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
    }
}
