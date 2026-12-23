/* Original assembly of BrVector2Scale. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534490
void C2_NAKED C2_HOOK_CDECL BrVector2Scale(br_vector2* v1, const br_vector2* v2, br_scalar s) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 4]
            fld dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x08
            _emit 0xd9
        _emit 0x19
            fld dword ptr [eax + 4]
            fmul dword ptr [esp + 0xc]
            fstp dword ptr [ecx + 4]
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
