/* Original assembly of SSDXBlitOrFlip. win32_ssdx.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00500b90
void C2_NAKED C2_HOOK_FASTCALL SSDXBlitOrFlip(void) {
    __asm {
            mov eax, dword ptr [gWindowed]
            test eax, eax
            mov eax, dword ptr [gPrimary_surface]
            mov ecx, dword ptr [eax]
            je L00500bbd
            mov edx, dword ptr [gAttached_surface]
            push 0
            push 0x1000000
            push offset gSSDXRect
            push edx
            push offset gSSDXWindowPos
            push eax
            call dword ptr [ecx + 0x14]
            ret
    L00500bbd:
            push 1
            push 0
            push eax
            call dword ptr [ecx + 0x2c]
            ret
    }
}
