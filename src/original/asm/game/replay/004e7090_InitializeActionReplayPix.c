/* Original assembly of InitializeActionReplayPix. replay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e7090
void C2_NAKED C2_HOOK_FASTCALL InitializeActionReplayPix(void) {
    __asm {
            push esi
            xor esi, esi
    L004e7093:
            mov ecx, dword ptr [esi + gReplay_pixie_names]
            call LoadPixelmap
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            mov dword ptr [esi + gReplay_headup_graphics], eax
            mov dl, byte ptr [ecx + 0x2c]
            mov ecx, eax
            call BRPM_convert
            mov edx, dword ptr [esi + gReplay_headup_graphics]
            push edx
            call BrMapAdd
            add esi, 4
            add esp, 4
            cmp esi, 0x2c
            jl L004e7093
            pop esi
            ret
            nop
    }
}
