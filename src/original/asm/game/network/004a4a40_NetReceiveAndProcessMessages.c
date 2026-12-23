/* Original assembly of NetReceiveAndProcessMessages. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a4a40
void C2_NAKED C2_HOOK_FASTCALL NetReceiveAndProcessMessages(void) {
    __asm {
            push ecx
            mov eax, dword ptr [gNet_mode]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            jne L004a4a57
            mov eax, dword ptr [gJoin_list_mode]
            test eax, eax
            je L004a4aad
    L004a4a57:
            mov ebp, dword ptr [gIn_net_service]
            mov dword ptr [gIn_net_service], 1
            mov edi, 0x763a5059
            mov bl, 0xff
    L004a4a6e:
            mov ecx, dword ptr [gCurrent_net_game]
            lea edx, [esp + 0x10]
            call NetGetNextMessage
            mov esi, eax
            test esi, esi
            je L004a4aa7
            cmp word ptr [esi + 0x14], 0
            je L004a4aa3
            call GetRaceTime
            cmp dword ptr [esi + 4], edi
            jne L004a4aa0
            mov edx, dword ptr [esp + 0x10]
            push eax
            mov ecx, esi
            call ReceivedMessage
    L004a4aa0:
            mov byte ptr [esi + 0x19], bl
    L004a4aa3:
            test esi, esi
            jne L004a4a6e
    L004a4aa7:
            mov dword ptr [gIn_net_service], ebp
    L004a4aad:
            pop edi
            pop esi
            pop ebp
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
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
