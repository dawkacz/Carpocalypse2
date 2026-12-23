/* Original assembly of MungePowerupStuff. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004db880
void C2_NAKED C2_HOOK_FASTCALL MungePowerupStuff(undefined4 pArg1) {
    __asm {
            push ebx
            push esi
            push edi
            call GetTotalTime
            mov edi, eax
            mov ecx, edi
            call MungeRepulseRays
            mov esi, offset gRespawn_powerups
            mov bl, 4
    L004db898:
            mov eax, dword ptr [esi]
            test eax, eax
            je L004db8c2
            cmp edi, dword ptr [esi + 8]
            jl L004db8c2
            cmp byte ptr [eax + 0x20], bl
            je L004db8ab
            mov byte ptr [eax + 0x20], bl
    L004db8ab:
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [esi]
            call PipeSinglePowerupRespawn
            mov ecx, dword ptr [esi]
            call DoPowerupRespawnSmash
            mov dword ptr [esi], 0
    L004db8c2:
            add esi, 0xc
            cmp esi, offset gMutant_tail_first_collision_info
            jl L004db898
            pop edi
            pop esi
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
            nop
            nop
            nop
            nop
    }
}
