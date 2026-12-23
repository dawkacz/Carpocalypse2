/* Original assembly of CloseDownPowerUpsForCar. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004def00
void C2_NAKED C2_HOOK_FASTCALL CloseDownPowerUpsForCar(tCar_spec* pCar) {
    __asm {
            sub esp, 8
            push ebp
            xor ebp, ebp
            cmp ecx, ebp
            je L004df061
            cmp dword ptr [ecx + 0xc], 8
            jne L004df061
            mov eax, dword ptr [gNumber_of_powerups]
            mov dword ptr [esp + 4], ebp
            cmp eax, ebp
            jle L004df061
            push edi
            push esi
            push ebx
            xor ebx, ebx
            add ecx, 0x1710
            mov dword ptr [esp + 0x14], ecx
    L004def38:
            cmp dword ptr [ecx], ebp
            je L004df036
            mov eax, dword ptr [gPowerup_array]
            lea esi, [eax + ebx]
            mov al, byte ptr [eax + ebx + 0x38]
            test al, 1
            jne L004df036
            cmp dword ptr [esi + 4], ebp
            je L004def67
            mov eax, dword ptr [esi + 0x40]
            cmp eax, ebp
            je L004def67
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call eax
    L004def67:
            test byte ptr [esi + 0x38], 0x80
            je L004def77
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call ARPowerupLose
    L004def77:
            cmp dword ptr [gNet_mode], ebp
            je L004defc6
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov ecx, eax
            mov eax, 0x2fa0be83
            push ebp
            mov dword ptr [ecx + 0x28], 2
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [ecx + 0x1c], edx
            mov edi, dword ptr [gPowerup_array]
            mov edx, esi
            sub edx, edi
            imul edx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [ecx + 0x20], edx
            mov edx, ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetGuaranteedSendMessageToAllPlayers
    L004defc6:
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
            jne L004df033
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004df033
            mov ecx, offset gPickedup_powerups
    L004df000:
            cmp esi, dword ptr [ecx]
            je L004df00e
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004df000
            jmp L004df033
    L004df00e:
            lea edi, [eax + eax*4]
            shl edi, 2
            mov dword ptr [edi + gPickedup_powerups+0x4], 3
            mov dword ptr [edi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [edi + gPickedup_powerups+0xc], eax
    L004df033:
            mov dword ptr [esi + 4], ebp
    L004df036:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [gNumber_of_powerups]
            inc eax
            add ecx, 4
            add ebx, 0xac
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], ecx
            jl L004def38
            pop ebx
            pop esi
            pop edi
    L004df061:
            pop ebp
            add esp, 8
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
    }
}
