/* Original assembly of FUN_004b4070. options.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4070
void C2_NAKED C2_HOOK_FASTCALL FUN_004b4070(void) {
    __asm {
            push esi
            mov esi, offset gOptions_key_names
    L004b4076:
            mov eax, dword ptr [esi]
            push eax
            call BrMemFree
            add esi, 4
            add esp, 4
            cmp esi, offset gINT_00691b34
            jl L004b4076
            pop esi
            ret
            nop
            nop
    }
}
