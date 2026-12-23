/* Original assembly of DfStructReadArray. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052bef0
br_uint_32 C2_NAKED C2_HOOK_STDCALL DfStructReadArray(br_datafile* df, br_file_struct* str, void* base, int n) {
    __asm {
            mov eax, dword ptr [esp + 0x10]
            push ebx
            push ebp
            xor ebx, ebx
            push esi
            mov esi, dword ptr [esp + 0x18]
            test eax, eax
            push edi
            jle L0052bf30
            mov ebp, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x14]
    L0052bf0a:
            mov eax, dword ptr [edi]
            push eax
            call BrFileEof
            add esp, 4
            test eax, eax
            jne L0052bf30
            mov ecx, dword ptr [edi + 4]
            push esi
            push ebp
            push edi
            call dword ptr [ecx + 0x20]
            mov ecx, dword ptr [ebp + 0xc]
            inc ebx
            mov eax, dword ptr [esp + 0x20]
            add esi, ecx
            cmp ebx, eax
            jl L0052bf0a
    L0052bf30:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            ret 0x10
    }
}
