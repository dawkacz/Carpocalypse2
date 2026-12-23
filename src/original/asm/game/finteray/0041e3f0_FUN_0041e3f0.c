/* Original assembly of FUN_0041e3f0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041e3f0
void C2_NAKED C2_HOOK_FASTCALL FUN_0041e3f0(br_vector3* pRay_pos, br_vector3* pRay_dir, br_vector3* pHit_pos, br_scalar* pT, void* pRay_context) {
    __asm {
            sub esp, 0x18
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fmul dword ptr [gFloat_005896d4]
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fxch st(2)
            fmul dword ptr [gFloat_005896d4]
            fxch st(4)
            fmul dword ptr [gFloat_005896d4]
            fxch st(3)
            fmul dword ptr [gFloat_005896d4]
            fxch st(2)
            fstp dword ptr [esp + 4]
            mov edx, dword ptr [eax + 8]
            mov eax, dword ptr [esp + 0x20]
            fxch st(3)
            fstp dword ptr [esp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            push edx
            push eax
            fstp dword ptr [esp + 0x18]
            push ecx
            lea edx, [esp + 0x18]
            fstp dword ptr [esp + 0x20]
            lea ecx, [esp + 0xc]
            call RayCastInBox
            add esp, 0x18
            ret 0xc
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
