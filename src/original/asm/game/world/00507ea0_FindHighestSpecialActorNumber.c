/* Original assembly of FindHighestSpecialActorNumber. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00507ea0
intptr_t C2_NAKED C2_HOOK_CDECL FindHighestSpecialActorNumber(br_actor* pActor, void* pData) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0x104
            mov edx, dword ptr [eax + 0x14]
            push esi
            test edx, edx
            push edi
            je L00507f27
            cmp byte ptr [edx], 0x26
            jne L00507f27
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xc
            jne L00507f1a
            lea edi, [edx + 4]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0xc]
            repne scasb
            not ecx
            sub edi, ecx
            push offset gPed_flags_0058f2e4+0x178
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x10]
            push ecx
            call strtok
            add esp, 8
            lea edx, [esp + 8]
            lea eax, [esp + 0xc]
            push edx
            push offset gPed_flags_0058f2e4+0x134
            push eax
            call sscanf
            mov eax, dword ptr [esp + 0x14]
            add esp, 0xc
    L00507f1a:
            mov ecx, dword ptr [esp + 0x114]
            cmp eax, dword ptr [ecx]
            jle L00507f27
            mov dword ptr [ecx], eax
    L00507f27:
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x104
            ret
    }
}
