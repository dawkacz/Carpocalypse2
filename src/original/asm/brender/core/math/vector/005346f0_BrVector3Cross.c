/* Original assembly of BrVector3Cross. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005346f0
void C2_NAKED C2_HOOK_CDECL BrVector3Cross(br_vector3* v1, const br_vector3* v2, const br_vector3* v3) {
    __asm {
            mov ecx, dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 4]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 8]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fsubp st(1), st(0)
            fstp dword ptr [edx + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fsubp st(1), st(0)
            fstp dword ptr [edx + 8]
            ret
    }
}
