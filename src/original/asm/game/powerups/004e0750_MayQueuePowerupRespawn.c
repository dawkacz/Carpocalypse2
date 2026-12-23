/* Original assembly of MayQueuePowerupRespawn. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e0750
void C2_NAKED C2_HOOK_FASTCALL MayQueuePowerupRespawn(int pPowerup_index, br_actor* actor) {
    __asm {
            push esi
            test edx, edx
            je L004e07c1
            mov eax, dword ptr [gRace_powerup_respawn_bools]
            cmp byte ptr [ecx + eax], 0
            je L004e07c1
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004e0775
            mov eax, dword ptr [gCurrent_net_game]
            mov esi, dword ptr [eax + 0x50]
            test esi, esi
            je L004e07c1
    L004e0775:
            xor esi, esi
            mov eax, offset gRespawn_powerups
    L004e077c:
            cmp dword ptr [eax], 0
            je L004e078e
            add eax, 0xc
            inc esi
            cmp eax, offset gMutant_tail_first_collision_info
            jl L004e077c
            pop esi
            ret
    L004e078e:
            lea esi, [esi + esi*2]
            shl esi, 2
            mov dword ptr [esi + gRespawn_powerups], edx
            mov dword ptr [esi + gRespawn_powerups+0x4], ecx
            call GetTotalTime
            mov ecx, eax
            mov eax, dword ptr [gPickup_respawn_max_extra_time_ms]
            cdq
            sub eax, edx
            mov edx, dword ptr [gPickup_respawn_min_time_ms]
            sar eax, 1
            add edx, ecx
            add eax, edx
            mov dword ptr [esi + gRespawn_powerups+0x8], eax
    L004e07c1:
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
    }
}
