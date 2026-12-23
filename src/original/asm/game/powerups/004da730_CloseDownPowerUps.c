/* Original assembly of CloseDownPowerUps. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004da730
void C2_NAKED C2_HOOK_FASTCALL CloseDownPowerUps(void) {
    __asm {
            push ecx
            mov eax, dword ptr [gNumber_of_powerups]
            push ebp
            xor ebp, ebp
            cmp eax, ebp
            mov dword ptr [esp + 4], ebp
            jle L004da860
            mov eax, dword ptr [gPowerup_array]
            push edi
            push esi
            push ebx
            lea edi, [eax + 0x40]
            mov ebx, 2
    L004da755:
            cmp dword ptr [edi - 0x3c], ebp
            je L004da840
            mov eax, dword ptr [edi]
            cmp eax, ebp
            je L004da76c
            mov edx, dword ptr [edi + 0xc]
            lea ecx, [edi - 0x40]
            call eax
    L004da76c:
            test byte ptr [edi - 8], 0x80
            je L004da77d
            mov edx, dword ptr [edi + 0xc]
            lea ecx, [edi - 0x40]
            call ARPowerupLose
    L004da77d:
            cmp dword ptr [gNet_mode], ebp
            je L004da7ca
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov esi, eax
            push ebp
            mov dword ptr [esi + 0x28], ebx
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 0x1c], ecx
            mov eax, dword ptr [gPowerup_array]
            mov ecx, edi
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
    L004da7ca:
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
            jne L004da83d
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004da83d
            mov ecx, offset gPickedup_powerups
    L004da807:
            lea esi, [edi - 0x40]
            cmp esi, dword ptr [ecx]
            je L004da818
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004da807
            jmp L004da83d
    L004da818:
            lea esi, [eax + eax*4]
            shl esi, 2
            mov dword ptr [esi + gPickedup_powerups+0x4], 3
            mov dword ptr [esi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [esi + gPickedup_powerups+0xc], eax
    L004da83d:
            mov dword ptr [edi - 0x3c], ebp
    L004da840:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNumber_of_powerups]
            inc eax
            add edi, 0xac
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004da755
            pop ebx
            pop esi
            pop edi
    L004da860:
            pop ebp
            pop ecx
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
