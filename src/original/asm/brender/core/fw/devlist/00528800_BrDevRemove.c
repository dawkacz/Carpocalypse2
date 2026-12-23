/* Original assembly of BrDevRemove. devlist.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00528800
br_error C2_NAKED C2_HOOK_CDECL BrDevRemove(br_device* dev) {
    __asm {
            mov eax, dword ptr [fw+0x464]
            push ebx
            push edi
            xor ebx, ebx
            xor edi, edi
            cmp eax, ebx
            jle L0052885b
            push esi
            mov esi, dword ptr [esp + 0x10]
    L00528814:
            mov eax, dword ptr [fw+0x460]
            cmp dword ptr [eax + edi*8], esi
            jne L00528850
            mov ecx, dword ptr [esi]
            push esi
            call dword ptr [ecx + 0x10]
            mov edx, dword ptr [fw+0x460]
            add esp, 4
            mov eax, dword ptr [edx + edi*8 + 4]
            cmp eax, ebx
            je L0052883e
            push eax
            call BrImageDereference
            add esp, 4
    L0052883e:
            mov eax, dword ptr [fw+0x460]
            mov dword ptr [eax + edi*8], ebx
            mov ecx, dword ptr [fw+0x460]
            mov dword ptr [ecx + edi*8 + 4], ebx
    L00528850:
            mov eax, dword ptr [fw+0x464]
            inc edi
            cmp edi, eax
            jl L00528814
            pop esi
    L0052885b:
            pop edi
            xor eax, eax
            pop ebx
            ret
    }
}
