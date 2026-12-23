/* Original assembly of MungeEnvironmentalSound. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00456e20
void C2_NAKED C2_HOOK_FASTCALL MungeEnvironmentalSound(void) {
    __asm {
            mov eax, dword ptr [gAmbient_sound]
            test eax, eax
            je L00456e9f
            push esi
            mov eax, offset gEnvironment_sound_sources+0x18
    L00456e2f:
            mov dword ptr [eax], 0
            add eax, 0x1c
            cmp eax, offset gCar_outlet
            jl L00456e2f
            mov eax, dword ptr [gFaded_palette]
            test eax, eax
            jne L00456e5b
            push 1
            xor edx, edx
            mov ecx, offset gCamera_to_world+0x24
            call FindSpecialVolume
            call MungeSoundGenerators
    L00456e5b:
            mov esi, offset gEnvironment_sound_sources+0x10
    L00456e60:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            jne L00456e93
            cmp dword ptr [esi], 0
            je L00456e93
            mov eax, dword ptr [esi - 0x10]
            mov ecx, dword ptr [gCar_outlet]
            push -1
            push -1
            push 0
            push -1
            push -1
            push 0xbf800000
            push eax
            or edx, 0xffffffff
            call S3UpdateSoundSource
            mov dword ptr [esi], 0
    L00456e93:
            add esi, 0x1c
            cmp esi, offset gPedestrians_outlet
            jl L00456e60
            pop esi
    L00456e9f:
            ret
    }
}
