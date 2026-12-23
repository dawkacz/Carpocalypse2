/* Original assembly of BrQuatInvert. quat.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00535790
C2_NAKED br_quat* C2_HOOK_CDECL BrQuatInvert(br_quat* q, const br_quat* qq) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            mov eax, dword ptr [esp + 4]
            _emit 0xd9
        _emit 0x01
            fchs
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx + 4]
            fchs
            fstp dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fchs
            fstp dword ptr [eax + 8]
            fld dword ptr [ecx + 0xc]
            fstp dword ptr [eax + 0xc]
            ret
    }
}
