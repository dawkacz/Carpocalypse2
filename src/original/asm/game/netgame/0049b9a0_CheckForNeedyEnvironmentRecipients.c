/* Original assembly of CheckForNeedyEnvironmentRecipients. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049b9a0
void C2_NAKED C2_HOOK_FASTCALL CheckForNeedyEnvironmentRecipients(void) {
    __asm {
            sub esp, 8
            mov ecx, dword ptr [gNumber_of_net_players]
            mov eax, 1
            cmp ecx, eax
            mov dword ptr [esp], eax
            jle L0049bac9
            push edi
            push esi
            mov esi, offset gNet_players+0x12c
            push ebp
            push ebx
            mov dword ptr [esp + 0x14], esi
    L0049b9c7:
            cmp dword ptr [esi], 0
            je L0049baa4
            mov eax, dword ptr [esi - 0x10]
            lea ebx, [esi - 0x58]
            cmp eax, 6
            jne L0049baa4
            mov eax, dword ptr [gProgram_state+0x1bbc]
            mov edi, dword ptr [gProgram_state+0x1bc0]
            xor ebp, ebp
            test eax, eax
            jle L0049ba78
    L0049b9f4:
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 0x14]
            mov cl, byte ptr [ecx + 3]
            cmp cl, 0x21
            je L0049ba06
            cmp cl, 0x26
            jne L0049ba67
    L0049ba06:
            mov eax, dword ptr [eax + 0x5c]
            test eax, eax
            je L0049ba2d
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L0049ba2d
            xor edx, edx
            mov dx, word ptr [eax + 0x80]
            cmp edx, ebp
            jne L0049ba2d
            test dword ptr [eax + 0x100], 0x100000
            jne L0049ba67
    L0049ba2d:
            mov eax, dword ptr [ebx + 0x24]
            xor edx, edx
            push eax
            mov cl, 0x1c
            call NetGetToPlayerContents
            mov esi, eax
            test esi, esi
            je L0049ba67
            mov ecx, dword ptr [edi]
            lea edx, [esi + 0xc]
            add ecx, 0x2c
            push ecx
            push edx
            call BrMatrix34Copy
            mov dword ptr [esi + 8], ebp
            mov eax, dword ptr [edi]
            add esp, 8
            xor edx, edx
            mov ecx, dword ptr [eax + 0x14]
            cmp byte ptr [ecx + 3], 0x21
            sete dl
            mov word ptr [esi + 0x3c], dx
    L0049ba67:
            mov eax, dword ptr [gProgram_state+0x1bbc]
            inc ebp
            add edi, 4
            cmp ebp, eax
            jl L0049b9f4
            mov esi, dword ptr [esp + 0x14]
    L0049ba78:
            mov ecx, ebx
            call SendDetachedNonCarDataToPlayer
            mov ecx, ebx
            call FUN_0043d7d0
            mov ecx, ebx
            call FUN_0042da20
            mov ecx, ebx
            call FUN_004f0f80
            call NetSendMessageStacks
            mov dword ptr [esi], 0
            call NetSendMessageStacks
    L0049baa4:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNumber_of_net_players]
            inc eax
            add esi, 0xd4
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], esi
            jl L0049b9c7
            pop ebx
            pop ebp
            pop esi
            pop edi
    L0049bac9:
            add esp, 8
            ret
            nop
            nop
            nop
    }
}
