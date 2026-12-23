/* Original assembly of ClampObjectSpin. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bd720
extern int C2_NAKED C2_HOOK_FASTCALL ClampObjectSpin(tPhysics_object* pObject) {
    __asm {
            push ecx
            push esi
            mov esi, ecx
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 4]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a824]
            fstp st(1)
            fcom dword ptr [gFLOAT_0058a828]
            fnstsw ax
            test ah, 0x41
            jne L004bd7e4
            fsqrt
            mov eax, dword ptr [esi + 0x1e4]
            test eax, eax
            fmul dword ptr [gFLOAT_0058a82c]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld st(2)
            fadd st(0), st(0)
            fld dword ptr [esi + 0x7c]
            fxch st(3)
            fdiv st(0), st(1)
            fxch st(2)
            fdiv st(0), st(1)
            fxch st(3)
            fdiv st(0), st(1)
            fxch st(2)
            fstp dword ptr [esi + 0x74]
            fxch st(2)
            fstp dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x7c]
            je L004bd7bb
            mov eax, dword ptr [eax + 4]
            fld dword ptr [eax + 0x74]
            fdiv st(0), st(1)
            fstp dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x78]
            fdiv st(0), st(1)
            fstp dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x7c]
            fdiv st(0), st(1)
            fstp dword ptr [eax + 0x7c]
    L004bd7bb:
            fstp st(0)
            fld st(0)
            fmul st(0), st(1)
            push ecx
            mov ecx, esi
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fstp st(0)
            call FUN_004bc8e0
            mov eax, dword ptr [esi + 0x198]
            test eax, eax
            je L004bd7dc
            mov ecx, esi
            call eax
    L004bd7dc:
            mov eax, 1
            pop esi
            pop ecx
            ret
    L004bd7e4:
            fstp st(0)
            xor eax, eax
            pop esi
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
