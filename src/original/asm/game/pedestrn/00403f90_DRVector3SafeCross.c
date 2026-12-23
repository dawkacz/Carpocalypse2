/* Original assembly of DRVector3SafeCross. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00403f90
void C2_NAKED C2_HOOK_FASTCALL DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB) {
    __asm {
            mov eax, dword ptr [esp + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [edx + 8]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x19
            fld dword ptr [eax + 8]
            fld dword ptr [edx + 8]
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fsubp st(2), st(0)
            fabs
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [eax + 4]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(2)
            fcomp dword ptr [gMatchFloat_00589360]
            fxch st(1)
            fsubp st(1), st(0)
            fnstsw ax
            fst dword ptr [esp + 4]
            fstp dword ptr [ecx + 8]
            test ah, 1
            je L0040414d
            fld dword ptr [ecx + 4]
            fabs
            fcomp dword ptr [gMatchFloat_00589360]
            fnstsw ax
            test ah, 1
            je L0040414d
            fld dword ptr [esp + 4]
            fabs
            fcomp dword ptr [gMatchFloat_00589360]
            fnstsw ax
            test ah, 1
            je L0040414d
            fld dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x02
            fabs
            fxch st(1)
            fld st(1)
            fxch st(1)
            fabs
            fstp dword ptr [esp + 4]
            fcomp dword ptr [esp + 4]
            fnstsw ax
            test ah, 0x41
            je L00404095
            fld dword ptr [edx + 8]
            fabs
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L00404095
            fstp st(0)
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fmul dword ptr [g_Ped_x_unit_vector+0x8]
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector+0x4]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edx + 8]
            fld dword ptr [g_Ped_x_unit_vector+0x8]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [g_Ped_x_unit_vector+0x4]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 8]
            ret 4
    L00404095:
            fld dword ptr [esp + 4]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L00404103
            fld dword ptr [edx + 8]
            fabs
            fld dword ptr [esp + 4]
            fcompp
            fnstsw ax
            test ah, 0x41
            je L00404103
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fmul dword ptr [g_Ped_y_unit_vector+0x8]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector+0x4]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edx + 8]
            fld dword ptr [g_Ped_y_unit_vector+0x8]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [g_Ped_y_unit_vector+0x4]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 8]
            ret 4
    L00404103:
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fmul dword ptr [g_Ped_z_unit_vector+0x8]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector+0x4]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edx + 8]
            fld dword ptr [g_Ped_z_unit_vector+0x8]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [g_Ped_z_unit_vector+0x4]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 8]
    L0040414d:
            ret 4
    }
}
