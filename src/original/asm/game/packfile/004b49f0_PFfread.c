/* Original assembly of PFfread. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b49f0
br_size_t C2_NAKED C2_HOOK_FASTCALL PFfread(void* buf, br_size_t size, unsigned int n, void* f) {
    __asm {
            push ecx
            mov eax, dword ptr [esp + 0xc]
            push ebx
            cmp eax, 0x33
            mov ebx, edx
            mov dword ptr [esp + 4], ecx
            jb L004b4a16
            push eax
            mov eax, dword ptr [esp + 0x10]
            push eax
            push ebx
            push ecx
            call fread
            add esp, 0x10
            pop ebx
            pop ecx
            ret 8
    L004b4a16:
            mov edx, dword ptr [esp + 0xc]
            push edi
            mov ecx, edx
            push esi
            shl eax, 4
            imul ecx, ebx
            mov edi, dword ptr [eax + gTwatVfsFiles+0x8]
            mov esi, dword ptr [eax + gTwatVfsFiles+0x4]
            push ebp
            lea ebp, [eax + gTwatVfsFiles]
            mov eax, edi
            sub eax, esi
            cmp eax, ecx
            jl L004b4a46
            mov eax, edx
            lea edx, [ecx + esi]
            jmp L004b4a54
    L004b4a46:
            xor edx, edx
            div ebx
            mov edx, edi
            imul eax, ebx
            mov ecx, eax
            imul ecx, ebx
    L004b4a54:
            mov edi, dword ptr [esp + 0x10]
            mov ebx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
            mov dword ptr [ebp + 4], edx
            mov dword ptr [ebp + 0xc], 0
            pop ebp
            pop esi
            pop edi
            pop ebx
            pop ecx
            ret 8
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
