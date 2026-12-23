/* Original assembly of GotPowerupEarwig. powerup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d8d40
void C2_NAKED C2_HOOK_FASTCALL GotPowerupEarwig(tCar_spec* pCar, int pIndex, int pMessage, int pSelect_inventory) {
    __asm {
            sub esp, 0x108
            mov eax, dword ptr [gNumber_of_powerups]
            push ebx
            push ebp
            mov ebx, edx
            push esi
            push edi
            cmp ebx, eax
            mov edi, ecx
            mov dword ptr [esp + 0x14], 0xffffffff
            mov eax, ebx
            jge L004d90e7
            shl eax, 3
            mov edx, dword ptr [gPowerup_array]
            sub eax, ebx
            xor ebp, ebp
            lea eax, [eax + eax*2]
            lea ecx, [ebx + eax*2]
            lea eax, [edx + ecx*4]
            mov dword ptr [esp + 0x10], eax
            cmp dword ptr [eax + 0x34], ebp
            je L004d90b9
            mov esi, dword ptr [gCurrent_race+0x98]
            call GetPedCount
            cmp eax, 1
            jge L004d8da6
            mov eax, dword ptr [esp + 0x10]
            test byte ptr [eax + 0x38], 0x40
            jne L004d90f4
    L004d8da6:
            mov eax, dword ptr [gNet_mode]
            cmp eax, ebp
            je L004d8dc1
            mov ecx, dword ptr [esp + 0x10]
            test byte ptr [ecx + 0x38], 2
            jne L004d90f9
            cmp eax, ebp
            jne L004d8dca
    L004d8dc1:
            cmp ebx, 0x61
            je L004d90f9
    L004d8dca:
            call IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense
            test eax, eax
            jne L004d8ddc
            cmp ebx, 0x5b
            je L004d90f4
    L004d8ddc:
            call IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells
            test eax, eax
            jne L004d8df7
            cmp ebx, 0x34
            je L004d90f4
            cmp ebx, 0x60
            je L004d90f4
    L004d8df7:
            call GetHowMuchBloodAndSnotToSmearAbout
            test eax, eax
            jle L004d8e12
            cmp ebx, 4
            je L004d90f4
            cmp ebx, 0x39
            je L004d90f4
    L004d8e12:
            mov edx, dword ptr [esi + 0x1d4]
            xor eax, eax
            cmp edx, ebp
            jle L004d8e34
            mov ecx, dword ptr [esi + 0x1d8]
    L004d8e24:
            cmp ebx, dword ptr [ecx]
            je L004d90f4
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L004d8e24
    L004d8e34:
            mov eax, dword ptr [esp + 0x11c]
            cmp eax, ebp
            je L004d8eec
            cmp eax, 2
            lea ebp, [esp + 0x18]
            jne L004d8e73
            mov eax, dword ptr [esp + 0x10]
            mov ecx, 0xbe
            add eax, 0x50
            push eax
            call GetMiscString
            lea ecx, [esp + 0x1c]
            push eax
            push 0x659b50
            push ecx
            call sprintf
            add esp, 0x10
            jmp L004d8e9b
    L004d8e73:
            mov edx, dword ptr [esp + 0x10]
            or ecx, 0xffffffff
            xor eax, eax
            lea edi, [edx + 0x50]
            lea edx, [esp + 0x18]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
    L004d8e9b:
            mov ecx, dword ptr [esp + 0x10]
            cmp dword ptr [ecx + 0x3c], 0x4dc930
            jne L004d8ed6
            lea edx, [esp + 0x18]
            push offset gMatchData_0065ebec
            push edx
            call strtok
            mov ebp, eax
            mov eax, dword ptr [gFreeze_timer]
            add esp, 8
            test eax, eax
            je L004d8ed6
            push offset gMatchData_0065ebec
            push 0
            call strtok
            add esp, 8
            mov ebp, eax
    L004d8ed6:
            push ebp
            push -4
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            xor ebp, ebp
    L004d8eec:
            xor ecx, ecx
            mov eax, offset gInventory
    L004d8ef3:
            cmp dword ptr [eax], ebx
            je L004d8f04
            add eax, 4
            inc ecx
            cmp eax, offset gFizzle_in
            jl L004d8ef3
            jmp L004d8f08
    L004d8f04:
            mov dword ptr [esp + 0x14], ecx
    L004d8f08:
            mov edi, dword ptr [esp + 0x14]
            cmp edi, ebp
            jge L004d8f48
            xor ecx, ecx
            mov eax, offset gInventory
    L004d8f17:
            cmp dword ptr [eax], ebp
            jl L004d8f28
            add eax, 4
            inc ecx
            cmp eax, offset gFizzle_in
            jl L004d8f17
            jmp L004d8f35
    L004d8f28:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x14], ecx
            mov edi, ecx
            mov dword ptr [eax + 0x30], ebp
    L004d8f35:
            cmp edi, ebp
            jge L004d8f48
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 8
    L004d8f48:
            mov edx, dword ptr [gInventory_selected]
            cmp edi, edx
            je L004d9083
            cmp edx, ebp
            jl L004d9083
            mov ecx, dword ptr [edx*4 + gInventory]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gPowerup_array]
            lea esi, [eax + ecx*4]
            mov eax, dword ptr [eax + ecx*4 + 0x34]
            cmp eax, ebp
            jl L004d8f8e
            cmp dword ptr [gINT_006a0a6c], ebp
            je L004d9079
    L004d8f8e:
            cmp dword ptr [esi + 4], ebp
            je L004d8fa1
            mov eax, dword ptr [esi + 0x40]
            cmp eax, ebp
            je L004d8fa1
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call eax
    L004d8fa1:
            test byte ptr [esi + 0x38], 0x80
            je L004d8fb1
            mov edx, dword ptr [esi + 0x4c]
            mov ecx, esi
            call ARPowerupLose
    L004d8fb1:
            cmp dword ptr [gNet_mode], ebp
            je L004d8fff
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov ecx, eax
            push ebp
            mov dword ptr [ecx + 0x28], 2
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [ecx + 0x1c], edx
            mov eax, dword ptr [gPowerup_array]
            mov edx, esi
            sub edx, eax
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
    L004d8fff:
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
            jne L004d9070
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004d9070
            mov ecx, offset gPickedup_powerups
    L004d9039:
            cmp esi, dword ptr [ecx]
            je L004d9047
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004d9039
            jmp L004d9070
    L004d9047:
            lea edi, [eax + eax*4]
            shl edi, 2
            mov dword ptr [edi + gPickedup_powerups+0x4], 3
            mov dword ptr [edi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [edi + gPickedup_powerups+0xc], eax
            mov edi, dword ptr [esp + 0x14]
    L004d9070:
            mov dword ptr [esi + 4], ebp
            mov edx, dword ptr [gInventory_selected]
    L004d9079:
            mov dword ptr [gINT_006a0a5c], 1
    L004d9083:
            cmp dword ptr [esp + 0x120], ebp
            jne L004d9090
            cmp edx, ebp
            jge L004d9096
    L004d9090:
            mov dword ptr [gInventory_selected], edi
    L004d9096:
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [eax + 0x34]
            mov ecx, dword ptr [eax + 0x30]
            add ecx, edx
            mov dword ptr [eax + 0x30], ecx
            mov dword ptr [edi*4 + gInventory], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 8
    L004d90b9:
            cmp dword ptr [gNet_mode], ebp
            je L004d90d2
            cmp edi, ebp
            je L004d90d2
            cmp dword ptr [edi + 0xc], 8
            jne L004d90d2
            mov eax, 1
            jmp L004d90d4
    L004d90d2:
            xor eax, eax
    L004d90d4:
            mov ecx, dword ptr [esp + 0x11c]
            push ebp
            push ecx
            push eax
            mov edx, ebx
            mov ecx, edi
            call GotPowerupX
    L004d90e7:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 8
    L004d90f4:
            mov eax, dword ptr [gNet_mode]
    L004d90f9:
            cmp eax, ebp
            je L004d912c
            cmp edi, ebp
            je L004d912c
            cmp dword ptr [edi + 0xc], 8
            jne L004d912c
            mov edx, dword ptr [esp + 0x11c]
            mov eax, 1
            push ebp
            push edx
            push eax
            xor edx, edx
            mov ecx, edi
            call GotPowerupX
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 8
    L004d912c:
            mov edx, dword ptr [esp + 0x11c]
            xor eax, eax
            push ebp
            push edx
            push eax
            xor edx, edx
            mov ecx, edi
            call GotPowerupX
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 8
            nop
            nop
    }
}
