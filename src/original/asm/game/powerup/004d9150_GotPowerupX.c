/* Original assembly of GotPowerupX. powerup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d9150
int C2_NAKED C2_HOOK_FASTCALL GotPowerupX(tCar_spec* pCar, int pIndex, int pArg3, int pMessage, tU32 pTime) {
    __asm {
            sub esp, 0x114
            mov eax, dword ptr [gNumber_of_powerups]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            cmp edi, eax
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x1c], ecx
            jge L004d963b
            xor ebp, ebp
            cmp edi, ebp
            jl L004d963b
            mov eax, edi
            mov edx, dword ptr [gPowerup_array]
            shl eax, 3
            sub eax, edi
            lea eax, [eax + eax*2]
            lea ecx, [edi + eax*2]
            mov eax, dword ptr [edx + ecx*4]
            cmp eax, ebp
            lea ebx, [edx + ecx*4]
            mov dword ptr [esp + 0x14], ebx
            je L004d963b
            mov esi, dword ptr [gCurrent_race+0x98]
            call GetPedCount
            cmp eax, 1
            jge L004d91b6
            test byte ptr [ebx + 0x38], 0x40
            jne L004d9222
    L004d91b6:
            mov eax, dword ptr [gNet_mode]
            cmp eax, ebp
            je L004d91c9
            test byte ptr [ebx + 0x38], 2
            jne L004d9222
            cmp eax, ebp
            jne L004d91ce
    L004d91c9:
            cmp edi, 0x61
            je L004d9222
    L004d91ce:
            call IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense
            test eax, eax
            jne L004d91dc
            cmp edi, 0x5b
            je L004d9222
    L004d91dc:
            call IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells
            test eax, eax
            jne L004d91ef
            cmp edi, 0x34
            je L004d9222
            cmp edi, 0x60
            je L004d9222
    L004d91ef:
            call GetHowMuchBloodAndSnotToSmearAbout
            test eax, eax
            jle L004d9202
            cmp edi, 4
            je L004d9222
            cmp edi, 0x39
            je L004d9222
    L004d9202:
            mov edx, dword ptr [esi + 0x1d4]
            xor eax, eax
            cmp edx, ebp
            jle L004d922f
            mov ecx, dword ptr [esi + 0x1d8]
    L004d9214:
            cmp edi, dword ptr [ecx]
            je L004d9222
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L004d9214
            jmp L004d922f
    L004d9222:
            mov eax, dword ptr [gPowerup_array]
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], eax
    L004d922f:
            mov edi, dword ptr [esp + 0x14]
            xor ebx, ebx
            mov dword ptr [edi + 0x28], 0xffffffff
            mov eax, dword ptr [gNumber_of_powerups]
            cmp eax, ebp
            jle L004d9339
            mov ecx, dword ptr [gPowerup_array]
            lea esi, [ecx + 0x40]
    L004d9252:
            lea edx, [esi - 0x40]
            cmp edi, edx
            je L004d9325
            cmp dword ptr [esi - 0x3c], ebp
            je L004d9325
            mov ax, word ptr [edi + 0x10]
            test word ptr [esi - 0x30], ax
            je L004d9325
            mov eax, dword ptr [esi]
            cmp eax, ebp
            je L004d9282
            mov edx, dword ptr [esi + 0xc]
            lea ecx, [esi - 0x40]
            call eax
    L004d9282:
            test byte ptr [esi - 8], 0x80
            je L004d9293
            mov edx, dword ptr [esi + 0xc]
            lea ecx, [esi - 0x40]
            call ARPowerupLose
    L004d9293:
            cmp dword ptr [gNet_mode], ebp
            je L004d92e8
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov edi, eax
            push ebp
            mov dword ptr [edi + 0x28], 2
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [edi + 0x1c], ecx
            mov eax, dword ptr [gPowerup_array]
            mov ecx, esi
            sub ecx, eax
            mov eax, 0x2fa0be83
            sub ecx, 0x40
            imul ecx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [edi + 0x20], edx
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, edi
            call NetGuaranteedSendMessageToAllPlayers
            mov edi, dword ptr [esp + 0x14]
    L004d92e8:
            mov eax, dword ptr [gPowerup_array]
            lea ecx, [esi - 0x40]
            mov edx, ecx
            sub edx, eax
            mov eax, 0x2fa0be83
            imul edx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [edx*4 + gProgram_state+0x17bc], ebp
            mov eax, dword ptr [esi - 0xc]
            cmp eax, ebp
            jne L004d9322
            push offset gNumber_of_icons
            mov edx, offset gPickedup_powerups
            call QueueIconGoing
    L004d9322:
            mov dword ptr [esi - 0x3c], ebp
    L004d9325:
            mov eax, dword ptr [gNumber_of_powerups]
            inc ebx
            add esi, 0xac
            cmp ebx, eax
            jl L004d9252
    L004d9339:
            cmp dword ptr [gNet_mode], ebp
            je L004d9351
            cmp dword ptr [edi + 0x3c], 0x4dc470
            jne L004d9351
            mov ebx, 1
            jmp L004d9353
    L004d9351:
            xor ebx, ebx
    L004d9353:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x18], ebx
            mov esi, dword ptr [ecx + 0x3c]
            mov dword ptr [esp + 0x20], eax
            cmp esi, ebp
            mov dword ptr [ecx + 0x4c], edx
            je L004d9377
            call esi
            mov dword ptr [esp + 0x10], eax
    L004d9377:
            cmp eax, ebp
            jl L004d963b
            mov ecx, dword ptr [esp + 0x10]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov edx, dword ptr [gPowerup_array]
            lea ebp, [edx + eax*4]
            mov al, byte ptr [ebp + 0x50]
            test al, al
            lea edi, [ebp + 0x50]
            je L004d9466
            mov eax, dword ptr [esp + 0x12c]
            test eax, eax
            je L004d9466
            mov edx, dword ptr [ebp + 0x34]
            test edx, edx
            jne L004d9466
            test ebx, ebx
            jne L004d9466
            cmp eax, 2
            lea ebx, [esp + 0x24]
            jne L004d93f2
            push edi
            mov ecx, 0xbe
            call GetMiscString
            push eax
            lea eax, [esp + 0x2c]
            push 0x659b50
            push eax
            call sprintf
            add esp, 0x10
            jmp L004d9413
    L004d93f2:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x24]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
    L004d9413:
            cmp dword ptr [ebp + 0x3c], 0x4dc930
            jne L004d944a
            lea ecx, [esp + 0x24]
            push offset gMatchData_0065ebec
            push ecx
            call strtok
            mov ebx, eax
            mov eax, dword ptr [gFreeze_timer]
            add esp, 8
            test eax, eax
            je L004d944a
            push offset gMatchData_0065ebec
            push 0
            call strtok
            add esp, 8
            mov ebx, eax
    L004d944a:
            push ebx
            push -4
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            mov ebx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
    L004d9466:
            test byte ptr [ebp + 0x38], 0x80
            je L004d9482
            mov eax, dword ptr [ecx*4 + gProgram_state+0x17bc]
            test eax, eax
            jne L004d9482
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, ebp
            call ARPowerupGot
    L004d9482:
            mov eax, dword ptr [ebp]
            mov esi, dword ptr [esp + 0x128]
            dec eax
            je L004d94f4
            dec eax
            je L004d94ae
            dec eax
            jne L004d94f4
            call GetTotalTime
            mov edi, dword ptr [esp + 0x10]
            mov dword ptr [ebp + 4], eax
            mov dword ptr [edi*4 + gProgram_state+0x17bc], 0xffffffff
            jmp L004d94f8
    L004d94ae:
            call GetTotalTime
            test esi, esi
            mov dword ptr [ebp + 4], eax
            jne L004d94dd
            mov ecx, dword ptr [gNet_mode]
            test ecx, ecx
            je L004d94dd
            mov edx, dword ptr [esp + 0x130]
            mov edi, dword ptr [esp + 0x10]
            add edx, eax
            mov dword ptr [ebp + 0xc], edx
            mov dword ptr [edi*4 + gProgram_state+0x17bc], edx
            jmp L004d94f8
    L004d94dd:
            mov ecx, dword ptr [ebp + 8]
            mov edi, dword ptr [esp + 0x10]
            add ecx, eax
            mov edx, ecx
            mov dword ptr [ebp + 0xc], ecx
            mov dword ptr [edi*4 + gProgram_state+0x17bc], edx
            jmp L004d94f8
    L004d94f4:
            mov edi, dword ptr [esp + 0x10]
    L004d94f8:
            mov ecx, dword ptr [ebp + 0x2c]
            test ecx, ecx
            jl L004d9504
            call PratcamEvent
    L004d9504:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004d955b
            test esi, esi
            je L004d955b
            cmp dword ptr [esp + 0x20], edi
            jne L004d955b
            test ebx, ebx
            jne L004d955b
            cmp dword ptr [ebp + 0x3c], 0x4de1e0
            je L004d955b
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov dword ptr [eax + 0x28], ebx
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [eax + 0x1c], ecx
            mov dword ptr [eax + 0x20], edi
            cmp dword ptr [ebp], 2
            jne L004d9547
            mov ecx, dword ptr [ebp + 8]
            jmp L004d9549
    L004d9547:
            xor ecx, ecx
    L004d9549:
            mov dword ptr [eax + 0x24], ecx
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            mov edx, eax
            call NetGuaranteedSendMessageToAllPlayers
    L004d955b:
            cmp dword ptr [ebp], 1
            je L004d962c
            mov eax, dword ptr [ebp + 0x14]
            test eax, eax
            je L004d962c
            mov eax, dword ptr [ebp + 0x34]
            test eax, eax
            jne L004d962c
            mov eax, dword ptr [gNumber_of_icons]
            xor ecx, ecx
            test eax, eax
            jle L004d959b
            mov edx, offset gPickedup_powerups
    L004d958b:
            cmp ebp, dword ptr [edx]
            je L004d964b
            inc ecx
            add edx, 0x14
            cmp ecx, eax
            jl L004d958b
    L004d959b:
            cmp eax, 0x14
            je L004d962c
            lea ecx, [eax + eax*4]
            lea esi, [eax + eax*4]
            shl ecx, 2
            shl esi, 2
            mov dword ptr [ecx + gPickedup_powerups], ebp
            mov dword ptr [ecx + gPickedup_powerups+0x4], 0
            mov dword ptr [ecx + gPickedup_powerups+0x8], 1
            call GetTotalTime
            mov dword ptr [esi + gPickedup_powerups+0xc], eax
            mov ebx, dword ptr [ebp + 0x90]
            test ebx, ebx
            je L004d961d
            mov dword ptr [esi + gPickedup_powerups+0x10], ebx
            lea edi, [ebp + 0x94]
            mov ecx, 6
            mov esi, offset gMatchData_0065e8f8
            rep movsd
            mov eax, dword ptr [ebx + 0x1c]
            push 0x40
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [ecx + 0xc], 0xff0000
            mov edx, dword ptr [ebx + 0x1c]
            push edx
            call BrMaterialUpdate
            add esp, 8
            mov ecx, ebx
            mov byte ptr [ebx + 0x20], 1
            call RenderThisHeadup
    L004d961d:
            mov eax, dword ptr [gNumber_of_icons]
            mov edi, dword ptr [esp + 0x10]
            inc eax
            mov dword ptr [gNumber_of_icons], eax
    L004d962c:
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x114
            ret 0xc
    L004d963b:
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x114
            ret 0xc
    L004d964b:
            mov eax, edi
            lea edx, [ecx + ecx*4]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [edx*4 + gPickedup_powerups+0x4], 4
            pop ebx
            add esp, 0x114
            ret 0xc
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
