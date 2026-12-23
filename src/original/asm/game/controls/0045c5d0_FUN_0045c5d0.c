/* Original assembly of FUN_0045c5d0. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045c5d0
void C2_NAKED C2_HOOK_FASTCALL FUN_0045c5d0(void) {
    __asm {
            mov ecx, dword ptr [gCurrent_ffb_effect_index]
            cmp ecx, -1
            je L0045c5e0
            call UnloadDinputFFBEffectAtIndex
    L0045c5e0:
            mov dword ptr [gCurrent_ffb_effect_index], 0xffffffff
            ret
    }
}
