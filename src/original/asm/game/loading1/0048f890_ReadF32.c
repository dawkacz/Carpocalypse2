/* Original assembly of ReadF32. loading1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0048f890
float C2_NAKED C2_HOOK_FASTCALL ReadF32(FILE* pF) {
    __asm {
            push ecx
            push ecx
            push 1
            mov edx, 4
            lea ecx, [esp + 8]
            call PFfread
            mov eax, dword ptr [esp]
            mov dword ptr [esp], eax
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
    }
}
