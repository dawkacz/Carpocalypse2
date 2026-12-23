/* Original assembly of PDGetMouseClickPosition. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051db00
int C2_NAKED C2_HOOK_FASTCALL PDGetMouseClickPosition(int *pX_coord, int *pY_coord) {
    __asm {
            push esi
            mov esi, dword ptr [gCursorPos_LastClick_Valid]
            xor eax, eax
            cmp esi, eax
            je L0051db29
            mov esi, dword ptr [gCursorPos_LastClick]
            mov dword ptr [ecx], esi
            mov ecx, dword ptr [gCursorPos_LastClick+0x4]
            mov dword ptr [edx], ecx
            mov dword ptr [gCursorPos_LastClick_Valid], eax
            mov eax, 1
            pop esi
            ret
    L0051db29:
            mov dword ptr [gCursorPos_LastClick_Valid], eax
            xor eax, eax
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
            nop
            nop
            nop
            nop
    }
}
