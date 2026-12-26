/* Original assembly of DoSpecialCameraEffect. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00446340
void C2_NAKED C2_HOOK_FASTCALL DoSpecialCameraEffect(br_actor* pCamera, br_matrix34* pCamera_to_world) {
    __asm {
            push ecx
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            call UpdateTintedPolys
            mov eax, dword ptr [gOn_drugs]
            test eax, eax
            je L00446570
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00446570
            mov ecx, dword ptr [gHud_tinted2]
            call TurnTintedPolyOn
            call PDGetTotalTime
            fld qword ptr [gMatchDouble_00589d10]
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            fst dword ptr [esp + 8]
            _emit 0xd8
        _emit 0x35
        _emit 0xf4
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xd0
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x2c]
            _emit 0xd8
        _emit 0x35
        _emit 0xf8
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xd4
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x30]
            fstp dword ptr [esi + 0x30]
            _emit 0xd8
        _emit 0x35
        _emit 0xfc
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xd8
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x34]
            fstp dword ptr [esi + 0x34]
            _emit 0xd8
        _emit 0x35
        _emit 0x00
        _emit 0x12
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xdc
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x38]
            fstp dword ptr [esi + 0x38]
            _emit 0xd8
        _emit 0x35
        _emit 0x04
        _emit 0x12
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xe0
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x3c]
            fstp dword ptr [esi + 0x3c]
            _emit 0xd8
        _emit 0x35
        _emit 0x08
        _emit 0x12
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xe4
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x40]
            fstp dword ptr [esi + 0x40]
            _emit 0xd8
        _emit 0x35
        _emit 0x0c
        _emit 0x12
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xe8
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x44]
            fstp dword ptr [esi + 0x44]
            _emit 0xd8
        _emit 0x35
        _emit 0x10
        _emit 0x12
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xec
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 8]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x48]
            fstp dword ptr [esi + 0x48]
            _emit 0xd8
        _emit 0x35
        _emit 0x14
        _emit 0x12
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xf0
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fadd dword ptr [esi + 0x4c]
            fstp dword ptr [esi + 0x4c]
            jmp L0044662f
    L00446570:
            mov ecx, dword ptr [gHud_tinted2]
            call TurnTintedPolyOff
            mov edx, dword ptr [gLast_camera_special_volume]
            lea ecx, [edi + 0x24]
            push 0
            call FindSpecialVolume
            test eax, eax
            mov dword ptr [gLast_camera_special_volume], eax
            je L004465aa
            mov ecx, dword ptr [eax + 0x98]
            test ecx, ecx
            jne L004465aa
            mov ecx, esi
            call DoWobbleCamera
            mov eax, dword ptr [gLast_camera_special_volume]
    L004465aa:
            mov ecx, dword ptr [gHas_sky_texture]
            test ecx, ecx
            je L0044662f
            mov ecx, dword ptr [gSky_on]
            test ecx, ecx
            je L0044662f
            test eax, eax
            je L004465d2
            cmp dword ptr [eax + 0x9c], -2
            jne L004465d2
            mov eax, 1
            jmp L004465d4
    L004465d2:
            xor eax, eax
    L004465d4:
            mov ecx, dword ptr [gProgram_state+0x1bf8]
            xor edx, edx
            test ecx, ecx
            setne dl
            cmp edx, eax
            jne L0044662f
            mov eax, dword ptr [gSwap_sky_texture]
            mov dword ptr [gSwap_sky_texture], ecx
            mov ecx, dword ptr [gHorizon_material]
            mov dword ptr [gProgram_state+0x1bf8], eax
            test ecx, ecx
            mov dword ptr [gProgram_state+0x1bdc], eax
            je L0044662f
            test eax, eax
            je L0044662f
            mov dword ptr [ecx + 0x40], eax
            mov eax, dword ptr [gHorizon_material]
            push 0x7fff
            push eax
            call BrMaterialUpdate
            mov edx, dword ptr [gHorizon_material]
            mov ecx, dword ptr [gForward_sky_model]
            add esp, 8
            call MungeSkyVs
    L0044662f:
            mov ecx, dword ptr [gHud_tinted1]
            lea edx, [edi + 0x24]
            call SetTintedFromSpecialVolume
            mov ecx, dword ptr [gHud_tinted1]
            xor edi, edi
            call InWater
            mov ecx, dword ptr [gHud_tinted1]
            test eax, eax
            je L00446660
            call TurnTintedPolyOn
            mov edi, 1
            jmp L00446665
    L00446660:
            call TurnTintedPolyOff
    L00446665:
            test edi, edi
            je L00446670
            mov ecx, esi
            call DoWobbleCamera
    L00446670:
            pop edi
            pop esi
            pop ecx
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
