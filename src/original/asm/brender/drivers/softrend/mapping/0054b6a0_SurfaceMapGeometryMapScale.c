/* Original assembly of SurfaceMapGeometryMapScale. mapping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054b6a0
void C2_NAKED C2_HOOK_CDECL SurfaceMapGeometryMapScale(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {
    __asm {
            mov eax, dword ptr [esp + 4]
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x76c]
            _emit 0xd8
        _emit 0x09
            fstp dword ptr [edx + 0x20]
            fld dword ptr [ecx + 4]
            fmul dword ptr [eax + 0x778]
            fstp dword ptr [edx + 0x24]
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
            nop
    }
}
