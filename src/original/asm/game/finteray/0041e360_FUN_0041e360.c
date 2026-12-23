/* Original assembly of FUN_0041e360. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041e360
void C2_NAKED C2_HOOK_FASTCALL FUN_0041e360(br_vector3* pRay_pos, br_vector3* pRay_dir, br_vector3* pNor, br_scalar* pT) {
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
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x1c]
            lea eax, [esp + 0x20]
            push 0
            fstp dword ptr [esp + 4]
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
            fstp dword ptr [esp + 8]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            push eax
            mov eax, dword ptr [gTrack_actor]
            fstp dword ptr [esp + 0x18]
            push ecx
            push edx
            fstp dword ptr [esp + 0x24]
            push eax
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x14]
            call ActorFindFace
            add esp, 0x18
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
