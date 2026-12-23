/* Original assembly of DfStructSizeText. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052be60
int C2_NAKED C2_HOOK_STDCALL DfStructSizeText(br_datafile* df, br_file_struct* str, void* base) {
    __asm {
    L0052be60:
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            push esi
            push edi
            xor edi, edi
            mov eax, dword ptr [ebp + 4]
            mov esi, dword ptr [ebp + 8]
            test eax, eax
            mov ebx, 1
            jbe L0052bea7
    L0052be79:
            cmp word ptr [esi], 0x10
            jne L0052be9b
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi + 0xc]
            add eax, edx
            mov edx, dword ptr [esp + 0x14]
            push eax
            push ecx
            push edx
            call L0052be60
            add ebx, eax
            jmp L0052be9c
    L0052be9b:
            inc ebx
    L0052be9c:
            mov eax, dword ptr [ebp + 4]
            inc edi
            add esi, 0x10
            cmp edi, eax
            jb L0052be79
    L0052bea7:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            ret 0xc
    }
}
