/* Original assembly of RightInventory. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004daa00
void C2_NAKED C2_HOOK_FASTCALL RightInventory(void) {
    __asm {
            push ebp
            call GetTotalTime
            add eax, 0xbb8
            xor ebp, ebp
            mov dword ptr [gInventory_timeout], eax
            mov eax, dword ptr [gInventory_selected]
            cmp eax, ebp
            mov dword ptr [gInventory_cycling], 1
            jl L004dab71
            push edi
            push esi
            push ebx
            mov ebx, eax
    L004daa2e:
            dec ebx
            jns L004daa36
            mov ebx, 0x13
    L004daa36:
            cmp dword ptr [ebx*4 + gInventory], ebp
            jl L004dab66
            mov ecx, dword ptr [eax*4 + gInventory]
            mov edx, dword ptr [gPowerup_array]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [edx + ecx*4 + 0x34]
            cmp eax, ebp
            lea esi, [edx + ecx*4]
            jl L004daa74
            cmp dword ptr [gINT_006a0a6c], ebp
            je L004dab55
    L004daa74:
            cmp dword ptr [esi + 4], ebp
            je L004daa87
            mov eax, dword ptr [esi + 0x40]
            cmp eax, ebp
            je L004daa87
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call eax
    L004daa87:
            test byte ptr [esi + 0x38], 0x80
            je L004daa97
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call ARPowerupLose
    L004daa97:
            cmp dword ptr [gNet_mode], ebp
            je L004daae5
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov ecx, eax
            mov edx, esi
            push ebp
            mov dword ptr [ecx + 0x28], 2
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [ecx + 0x1c], eax
            mov edi, dword ptr [gPowerup_array]
            sub edx, edi
            mov eax, 0x2fa0be83
            imul edx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [ecx + 0x20], edx
            mov edx, ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetGuaranteedSendMessageToAllPlayers
    L004daae5:
            mov edx, dword ptr [gPowerup_array]
            mov ecx, esi
            sub ecx, edx
            mov eax, 0x2fa0be83
            imul ecx
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [edx*4 + gProgram_state+0x17bc], ebp
            mov eax, dword ptr [esi + 0x34]
            cmp eax, ebp
            jne L004dab52
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004dab52
            mov ecx, offset gPickedup_powerups
    L004dab1f:
            cmp esi, dword ptr [ecx]
            je L004dab2d
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004dab1f
            jmp L004dab52
    L004dab2d:
            lea edi, [eax + eax*4]
            shl edi, 2
            mov dword ptr [edi + gPickedup_powerups+0x4], 3
            mov dword ptr [edi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [edi + gPickedup_powerups+0xc], eax
    L004dab52:
            mov dword ptr [esi + 4], ebp
    L004dab55:
            mov eax, ebx
            mov dword ptr [gINT_006a0a5c], 1
            mov dword ptr [gInventory_selected], eax
    L004dab66:
            cmp ebx, eax
            jne L004daa2e
            pop ebx
            pop esi
            pop edi
    L004dab71:
            pop ebp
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
