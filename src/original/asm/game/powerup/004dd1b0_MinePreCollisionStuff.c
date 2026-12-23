/* Original assembly of MinePreCollisionStuff. powerup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dd1b0
void C2_NAKED C2_HOOK_FASTCALL MinePreCollisionStuff(void) {
    __asm {
            push ebx
            push esi
            push edi
            mov edi, offset gShit_mines+0x8
            mov ebx, 1
    L004dd1bd:
            test byte ptr [edi - 8], bl
            je L004dd1f9
            mov esi, dword ptr [edi]
            cmp byte ptr [esi + 0x261], 0x31
            jne L004dd1f9
            mov eax, dword ptr [esi + 0x268]
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            cmp eax, ecx
            jne L004dd1f9
            push 2
            mov edx, esi
            lea ecx, [esi + 0x294]
            mov dword ptr [esi + 0xf0], ebx
            call SelectCrushNetwork
            mov byte ptr [esi + 0x261], 0
    L004dd1f9:
            add edi, 0x38
            cmp edi, 0x7059c8
            jl L004dd1bd
            pop edi
            pop esi
            pop ebx
            ret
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
