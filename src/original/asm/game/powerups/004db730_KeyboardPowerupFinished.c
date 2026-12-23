/* Original assembly of KeyboardPowerupFinished. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004db730
void C2_NAKED C2_HOOK_FASTCALL KeyboardPowerupFinished(tPowerup* pPowerup, int pSelect_new) {
    __asm {
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebp, edx
            mov eax, dword ptr [esi + 0x34]
            test eax, eax
            jl L004db74b
            mov eax, dword ptr [gINT_006a0a6c]
            test eax, eax
            je L004db838
    L004db74b:
            mov eax, dword ptr [esi + 4]
            test eax, eax
            je L004db760
            mov eax, dword ptr [esi + 0x40]
            test eax, eax
            je L004db760
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call eax
    L004db760:
            test byte ptr [esi + 0x38], 0x80
            je L004db770
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call ARPowerupLose
    L004db770:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004db7c0
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov ecx, eax
            mov edx, esi
            push 0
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
    L004db7c0:
            mov edx, dword ptr [gPowerup_array]
            mov ecx, esi
            sub ecx, edx
            mov eax, 0x2fa0be83
            imul ecx
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [edx*4 + gProgram_state+0x17bc], 0
            mov eax, dword ptr [esi + 0x34]
            test eax, eax
            jne L004db831
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            test edx, edx
            jle L004db831
            mov ecx, offset gPickedup_powerups
    L004db7fe:
            cmp esi, dword ptr [ecx]
            je L004db80c
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004db7fe
            jmp L004db831
    L004db80c:
            lea edi, [eax + eax*4]
            shl edi, 2
            mov dword ptr [edi + gPickedup_powerups+0x4], 3
            mov dword ptr [edi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [edi + gPickedup_powerups+0xc], eax
    L004db831:
            mov dword ptr [esi + 4], 0
    L004db838:
            test ebp, ebp
            mov dword ptr [gINT_006a0a5c], 1
            je L004db87c
            mov edx, dword ptr [gInventory_selected]
            or eax, 0xffffffff
            mov dword ptr [gInventory_selected], eax
            xor ecx, ecx
            mov dword ptr [edx*4 + gInventory], eax
            mov eax, offset gInventory
    L004db862:
            cmp dword ptr [eax], 0
            jge L004db876
            add eax, 4
            inc ecx
            cmp eax, offset gFizzle_in
            jl L004db862
            pop edi
            pop esi
            pop ebp
            ret
    L004db876:
            mov dword ptr [gInventory_selected], ecx
    L004db87c:
            pop edi
            pop esi
            pop ebp
            ret
    }
}
