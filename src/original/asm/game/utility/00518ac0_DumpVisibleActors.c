/* Original assembly of DumpVisibleActors. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00518ac0
void C2_NAKED C2_HOOK_FASTCALL DumpVisibleActors(br_actor* pActor, const char* pMsg) {
    __asm {
            push esi
            push edx
            mov esi, ecx
            push offset gFloat_sine_table+0x410
            call printf
            add esp, 8
            push 0
            push offset DumpVisibleActorsCB
            push esi
            call BrActorEnum
            add esp, 0xc
            push offset gFloat_sine_table+0x3e8
            call printf
            add esp, 4
            push 0x6737f0
            call fflush
            add esp, 4
            pop esi
            ret
            nop
            nop
            nop
    }
}
