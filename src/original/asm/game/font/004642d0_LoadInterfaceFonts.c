/* Original assembly of LoadInterfaceFonts. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004642d0
void C2_NAKED C2_HOOK_FASTCALL LoadInterfaceFonts(void) {
    __asm {
            mov eax, dword ptr [gInterface_fonts_loaded]
            test eax, eax
            jne L004643eb
            mov eax, dword ptr [gInitial_count_font_texture_pages]
            push 0
            mov edx, 0x10
            mov ecx, offset gMatchString_0059b03c
            mov dword ptr [gSize_font_texture_pages], eax
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059b034
            push 1
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059b03c
            push 2
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059b034
            push 3
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059b02c
            push 0xa
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059b024
            push 0xb
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059b01c
            push 4
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059b014
            push 5
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059b00c
            push 6
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059b014
            push 7
            call CreatePolyFont
            mov edx, 0x40
            mov ecx, offset gMatchString_0059b004
            push 8
            call CreatePolyFont
            mov edx, offset gMatchString_0059affc
            mov ecx, 9
            push 0x40
            push 0x3f800000
            call CreatePolyFontWithTimerFix
            mov edx, offset gMatchString_0059aff0
            mov ecx, 0x1a
            push 0x10
            push 0x3f800000
            call CreatePolyFontWithTimerFix
            mov ecx, dword ptr [gSize_font_texture_pages]
            mov eax, dword ptr [gInitial_count_font_texture_pages]
            sub ecx, eax
            mov dword ptr [gInterface_fonts_loaded], 1
            mov dword ptr [gInterface_polyfont_texture_pages], ecx
    L004643eb:
            ret
            nop
            nop
            nop
            nop
    }
}
