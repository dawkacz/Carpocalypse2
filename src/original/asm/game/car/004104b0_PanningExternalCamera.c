/* Original assembly of PanningExternalCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004104b0
void C2_NAKED C2_HOOK_FASTCALL PanningExternalCamera(tCar_spec* c, tU32 pTime) {
    __asm {
            sub esp, 0x20
            mov eax, dword ptr [gCamera]
            push esi
            add eax, 0x2c
            mov esi, ecx
            push edi
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fsub dword ptr [esi + 0x4c]
            fxch st(1)
            fsub dword ptr [esi + 0x50]
            lea edi, [esi + 0x4c]
            fld dword ptr [eax + 0x2c]
            fsub dword ptr [esi + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 8]
            fstp st(0)
            fld dword ptr [esp + 8]
            fcomp qword ptr [gDOUBLE_00589478]
            fnstsw ax
            test ah, 0x41
            je L0041054c
            mov eax, dword ptr [gSwitch_time]
            test eax, eax
            je L00410540
            call ARReplayPlaying
            test eax, eax
            je L0041052e
            call GetTotalTime
            cmp eax, dword ptr [gSwitch_time]
            jmp L00410539
    L0041052e:
            call GetTotalTime
            cmp dword ptr [gSwitch_time], eax
    L00410539:
            sbb eax, eax
            inc eax
            test eax, eax
            jne L0041054c
    L00410540:
            mov dword ptr [gCamera_incident_flag], 1
            jmp L004105cb
    L0041054c:
            mov eax, dword ptr [gCamera_incident_flag]
            test eax, eax
            jne L00410566
            fld dword ptr [esp + 8]
            fcomp qword ptr [gDOUBLE_005894a8]
            fnstsw ax
            test ah, 0x41
            jne L004105cb
    L00410566:
            fld dword ptr [esp + 8]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L004105c4
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0xc]
            lea edx, [esp + 8]
            push ecx
            fld dword ptr [eax + 0x50]
            fsub dword ptr [edi]
            push edx
            lea edx, [esp + 0x18]
            mov ecx, edi
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [edi + 4]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [edi + 8]
            lea eax, [esp + 0x24]
            push eax
            fstp dword ptr [esp + 0x24]
            call FindFace
            fld dword ptr [esp + 8]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L004105cb
    L004105c4:
            mov ecx, esi
            call SetUpPanningCamera
    L004105cb:
            mov ecx, dword ptr [gCamera]
            push 0x3f800000
            lea edx, [ecx + 0x2c]
            mov ecx, edi
            call PointCameraAtCar
            pop edi
            pop esi
            add esp, 0x20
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
    }
}
