/* Original assembly of BrStdioFailure. brstddiag.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053fa40
void C2_NAKED C2_HOOK_CDECL BrStdioFailure(char* message) {
    __asm {
            call BrEnd
            push 0x6737f0
            call fflush
            mov eax, dword ptr [esp + 8]
            add esp, 4
            push 0x673810
            push eax
            call fputs
            add esp, 8
            push 0x673810
            push 0xa
            call fputc
            add esp, 8
            push 0x673810
            call fflush
            add esp, 4
            push 0xa
            call exit
            add esp, 4
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
