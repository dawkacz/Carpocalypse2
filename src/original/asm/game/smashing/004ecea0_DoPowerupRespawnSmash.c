/* Original assembly of DoPowerupRespawnSmash. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ecea0
void C2_NAKED C2_HOOK_FASTCALL DoPowerupRespawnSmash(br_actor *pActor) {
    __asm {
            push ecx
            mov eax, dword ptr [gPowerup_respawn_smashable + 0x18]
            push esi
            test eax, eax
            push edi
            mov esi, ecx
            je L004ecef5
            push 0x10000
            mov edx, 0x12000
            mov ecx, 0xe000
            call IRandomBetween
            mov ecx, dword ptr [gPowerup_respawn_smashable + 0x18]
            push eax
            push 0xff
            push 1
            lea eax, [esi + 0x50]
            push offset gZero_v__car
            lea edx, [ecx - 1]
            push eax
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [eax*4 + gPowerup_respawn_smashable + 0x1c]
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
            mov eax, dword ptr [gPowerup_respawn_smashable + 0x23c]
            test eax, eax
            je L004ecf35
            push 0
            push edi
            mov edx, esi
            mov ecx, offset gPowerup_respawn_smashable + 0x23c
            call Explode
    L004ecf35:
            mov eax, dword ptr [gPowerup_respawn_smashable + 0x26c]
            test eax, eax
            je L004ecf96
            mov ecx, dword ptr [gPowerup_respawn_smashable + 0x270]
            mov edx, dword ptr [gPowerup_respawn_smashable + 0x260]
            push ecx
            mov ecx, dword ptr [gPowerup_respawn_smashable + 0x268]
            push eax
            mov eax, dword ptr [gPowerup_respawn_smashable + 0x25c]
            push edx
            mov edx, dword ptr [gPowerup_respawn_smashable + 0x264]
            push eax
            mov eax, dword ptr [gPowerup_respawn_smashable + 0x258]
            push ecx
            mov ecx, dword ptr [gPowerup_respawn_smashable + 0x254]
            push edx
            mov edx, dword ptr [gPowerup_respawn_smashable + 0x250]
            push eax
            mov eax, dword ptr [gPowerup_respawn_smashable + 0x24c]
            push ecx
            mov ecx, dword ptr [gPowerup_respawn_smashable + 0x248]
            push edx
            mov edx, dword ptr [gPowerup_respawn_smashable + 0x244]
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
