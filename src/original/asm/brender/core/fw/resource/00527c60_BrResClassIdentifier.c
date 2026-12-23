/* Original assembly of BrResClassIdentifier. resource.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00527c60
C2_NAKED char* C2_HOOK_CDECL BrResClassIdentifier(br_uint_8 res_class) {
    __asm {
            mov eax, dword ptr [esp + 4]
            and eax, 0xff
            mov eax, dword ptr [eax*4 + fw+0x18]
            test eax, eax
            je L00527c78
            mov eax, dword ptr [eax + 4]
            ret
    L00527c78:
            mov eax, offset gMatchString_006654a0
            ret
            nop
            nop
    }
}
