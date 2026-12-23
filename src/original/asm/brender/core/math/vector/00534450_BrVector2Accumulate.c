/* Original assembly of BrVector2Accumulate. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534450
void C2_NAKED C2_HOOK_CDECL BrVector2Accumulate(br_vector2* v1, const br_vector2* v2) {
    __asm {
            mov eax, dword ptr [esp + 4]
            mov ecx, dword ptr [esp + 8]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x01
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx + 4]
            fadd dword ptr [eax + 4]
            fstp dword ptr [eax + 4]
            ret
    }
}
