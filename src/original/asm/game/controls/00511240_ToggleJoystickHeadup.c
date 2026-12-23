/* Original assembly of ToggleJoystickHeadup. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00511240
void C2_NAKED C2_HOOK_FASTCALL ToggleJoystickHeadup(void) {
    __asm {
            mov eax, dword ptr [gINT_0068b8e8]
            test eax, eax
            je L0051124e
            call SaveAllJoystickData
    L0051124e:
            call FUN_0045c240
            mov eax, dword ptr [gINT_0068b8e8]
            test eax, eax
            jne L00511261
            jmp LoadJoystickPreferences
    L00511261:
            ret
    }
}
