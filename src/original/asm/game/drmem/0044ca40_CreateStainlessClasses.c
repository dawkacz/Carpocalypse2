/* Original assembly of CreateStainlessClasses. drmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044ca40
void C2_NAKED C2_HOOK_FASTCALL CreateStainlessClasses(void) {
    __asm {
            push ebx
            push esi
            mov ebx, 0x81
            mov esi, 0xa14
    L0044ca4c:
            lea eax, [esi + gHud_messages+0xe74]
            mov byte ptr [esi + gHud_messages+0xe7c], bl
            push eax
            call BrResClassAdd
            add esp, 4
            test eax, eax
            jne L0044ca6f
            push 0x5e
            call FatalError
            add esp, 4
    L0044ca6f:
            add esi, 0x14
            inc ebx
            cmp esi, 0x13ec
            jl L0044ca4c
            pop esi
            pop ebx
            ret
            nop
            nop
    }
}
