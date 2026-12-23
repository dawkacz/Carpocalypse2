/* Original assembly of DepthEffectSky. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00445cb0
void C2_NAKED C2_HOOK_FASTCALL DepthEffectSky(br_pixelmap* pRender_buffer, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0xc]
            push esi
            push edi
            fld dword ptr [ebx + 0x18]
            fld dword ptr [ebx + 0x20]
            fpatan
            fmul qword ptr [gMatchDouble_00589cd8]
            call _ftol
            mov ecx, dword ptr [gProgram_state+0x4c]
            mov edi, eax
            test ecx, ecx
            jne L00445cfa
            mov eax, dword ptr [gAction_replay_camera_mode]
            mov ecx, eax
            imul ecx, dword ptr [gPed_676914]
            test ecx, ecx
            jne L00445cfa
            cmp eax, 8
            je L00445cfa
            mov eax, dword ptr [gAdapt_sky_model_for_cockpit]
            test eax, eax
            je L00445e11
    L00445cfa:
            mov eax, dword ptr [gRendering_mirror]
            test eax, eax
            je L00445d0b
            mov esi, dword ptr [gRearview_sky_actor]
            jmp L00445d54
    L00445d0b:
            mov ecx, dword ptr [gCamera]
            mov esi, dword ptr [gForward_sky_actor]
            mov eax, dword ptr [ecx + 0x5c]
            mov dx, word ptr [eax + 6]
            cmp word ptr [gOld_fov], dx
            jne L00445d37
            fld dword ptr [gOld_yon]
            fcomp dword ptr [eax + 0xc]
            fnstsw ax
            test ah, 0x40
            jne L00445d54
    L00445d37:
            mov word ptr [gOld_fov], dx
            mov edx, dword ptr [ecx + 0x5c]
            mov eax, dword ptr [edx + 0xc]
            mov edx, dword ptr [gForward_sky_model]
            mov dword ptr [gOld_yon], eax
            call MungeSkyModel
    L00445d54:
            lea ecx, [esi + 0x2c]
            push edi
            push ecx
            call BrMatrix34RotateY
            mov edx, dword ptr [ebx + 0x24]
            and edi, 0xffff
            mov dword ptr [esi + 0x50], edx
            mov eax, dword ptr [ebx + 0x28]
            mov dword ptr [esi + 0x54], eax
            mov ecx, dword ptr [ebx + 0x2c]
            mov dword ptr [esi + 0x58], ecx
            mov edx, dword ptr [gHorizon_material]
            mov eax, 0x3f800000
            mov dword ptr [esp + 0x1c], edi
            fild dword ptr [esp + 0x1c]
            mov dword ptr [edx + 0x24], eax
            mov ecx, dword ptr [gHorizon_material]
            add esp, 8
            fmul qword ptr [gMatchDouble_00589ce0]
            mov dword ptr [ecx + 0x28], 0
            mov edx, dword ptr [gHorizon_material]
            push 0x7fff
            mov dword ptr [edx + 0x2c], 0
            mov ecx, dword ptr [gHorizon_material]
            xor edx, edx
            mov dword ptr [ecx + 0x30], eax
            mov dx, word ptr [gSky_image_width]
            mov dword ptr [esp + 0x18], edx
            mov eax, dword ptr [gHorizon_material]
            fild dword ptr [esp + 0x18]
            fmul qword ptr [gMatchDouble_00589ce0]
            fxch st(1)
            fxch st(1)
            fdivp st(1), st(0)
            fchs
            fstp dword ptr [eax + 0x34]
            mov ecx, dword ptr [gHorizon_material]
            mov dword ptr [ecx + 0x38], 0
            mov edx, dword ptr [gHorizon_material]
            push edx
            call BrMaterialUpdate
            add esp, 8
            mov byte ptr [esi + 0x20], 4
            push esi
            call BrZbsSceneRenderAdd
            add esp, 4
            mov byte ptr [esi + 0x20], 1
    L00445e11:
            pop edi
            pop esi
            pop ebx
            ret 8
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
