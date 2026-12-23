/* Original assembly of FUN_0043a560. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043a560
int C2_NAKED C2_HOOK_FASTCALL FUN_0043a560(void* pThis, void* pArg2, void* pArg3) {
    __asm {
            push ebp
            push edi
            mov edi, dword ptr [ecx + 0x60]
            mov ebp, edx
            test edi, edi
            jne L0043a572
            xor eax, eax
            pop edi
            pop ebp
            ret 4
    L0043a572:
            mov eax, dword ptr [edi + 8]
            push esi
            test eax, eax
            push ebx
            je L0043a5a7
            mov ebx, dword ptr [esp + 0x14]
            xor esi, esi
            mov eax, dword ptr [ebx + 0x64]
            mov ecx, dword ptr [eax + 0xe14]
            test ecx, ecx
            jle L0043a5a7
    L0043a58e:
            mov ecx, dword ptr [edi]
            push ebx
            mov edx, ebp
            call FUN_0043a5b0
            mov ecx, dword ptr [ebx + 0x64]
            inc esi
            add edi, 4
            cmp esi, dword ptr [ecx + 0xe14]
            jl L0043a58e
    L0043a5a7:
            pop ebx
            pop esi
            pop edi
            xor eax, eax
            pop ebp
            ret 4
    }
}
