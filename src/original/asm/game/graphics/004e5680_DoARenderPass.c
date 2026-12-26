/* Original assembly of DoARenderPass. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e5680
void C2_NAKED C2_HOOK_FASTCALL DoARenderPass(br_matrix34* pMat34, br_actor* pCamera, br_pixelmap* pColour, br_pixelmap* pDepth, float pYon_factor, int pShadows, int pEffects, int pEffects_extra) {
    __asm {
            sub esp, 0x14
            fld dword ptr [esp + 0x20]
            push ebx
            mov ebx, edx
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0x5c]
            mov esi, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x10], ecx
            push edi
            fmul dword ptr [eax + 0xc]
            mov ecx, dword ptr [eax + 0xc]
            push -1
            push esi
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esp + 0x24], ecx
            fstp dword ptr [eax + 0xc]
            call BrPixelmapFill
            mov eax, dword ptr [gAFE]
            xor edi, edi
            add esp, 8
            cmp eax, edi
            jne L004e586b
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [esp + 0x30], edi
            cmp eax, edi
            je L004e586b
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            cmp eax, 6
            je L004e56ef
            cmp eax, 7
            jne L004e586b
    L004e56ef:
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [gUniverse_actor]
            push esi
            push eax
            push ebx
            push ecx
            call BrZbsSceneRenderBegin
            mov eax, dword ptr [gNumber_of_net_players]
            add esp, 0x10
            cmp eax, edi
            jle L004e5780
            mov esi, offset gNet_players+0xc8
    L004e5713:
            mov eax, dword ptr [esi - 0x48]
            test eax, eax
            jne L004e5722
            cmp edi, dword ptr [gIt_or_fox]
            jne L004e576c
    L004e5722:
            mov ecx, dword ptr [esi]
            call IsCarCloaked
            test eax, eax
            jne L004e576c
            mov ebp, dword ptr [esi]
            mov dword ptr [esp + 0x10], ebp
            mov edx, dword ptr [ebp + 0x10]
            cmp byte ptr [edx + 0x20], 1
            je L004e576c
            mov eax, dword ptr [esp + 0x30]
            lea ecx, [ebp + 0x12ec]
            inc eax
            mov edx, 6
            mov dword ptr [esp + 0x30], eax
    L004e5750:
            mov eax, dword ptr [ecx]
            test eax, eax
            je L004e575a
            mov byte ptr [eax + 0x20], 1
    L004e575a:
            add ecx, 4
            dec edx
            jne L004e5750
            mov eax, dword ptr [ebp + 0x10]
            push eax
            call BrZbsSceneRenderAdd
            add esp, 4
    L004e576c:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L004e5713
            mov esi, dword ptr [esp + 0x2c]
    L004e5780:
            call BrZbsSceneRenderEnd
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L004e586b
            mov eax, dword ptr [gHud_tinted4]
            cmp eax, -1
            jne L004e57bb
            push 0
            push 0
            push 2
            push 3
            push 0x1e0
            push 0x280
            xor edx, edx
            xor ecx, ecx
            call CreateTintedPoly
            mov dword ptr [gHud_tinted4], eax
    L004e57bb:
            mov ecx, eax
            call TurnTintedPolyOn
            mov ecx, dword ptr [gHud_tinted4]
            call ProcessTintedPoly
            call RenderTintedPolys
            mov ecx, dword ptr [gHud_tinted4]
            call TurnTintedPolyOff
            mov ecx, dword ptr [esp + 0x28]
            mov edx, dword ptr [gUniverse_actor]
            push esi
            push ecx
            push ebx
            push edx
            call BrZbsSceneRenderBegin
            mov eax, dword ptr [gNumber_of_net_players]
            add esp, 0x10
            xor ebp, ebp
            test eax, eax
            jle L004e585b
            mov ebx, offset gNet_players+0xc8
    L004e5803:
            mov eax, dword ptr [ebx - 0x48]
            test eax, eax
            jne L004e5812
            cmp ebp, dword ptr [gIt_or_fox]
            jne L004e5847
    L004e5812:
            mov esi, dword ptr [ebx]
            mov dword ptr [esp + 0x10], esi
            mov eax, dword ptr [esi + 0x10]
            cmp byte ptr [eax + 0x20], 1
            je L004e5847
            add esi, 0x12ec
            mov edi, 6
    L004e582c:
            mov eax, dword ptr [esi]
            test eax, eax
            je L004e5841
            mov byte ptr [eax + 0x20], 0
            mov ecx, dword ptr [esi]
            push ecx
            call BrZbsSceneRenderAdd
            add esp, 4
    L004e5841:
            add esi, 4
            dec edi
            jne L004e582c
    L004e5847:
            mov eax, dword ptr [gNumber_of_net_players]
            inc ebp
            add ebx, 0xd4
            cmp ebp, eax
            jl L004e5803
            mov ebx, dword ptr [esp + 0x18]
    L004e585b:
            call BrZbsSceneRenderEnd
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 0x10]
            mov byte ptr [eax + 0x20], 1
    L004e586b:
            mov edi, dword ptr [esp + 0x28]
            mov eax, dword ptr [gBack_screen]
            mov esi, edi
            mov cx, word ptr [edi + 0x34]
            cmp cx, word ptr [eax + 0x34]
            jne L004e5882
            mov esi, eax
    L004e5882:
            mov eax, dword ptr [gProgram_state+0x1bf8]
            test eax, eax
            mov eax, dword ptr [gLast_camera_special_volume]
            je L004e589e
            test eax, eax
            je L004e590b
            mov ecx, dword ptr [eax + 0x9c]
            test ecx, ecx
            jl L004e590b
    L004e589e:
            mov edx, dword ptr [gProgram_state+0x1be0]
            cmp edx, 1
            je L004e58d2
            mov ecx, dword ptr [gSwap_depth_effect_type]
            cmp ecx, 1
            je L004e58d2
            test edx, edx
            je L004e58ce
            test ecx, ecx
            je L004e58ce
            test eax, eax
            je L004e58ce
            mov edx, dword ptr [eax + 0x9c]
            test edx, edx
            jge L004e58d7
            xor edx, edx
            jmp L004e58d7
    L004e58ce:
            xor edx, edx
            jmp L004e58d7
    L004e58d2:
            mov edx, 0xff
    L004e58d7:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004e5a35
            mov eax, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [eax + 0x74]
            cmp eax, 6
            je L004e58fa
            cmp eax, 7
            jne L004e5a35
    L004e58fa:
            mov ecx, dword ptr [gRender_palette]
            mov eax, dword ptr [ecx + 8]
            mov ecx, dword ptr [eax + edx*4]
            call SetSkyColour
    L004e590b:
            mov esi, dword ptr [esp + 0x2c]
            mov edx, dword ptr [gUniverse_actor]
            push esi
            push edi
            push ebx
            push edx
            call BrZbsSceneRenderBegin
            mov ebp, dword ptr [esp + 0x24]
            add esp, 0x10
            mov edx, esi
            mov ecx, edi
            push ebp
            push ebx
            call DepthEffectSky
            call BrZbsSceneRenderEnd
    L004e5935:
            mov edx, ebp
            mov ecx, ebx
            call DoSpecialCameraEffect
            mov eax, dword ptr [esp + 0x34]
            test eax, eax
            je L004e5958
            mov ecx, dword ptr [gUniverse_actor]
            push ebp
            push ebx
            mov edx, offset gProgram_state+0x1ba0
            call RenderShadows
    L004e5958:
            mov eax, dword ptr [gUniverse_actor]
            push esi
            push edi
            push ebx
            push eax
            call BrZbsSceneRenderBegin
            add esp, 0x10
            mov edi, 4
            mov esi, offset gOther_selfs+0xc
    L004e5973:
            cmp esi, offset gOther_selfs+0x4
            je L004e598f
            push edi
            call BrSetScreenZOffset
            mov ecx, dword ptr [esi]
            add esp, 4
            push ecx
            call BrZbsSceneRenderAdd
            add esp, 4
    L004e598f:
            sub esi, 4
            dec edi
            cmp esi, offset gMatchData_0074d640
            jg L004e5973
            push 0
            call BrSetScreenZOffset
            mov ecx, dword ptr [gUniverse_actor]
            add esp, 4
            mov edx, offset gProgram_state+0x1ba0
            push ebp
            push ebx
            call ProcessTrack
            mov edx, dword ptr [gNon_track_actor]
            push edx
            call BrZbsSceneRenderAdd
            add esp, 4
            call RenderLimbs
            mov esi, dword ptr [esp + 0x2c]
            mov edi, dword ptr [esp + 0x28]
            push ebp
            push ebx
            mov edx, esi
            mov ecx, edi
            call RenderLollipops
            mov eax, dword ptr [esp + 0x38]
            test eax, eax
            je L004e5a1b
            mov eax, dword ptr [gFrame_period]
            mov edx, esi
            push eax
            push ebp
            push ebx
            mov ecx, edi
            call RenderSparks
            mov ecx, dword ptr [gFrame_period]
            mov edx, esi
            push ecx
            push ebp
            push ebx
            mov ecx, edi
            call RenderSmoke
            mov edx, dword ptr [gFrame_period]
            mov ecx, edi
            push edx
            push ebp
            push ebx
            mov edx, esi
            call RenderElectroBastardRays
    L004e5a1b:
            call BrZbsSceneRenderEnd
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x1c]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [ecx + 0xc], eax
            pop ebx
            add esp, 0x14
            ret 0x18
    L004e5a35:
            cmp byte ptr [esi + 0x2c], 3
            je L004e5a54
            mov ecx, dword ptr [gRender_palette]
            call PaletteEntry16Bit
            and eax, 0xffff
            mov edx, eax
            mov ecx, edx
            shl ecx, 0x10
            or edx, ecx
    L004e5a54:
            push edx
            push esi
            call BrPixelmapFill
            mov ebp, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esp + 0x34]
            add esp, 8
            jmp L004e5935
            nop
            nop
            nop
            nop
            nop
    }
}
