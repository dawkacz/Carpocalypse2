/* Original assembly of SendSplitHalfNonCarData. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043d690
void C2_NAKED C2_HOOK_FASTCALL SendSplitHalfNonCarData(tNon_car_spec* pNon_car, undefined4 pArg2, tNet_game_player_info* pRecipient) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            xor edi, edi
            mov ecx, dword ptr [ebx + 8]
            mov ebp, edx
            mov dword ptr [esp + 0x10], edi
            call GetHierarchyNetworkSize
            mov dword ptr [esp + 0x14], eax
            lea edx, [eax + 0x16]
            mov eax, dword ptr [esp + 0x1c]
            cmp eax, edi
            jne L0043d6f4
            mov eax, dword ptr [ebx + 8]
            mov cl, byte ptr [eax + 0xec]
            test cl, cl
            je L0043d6eb
            test dword ptr [ebx + 0x100], 0x100000
            je L0043d6eb
            mov cl, 0x29
            call NetBuildGuaranteedMessage
            mov dword ptr [esp + 0x10], eax
            lea esi, [eax + 0x18]
            and dword ptr [ebx + 0x100], 0xffefffff
            jmp L0043d701
    L0043d6eb:
            mov cl, 0x29
            call NetStartBroadcastContents
            jmp L0043d6ff
    L0043d6f4:
            mov ecx, dword ptr [eax + 0x24]
            push ecx
            mov cl, 0x29
            call NetGetToPlayerContents
    L0043d6ff:
            mov esi, eax
    L0043d701:
            cmp esi, edi
            je L0043d7bd
            mov eax, dword ptr [ebx + 0x10]
            cmp eax, edi
            je L0043d713
            mov edi, dword ptr [eax + 0x60]
    L0043d713:
            mov ecx, edi
            call NetPlayerFromCar
            mov edx, dword ptr [eax + 0x24]
            mov dword ptr [esi + 8], ebp
            mov dword ptr [esi + 4], edx
            mov eax, dword ptr [ebx + 8]
            lea ebp, [esi + 0xe]
            push 0x3f800000
            movzx cx, byte ptr [eax + 0xec]
            shl ecx, 1
            mov word ptr [esi + 0xc], cx
            mov edi, dword ptr [edi + 0x18d4]
            add edi, 0x548
            push 0xbf800000
            mov edx, edi
            mov ecx, ebp
            call CompressVector3
            mov edx, dword ptr [edi + 0xc]
            push 0x40200000
            push 0xc0200000
            push edx
            call DRScalarToU16
            mov word ptr [ebp + 6], ax
            mov ecx, dword ptr [ebx + 8]
            push 0x48
            lea edx, [esi + 0x16]
            call GetHierarchyNetworkStuff
            cmp eax, dword ptr [esp + 0x14]
            je L0043d78f
            push offset gMatchData_0058fda4
            push 0x72
            call FatalError
            add esp, 8
    L0043d78f:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            jne L0043d7bd
            mov edx, dword ptr [esp + 0x10]
            test edx, edx
            jne L0043d7b0
            mov ecx, esi
            call NetBroadcastContents
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 4
    L0043d7b0:
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            call NetGuaranteedSendMessageToEverybody
    L0043d7bd:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 4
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
