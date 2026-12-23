/* Original assembly of DoEnvSound. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00456af0
void C2_NAKED C2_HOOK_FASTCALL DoEnvSound(tSpecial_volume* pVolume, br_vector3* pP, tSpecial_volume_soundfx_type pType, tSpecial_volume_soundfx_data* pSound_data, float pSound_dist, br_vector3 *pSound_dir) {
    __asm {
            mov eax, dword ptr [gAmbient_sound]
            sub esp, 0xc
            test eax, eax
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            je L00456c51
            mov eax, dword ptr [esp + 0x18]
            cmp eax, -1
            je L00456c51
            test eax, eax
            jne L00456bf3
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchData_00589ea0]
            fnstsw ax
            test ah, 0x40
            jne L00456bdd
            mov ecx, dword ptr [esp + 0x24]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589f14]
            fnstsw ax
            test ah, 0x41
            jne L00456b8d
            fdivr qword ptr [gDOUBLE_00589ea8]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            jmp L00456ba1
    L00456b8d:
            fstp st(0)
            fld dword ptr [gMatchFloat_00589f08]
            fld dword ptr [gMatchData_00589ea0]
            fld dword ptr [gMatchData_00589ea0]
    L00456ba1:
            fld dword ptr [esp + 0x20]
            fld st(1)
            fxch st(1)
            fchs
            fxch st(4)
            fmul st(0), st(4)
            fxch st(3)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(3)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(3)
            fadd dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            fstp st(0)
            jmp L00456c25
    L00456bdd:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [esp + 8], eax
            mov dword ptr [esp + 0xc], ecx
            mov dword ptr [esp + 0x10], edx
            jmp L00456c25
    L00456bf3:
            push 0x41200000
            call SRandomPosNeg
            _emit 0xd8
        _emit 0x06
            push 0x41200000
            fstp dword ptr [esp + 0xc]
            call SRandomPosNeg
            fadd dword ptr [esi + 4]
            push 0x41200000
            fstp dword ptr [esp + 0x10]
            call SRandomPosNeg
            fadd dword ptr [esi + 8]
            fstp dword ptr [esp + 0x10]
    L00456c25:
            fld dword ptr [gMatchFloat_00589f18]
            fsub dword ptr [esp + 0x20]
            lea eax, [esp + 8]
            push eax
            fmul dword ptr [gMatchFloat_00589eb0]
            fmul dword ptr [gFLOAT_00589f1c]
            call _ftol
            mov edx, dword ptr [esp + 0x20]
            push eax
            mov ecx, edi
            call DoAnEnvironmentalSound
    L00456c51:
            pop edi
            pop esi
            add esp, 0xc
            ret 0x10
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
