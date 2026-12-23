/* Original assembly of SSDXBlit. win32_ssdx.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00500bd0
void C2_NAKED C2_HOOK_FASTCALL SSDXBlit(void) {
    __asm {
            mov eax, dword ptr [gWindowed]
            mov edx, dword ptr [gAttached_surface]
            test eax, eax
            mov eax, dword ptr [gPrimary_surface]
            push 0
            push 0x1000000
            push offset gSSDXRect
            mov ecx, dword ptr [eax]
            push edx
            push offset gSSDXWindowPos
            push eax
            call dword ptr [ecx + 0x14]
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
