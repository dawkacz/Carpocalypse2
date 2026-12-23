/* Original assembly of sub_576c00. interface-main.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00576c00
int C2_NAKED C2_HOOK_CDECL sub_576c00(int pValue, int pDivisor) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            push esi
            mov esi, dword ptr [esp + 0xc]
            mov eax, ecx
            cdq
            idiv esi
            push edi
            mov edi, eax
            mov eax, ecx
            cdq
            idiv esi
            test ecx, ecx
            jge L00576c21
            test edx, edx
            jle L00576c21
            inc edi
            sub edx, esi
    L00576c21:
            mov eax, edi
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
    }
}
