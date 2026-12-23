/* Original assembly of PowerupCancel. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dff30
int C2_NAKED C2_HOOK_FASTCALL PowerupCancel(tPowerup* powerup, tCar_spec* car) {
    __asm {
            push ecx
            push ebx
            push ebp
            xor ebp, ebp
            xor eax, eax
            push esi
            cmp edx, ebp
            push edi
            mov dword ptr [esp + 0x10], ecx
            je L004e02a0
            cmp dword ptr [edx + 0xc], 8
            jne L004e02a0
            mov ecx, dword ptr [gNumber_of_powerups]
            xor ebx, ebx
            cmp ecx, ebp
            jle L004e0071
            mov ecx, dword ptr [gPowerup_array]
            lea edi, [ecx + 0x40]
    L004dff68:
            cmp dword ptr [edi - 0x3c], ebp
            je L004e005c
            mov eax, dword ptr [edi]
            cmp eax, ebp
            je L004dff7f
            mov edx, dword ptr [edi + 0xc]
            lea ecx, [edi - 0x40]
            call eax
    L004dff7f:
            test byte ptr [edi - 8], 0x80
            je L004dff90
            mov edx, dword ptr [edi + 0xc]
            lea ecx, [edi - 0x40]
            call ARPowerupLose
    L004dff90:
            cmp dword ptr [gNet_mode], ebp
            je L004dffe1
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov esi, eax
            mov ecx, edi
            push ebp
            mov dword ptr [esi + 0x28], 2
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 0x1c], edx
            mov eax, dword ptr [gPowerup_array]
            sub ecx, eax
            mov eax, 0x2fa0be83
            sub ecx, 0x40
            imul ecx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [esi + 0x20], edx
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, esi
            call NetGuaranteedSendMessageToAllPlayers
    L004dffe1:
            mov esi, dword ptr [gPowerup_array]
            mov ecx, edi
            sub ecx, esi
            mov eax, 0x2fa0be83
            sub ecx, 0x40
            imul ecx
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [edx*4 + gProgram_state+0x17bc], ebp
            mov eax, dword ptr [edi - 0xc]
            cmp eax, ebp
            jne L004e0054
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004e0054
            mov ecx, offset gPickedup_powerups
    L004e001e:
            lea esi, [edi - 0x40]
            cmp esi, dword ptr [ecx]
            je L004e002f
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004e001e
            jmp L004e0054
    L004e002f:
            lea esi, [eax + eax*4]
            shl esi, 2
            mov dword ptr [esi + gPickedup_powerups+0x4], 3
            mov dword ptr [esi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [esi + gPickedup_powerups+0xc], eax
    L004e0054:
            mov dword ptr [edi - 0x3c], ebp
            mov eax, 1
    L004e005c:
            mov ecx, dword ptr [gNumber_of_powerups]
            inc ebx
            add edi, 0xac
            cmp ebx, ecx
            jl L004dff68
    L004e0071:
            mov ecx, dword ptr [gMutant_tail_state]
            mov edi, 2
            cmp ecx, edi
            jne L004e0239
            mov eax, offset gInventory
    L004e0089:
            cmp dword ptr [eax], 0x5f
            jne L004e0094
            mov dword ptr [eax], 0xffffffff
    L004e0094:
            add eax, 4
            cmp eax, offset gFizzle_in
            jl L004e0089
            mov ecx, dword ptr [gMutant_tail_first_collision_info]
            call PHILRemoveFromParentChain
            mov edx, dword ptr [gMutant_tail_first_collision_info]
            push ebp
            push ebp
            mov dword ptr [edx + 0x188], ebp
            mov ecx, dword ptr [gMutant_tail_first_collision_info]
            xor edx, edx
            call PHILAddActiveObject
            mov eax, dword ptr [gMutant_tail_first_collision_info]
            push 0x3ff00000
            push ebp
            push ebp
            push eax
            call PHILSetObjectProperty
            mov ecx, dword ptr [gMutant_tail_first_collision_info]
            add esp, 0x10
            push 1
            push 1
            push ecx
            call PHILSetObjectProperty
            mov edx, dword ptr [gMutant_tail_first_collision_info]
            add esp, 0xc
            push 1
            push 7
            push edx
            call PHILSetObjectProperty
            mov eax, dword ptr [gMutant_tail_first_collision_info]
            add esp, 0xc
            push 1
            push 6
            push eax
            call PHILSetObjectProperty
            mov ecx, dword ptr [gPowerup_array]
            add esp, 0xc
            mov eax, dword ptr [ecx + 0x3f2c]
            lea esi, [ecx + 0x3f28]
            cmp eax, ebp
            je L004e0135
            mov eax, dword ptr [esi + 0x40]
            cmp eax, ebp
            je L004e0135
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call eax
    L004e0135:
            test byte ptr [esi + 0x38], 0x80
            je L004e0145
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call ARPowerupLose
    L004e0145:
            cmp dword ptr [gNet_mode], ebp
            je L004e0190
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov ecx, eax
            mov eax, 0x2fa0be83
            push ebp
            mov dword ptr [ecx + 0x28], edi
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
    L004e0190:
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
            jne L004e01fd
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004e01fd
            mov ecx, offset gPickedup_powerups
    L004e01ca:
            cmp esi, dword ptr [ecx]
            je L004e01d8
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004e01ca
            jmp L004e01fd
    L004e01d8:
            lea edi, [eax + eax*4]
            shl edi, 2
            mov dword ptr [edi + gPickedup_powerups+0x4], 3
            mov dword ptr [edi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [edi + gPickedup_powerups+0xc], eax
    L004e01fd:
            push -1
            push -1
            push 0xff
            mov dword ptr [esi + 4], ebp
            mov ecx, dword ptr [gXXX_outlet]
            push 0xff
            push 1
            mov edx, 0xf3e
            mov dword ptr [gMutant_tail_state], 1
            call DRS3StartSound2
            call GetTotalTime
            mov dword ptr [gINT_00705b70], eax
            mov eax, 1
    L004e0239:
            cmp eax, ebp
            je L004e02a0
            mov ecx, 0x113
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0xbb8
            call NewTextHeadupSlot
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0xeda
            push -1
            push -1
            push 0xff
            push 0xff
            push 1
            call DRS3StartSound2
            mov ebx, dword ptr [gPowerup_array]
            mov eax, 0x2fa0be83
            mov ecx, dword ptr [esp + 0x10]
            sub ecx, ebx
            imul ecx
            mov eax, edx
            sar eax, 5
            mov edx, eax
            shr edx, 0x1f
            add eax, edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004e02a0:
            pop edi
            pop esi
            pop ebp
            or eax, 0xffffffff
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
