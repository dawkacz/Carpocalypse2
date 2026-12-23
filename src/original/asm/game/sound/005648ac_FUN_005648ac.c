/* Original assembly of FUN_005648ac. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005648ac
int C2_NAKED C2_HOOK_STDCALL FUN_005648ac(int pArg) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0xc
            mov dword ptr [ebp - 0xc], edx
            mov dword ptr [ebp - 8], ecx
            mov eax, 0xc
            mov esp, ebp
            pop ebp
            ret 4
    }
}
