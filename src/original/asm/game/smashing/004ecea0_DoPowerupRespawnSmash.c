/* Original assembly of DoPowerupRespawnSmash. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ecea0
void C2_NAKED C2_HOOK_FASTCALL DoPowerupRespawnSmash(br_actor *pActor) {
    __asm {
            push ecx
            mov eax, dword ptr [gPowerup_respawn_sound_count]
            push esi
            test eax, eax
            push edi
            mov esi, ecx
            je L004ecef5
            push 0x10000
            mov edx, 0x12000
            mov ecx, 0xe000
            call IRandomBetween
            mov ecx, dword ptr [gPowerup_respawn_sound_count]
            push eax
            push 0xff
            push 1
            lea eax, [esi + 0x50]
            push offset gZero_v__car
            lea edx, [ecx - 1]
            push eax
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [eax*4 + gPowerup_respawn_sound_ids]
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
    L004ecef5:
            mov edi, dword ptr [esi + 0x18]
            mov eax, dword ptr [gPed_676914]
            mov edx, dword ptr [gYon_squared]
            add edi, 0x34
            test eax, eax
            mov dword ptr [esp + 8], edx
            jne L004ecf1d
            mov eax, edx
            lea ecx, [esi + 0x50]
            push eax
            call PointOutOfSight
            test eax, eax
            jne L004ecf35
    L004ecf1d:
            mov eax, dword ptr [gPowerup_respawn_explosion]
            test eax, eax
            je L004ecf35
            push 0
            push edi
            mov edx, esi
            mov ecx, offset gPowerup_respawn_explosion
            call Explode
    L004ecf35:
            mov eax, dword ptr [gPowerup_respawn_material]
            test eax, eax
            je L004ecf96
            mov ecx, dword ptr [gPowerup_respawn_field_0x50]
            mov edx, dword ptr [gPowerup_respawn_field_0x4c]
            push ecx
            mov ecx, dword ptr [gPowerup_respawn_field_0x44]
            push eax
            mov eax, dword ptr [gPowerup_respawn_field_0x48]
            push edx
            mov edx, dword ptr [gPowerup_respawn_field_0x40]
            push eax
            mov eax, dword ptr [gPowerup_respawn_size]
            push ecx
            mov ecx, dword ptr [gPowerup_respawn_grow_size_max]
            push edx
            mov edx, dword ptr [gPowerup_respawn_grow_size_min]
            push eax
            mov eax, dword ptr [gPowerup_respawn_full_size_max]
            push ecx
            mov ecx, dword ptr [gPowerup_respawn_full_size_min]
            push edx
            mov edx, dword ptr [gPowerup_respawn_spill_time_offset]
            push eax
            mov eax, dword ptr [esi + 0x18]
            push ecx
            push edx
            push eax
            mov edx, esi
            xor ecx, ecx
            call QueueOilSpill2
    L004ecf96:
            pop edi
            pop esi
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
