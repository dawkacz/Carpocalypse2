/* Original assembly of PFfseek. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4b70
int C2_NAKED C2_HOOK_FASTCALL PFfseek(FILE* pF, int offset, int whence) {
    __asm {
            cmp ecx, 0x33
            jb L004b4b87
            mov eax, dword ptr [esp + 4]
            push eax
            push edx
            push ecx
            call fseek
            add esp, 0xc
            ret 4
    L004b4b87:
            mov eax, dword ptr [esp + 4]
            shl ecx, 4
            sub eax, 0
            lea ecx, [ecx + gTwatVfsFiles]
            je L004b4bad
            dec eax
            je L004b4ba6
            dec eax
            jne L004b4bb3
            mov eax, dword ptr [ecx + 8]
            add eax, edx
            jmp L004b4bb7
    L004b4ba6:
            mov eax, dword ptr [ecx + 4]
            add eax, edx
            jmp L004b4bb7
    L004b4bad:
            add edx, dword ptr [ecx]
            mov eax, edx
            jmp L004b4bb7
    L004b4bb3:
            mov eax, dword ptr [esp + 4]
    L004b4bb7:
            cmp eax, dword ptr [ecx]
            jb L004b4bcf
            cmp eax, dword ptr [ecx + 8]
            ja L004b4bcf
            mov dword ptr [ecx + 4], eax
            mov dword ptr [ecx + 0xc], 0
            xor eax, eax
            ret 4
    L004b4bcf:
            or eax, 0xffffffff
            mov dword ptr [ecx + 0xc], eax
            ret 4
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
