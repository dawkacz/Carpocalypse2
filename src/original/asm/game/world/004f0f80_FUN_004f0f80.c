/* Original assembly of FUN_004f0f80. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f0f80
void C2_NAKED C2_HOOK_FASTCALL FUN_004f0f80(tNet_game_player_info* pArg1) {
    __asm {
            sub esp, 0x10
            mov dword ptr [esp + 0xc], ecx
            push ebx
            push ebp
            xor edx, edx
            mov cl, 0x21
            call NetBuildMessage
            mov ebp, eax
            mov al, byte ptr [ebp + 0x18]
            mov byte ptr [esp + 0xa], al
            xor eax, eax
            mov cl, byte ptr [ebp + 0x19]
            lea ebx, [ebp + 0x18]
            mov byte ptr [esp + 0xb], cl
            mov ecx, dword ptr [gCount_host_smashes]
            cmp ecx, eax
            mov dword ptr [esp + 0x10], eax
            jle L004f101b
            push edi
            push esi
            mov dword ptr [esp + 0x14], eax
    L004f0fbb:
            mov edx, dword ptr [gNet_host_smashes]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, 0xe
            mov edi, ebx
            lea esi, [edx + eax]
            mov dl, byte ptr [esp + 0x13]
            rep movsd
            mov eax, dword ptr [ebp + 0x4c]
            mov cl, byte ptr [esp + 0x12]
            or al, 1
            mov byte ptr [ebx], cl
            mov dword ptr [ebp + 0x4c], eax
            mov eax, dword ptr [esp + 0x1c]
            mov byte ptr [ebp + 0x19], dl
            mov edx, ebp
            mov ecx, dword ptr [eax + 0x24]
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetSendMessageToPlayer
            mov ecx, dword ptr [gCount_host_smashes]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            inc eax
            add edx, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], edx
            jl L004f0fbb
            pop esi
            pop edi
    L004f101b:
            pop ebp
            pop ebx
            add esp, 0x10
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
