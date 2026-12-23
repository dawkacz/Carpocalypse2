/* Original assembly of InstantDepthChange. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00445340
void C2_NAKED C2_HOOK_FASTCALL InstantDepthChange(tDepth_effect_type pType, br_pixelmap* pSky_texture, int pStart, int pEnd, int pRed, int pGreen, int pBlue, int pParam_8) {
    __asm {
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            cmp ebx, -1
            push edi
            jne L00445354
            mov edi, 3
            mov esi, edi
            jmp L0044535c
    L00445354:
            mov esi, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x14]
    L0044535c:
            mov eax, dword ptr [gHorizon_material]
            mov dword ptr [gProgram_state+0x1bf8], edx
            push 0x7fff
            mov dword ptr [eax + 0x40], edx
            mov ecx, dword ptr [gHorizon_material]
            push ecx
            call BrMaterialUpdate
            mov edx, dword ptr [gHorizon_material]
            mov ecx, dword ptr [gForward_sky_model]
            add esp, 8
            call MungeSkyVs
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x24]
            mov dword ptr [gProgram_state+0x1bec], eax
            mov dword ptr [gProgram_state+0x1bd0], eax
            mov eax, dword ptr [gNo_fog]
            test eax, eax
            mov dword ptr [gProgram_state+0x1be0], ebx
            mov dword ptr [gProgram_state+0x1be4], edi
            mov dword ptr [gProgram_state+0x1be8], esi
            mov dword ptr [gProgram_state+0x1bf0], ecx
            mov dword ptr [gProgram_state+0x1bf4], edx
            mov dword ptr [gProgram_state+0x1bc4], ebx
            mov dword ptr [gProgram_state+0x1bc8], edi
            mov dword ptr [gProgram_state+0x1bcc], esi
            mov dword ptr [gProgram_state+0x1bd4], ecx
            mov dword ptr [gProgram_state+0x1bd8], edx
            je L004454f1
            mov eax, dword ptr [esp + 0x28]
            test eax, eax
            je L004454f1
            mov eax, dword ptr [gTrack_actor]
            test eax, eax
            je L00445411
            push offset FogAccordingToGPSCDE
            push eax
            call ProcessMaterials
            add esp, 8
    L00445411:
            mov eax, dword ptr [gNon_track_actor]
            test eax, eax
            je L00445428
            push offset FogAccordingToGPSCDE
            push eax
            call ProcessMaterials
            add esp, 8
    L00445428:
            mov eax, dword ptr [gCurrent_race+0x90]
            xor ebp, ebp
            test eax, eax
            jle L00445484
            mov ebx, offset gCurrent_race+0xcf0
    L00445438:
            mov esi, dword ptr [ebx]
            xor edi, edi
            mov eax, dword ptr [esi + 0xe14]
            test eax, eax
            jle L0044546e
    L00445446:
            mov edx, edi
            mov ecx, esi
            call SwitchCarModels
            mov edx, dword ptr [esi + 0xe0c]
            push offset FogAccordingToGPSCDE
            push edx
            call ProcessMaterials
            mov eax, dword ptr [esi + 0xe14]
            add esp, 8
            inc edi
            cmp edi, eax
            jl L00445446
    L0044546e:
            xor edx, edx
            mov ecx, esi
            call SwitchCarModels
            mov eax, dword ptr [gCurrent_race+0x90]
            inc ebp
            add ebx, 0x10
            cmp ebp, eax
            jl L00445438
    L00445484:
            push offset gMatchString_00591224
            call BrMaterialFind
            add esp, 4
            test eax, eax
            je L0044549c
            mov ecx, eax
            call FogAccordingToGPSCDE
    L0044549c:
            push offset gMatchString_00591218
            call BrMaterialFind
            add esp, 4
            test eax, eax
            je L004454b4
            mov ecx, eax
            call FogAccordingToGPSCDE
    L004454b4:
            mov esi, offset gMaterial
    L004454b9:
            mov ecx, dword ptr [esi]
            call FogAccordingToGPSCDE
            add esi, 4
            cmp esi, offset gHUDsquare_actor
            jl L004454b9
            mov esi, offset gCurrent_race+0xf2c
    L004454d0:
            mov ecx, dword ptr [esi]
            test ecx, ecx
            je L004454db
            call FogAccordingToGPSCDE
    L004454db:
            add esi, 0x28
            cmp esi, offset gCost_APO+0x4
            jl L004454d0
            mov ecx, dword ptr [gDefault_track_material]
            call FogAccordingToGPSCDE
    L004454f1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x18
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
