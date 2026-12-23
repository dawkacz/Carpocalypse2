/* Original assembly of ResetPowerups. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004da630
void C2_NAKED C2_HOOK_FASTCALL ResetPowerups(void) {
    __asm {
            mov ecx, dword ptr [gNet_mode]
            push ebx
            xor ebx, ebx
            xor eax, eax
            cmp ecx, ebx
            mov ecx, dword ptr [gPowerup_respawn_specs]
            setne al
            push esi
            push edi
            mov edx, dword ptr [ecx + eax*4]
            mov eax, dword ptr [gNumber_of_powerups]
            xor ecx, ecx
            cmp eax, ebx
            mov dword ptr [gRace_powerup_respawn_bools], edx
            jle L004da67d
            mov eax, dword ptr [gPowerup_array]
            add eax, 0x28
    L004da664:
            mov dword ptr [eax - 0x24], ebx
            mov dword ptr [eax], 0xffffffff
            mov edx, dword ptr [gNumber_of_powerups]
            inc ecx
            add eax, 0xac
            cmp ecx, edx
            jl L004da664
    L004da67d:
            mov eax, offset gRespawn_powerups
    L004da682:
            mov dword ptr [eax], ebx
            add eax, 0xc
            cmp eax, offset gMutant_tail_first_collision_info
            jl L004da682
            mov ecx, offset gPickedup_powerups+0x10
            mov dl, 1
    L004da695:
            mov eax, dword ptr [ecx]
            cmp eax, ebx
            je L004da69e
            mov byte ptr [eax + 0x20], dl
    L004da69e:
            add ecx, 0x14
            cmp ecx, offset gUnknown_00705b80
            jl L004da695
            mov ecx, 0x14
            or eax, 0xffffffff
            mov edi, offset gInventory
            mov dword ptr [gInventory_selected], 0xffffffff
            rep stosd
            mov dword ptr [gINT_006a0a6c], ebx
            mov dword ptr [gINT_006a0a5c], ebx
            mov dword ptr [gNumber_of_icons], ebx
            mov dword ptr [gDAT_006a0958], ebx
            mov dword ptr [gInventory_cycling], ebx
            mov dword ptr [gInventory_timeout], ebx
            mov dword ptr [gCount_cloaked_cars], ebx
            mov esi, offset gRepulse_links+0xc
    L004da6f1:
            mov edx, dword ptr [gNon_track_actor]
            mov dword ptr [esi - 0xc], ebx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, edx
            jne L004da70c
            push eax
            call BrActorRemove
            add esp, 4
    L004da70c:
            add esi, 0x28
            cmp esi, offset gINT_006a0a5c
            jl L004da6f1
            pop edi
            mov dword ptr [gNext_goody_time], ebx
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
