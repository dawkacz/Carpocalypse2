/* Original assembly of PDConvertToASCIILessThan128. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051afe0
char C2_NAKED C2_HOOK_FASTCALL PDConvertToASCIILessThan128(char pChar) {
    __asm {
            push ecx
            push ebx
            mov bl, cl
            cmp bl, 0x80
            mov byte ptr [esp + 4], bl
            jb L0051b018
            push esi
            mov esi, dword ptr [esp + 8]
            and esi, 0xff
            xor eax, eax
            mov al, byte ptr [esi + gMatchString_006620d0]
            push eax
            push offset gMatchFloat_00662644
            call dr_dprintf
            mov al, byte ptr [esi + gMatchString_006620d0]
            add esp, 8
            pop esi
            pop ebx
            pop ecx
            ret
    L0051b018:
            mov ecx, dword ptr [esp + 4]
            and ecx, 0xff
            push ecx
            push offset gMatchFloat_00662644
            call dr_dprintf
            add esp, 8
            mov al, bl
            pop ebx
            pop ecx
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
    }
}
