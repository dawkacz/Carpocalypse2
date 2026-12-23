/* Original assembly of Colour24BitTo16Bit. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00517050
tU16 C2_NAKED C2_HOOK_FASTCALL Colour24BitTo16Bit(br_colour pColour) {
    __asm {
            mov edx, dword ptr [gBack_screen]
            xor eax, eax
            mov al, byte ptr [edx + 0x2c]
            sub eax, 4
            je L00517094
            dec eax
            je L00517071
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            ret
    L00517071:
            mov eax, ecx
            mov edx, ecx
            shr eax, 3
            and eax, 0x1f0000
            and edx, 0xfc00
            or eax, edx
            and ecx, 0xf8
            shr eax, 2
            or eax, ecx
            shr eax, 3
            ret
    L00517094:
            mov eax, ecx
            mov edx, ecx
            shr eax, 3
            and eax, 0x1f0000
            and edx, 0xf800
            or eax, edx
            and ecx, 0xf8
            shr eax, 3
            or eax, ecx
            shr eax, 3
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
    }
}
