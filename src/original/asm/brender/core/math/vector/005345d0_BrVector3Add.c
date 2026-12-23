/* Original assembly of BrVector3Add. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005345d0
void C2_NAKED C2_HOOK_CDECL BrVector3Add(br_vector3* v1, const br_vector3* v2, const br_vector3* v3) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [esp + 4]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x01
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [ecx + 4]
            fadd dword ptr [eax + 4]
            fstp dword ptr [edx + 4]
            fld dword ptr [ecx + 8]
            fadd dword ptr [eax + 8]
            fstp dword ptr [edx + 8]
            ret
    }
}
