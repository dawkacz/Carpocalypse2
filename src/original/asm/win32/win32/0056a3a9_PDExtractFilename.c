/* Original assembly of PDExtractFilename. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056a3a9
void C2_NAKED C2_HOOK_FASTCALL PDExtractFilename(char *pDest, const char *pPath) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x30c
            mov dword ptr [ebp - 0x30c], edx
            mov dword ptr [ebp - 0x308], ecx
            lea eax, [ebp - 0x204]
            push eax
            lea ecx, [ebp - 0x104]
            push ecx
            lea edx, [ebp - 0x304]
            push edx
            lea eax, [ebp - 4]
            push eax
            mov ecx, dword ptr [ebp - 0x30c]
            push ecx
            call sprintf
            add esp, 0x14
            lea edx, [ebp - 0x204]
            push edx
            lea eax, [ebp - 0x104]
            push eax
            push offset gMatchString_006736a0
            mov ecx, dword ptr [ebp - 0x308]
            push ecx
            call sprintf
            add esp, 0x10
            mov esp, ebp
            pop ebp
            ret
    }
}
