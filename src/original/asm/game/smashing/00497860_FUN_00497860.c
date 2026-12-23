/* Original assembly of FUN_00497860. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00497860
void C2_NAKED C2_HOOK_FASTCALL FUN_00497860(tNet_message* pMessage, void* pSender_address) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            push esi
            push edi
            test eax, eax
            je L004978c1
            mov esi, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test esi, esi
            jle L004978c1
            mov edi, dword ptr [edx + 8]
            mov edx, offset gNet_players+0x24
    L0049787f:
            cmp dword ptr [edx], edi
            je L00497891
            inc eax
            add edx, 0xd4
            cmp eax, esi
            jl L0049787f
            pop edi
            pop esi
            ret
    L00497891:
            lea edx, [eax + eax*2]
            lea edx, [edx + edx*8]
            shl edx, 1
            sub edx, eax
            mov eax, dword ptr [ecx + 4]
            shl edx, 2
            mov dword ptr [edx + gNet_players+0xd0], eax
            mov ecx, dword ptr [edx + gNet_players+0x24]
            cmp ecx, eax
            jne L004978c1
            mov eax, dword ptr [edx + gNet_players+0xc8]
            mov eax, dword ptr [eax + 8]
            add dword ptr [eax + 0x49c], 0x28
    L004978c1:
            pop edi
            pop esi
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
    }
}
