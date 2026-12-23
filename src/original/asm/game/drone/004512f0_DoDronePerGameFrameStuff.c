/* Original assembly of DoDronePerGameFrameStuff. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004512f0
void C2_NAKED C2_HOOK_FASTCALL DoDronePerGameFrameStuff(void) {
    __asm {
            mov eax, dword ptr [gDrone_path_model_actor]
            push ebp
            push esi
            push edi
            test eax, eax
            je L00451360
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            test ecx, ecx
            je L00451360
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L00451360
            mov eax, dword ptr [gSelected_drone_path_node_index]
            test eax, eax
            jl L00451360
            mov edx, dword ptr [gMat_lt_grn]
            push edx
            mov edx, dword ptr [gMat_dk_grn]
            push edx
            mov edx, dword ptr [gProgram_state+0xbc]
            add edx, 0x50
            push edx
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            lea eax, [edx + eax*4]
            xor edx, edx
            push eax
            push 0
            call MakeAISimpleEditSectionHere
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            push 0x7fff
            push ecx
            call BrModelUpdate
            add esp, 8
    L00451360:
            mov eax, dword ptr [gSelected_edit_drone_path]
            test eax, eax
            jl L00451387
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov eax, dword ptr [gNext_drone_edit_path_munge]
            cmp edx, eax
            jbe L00451387
            mov dword ptr [gSelected_edit_drone_path], 0xffffffff
            call InitialiseEditModelsEtc
    L00451387:
            mov ecx, dword ptr [gSelected_drone_path_index]
            test ecx, ecx
            jl L004513e3
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            xor edx, edx
            mov esi, 0x3e8
            div esi
            mov eax, ecx
            cmp edx, 0x2bc
            jbe L004513c7
            shl eax, 5
            mov edx, dword ptr [gDrone_specs]
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [edx + ecx*8 + 0xec]
            mov byte ptr [eax + 0x20], 7
            jmp L004513e3
    L004513c7:
            shl eax, 5
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [gDrone_specs]
            mov edx, dword ptr [ecx + eax*8 + 0xec]
            mov byte ptr [edx + 0x20], 4
    L004513e3:
            mov eax, dword ptr [gDrones_unmodified]
            mov dword ptr [gINT_006844fc], 0
            test eax, eax
            mov dword ptr [gINT_006820d4], 0
            je L0045160e
            mov eax, dword ptr [gCount_drones]
            xor ebp, ebp
            test eax, eax
            jle L0045160e
            xor edi, edi
    L00451415:
            mov eax, dword ptr [gDrone_specs]
            fld dword ptr [gTrack_drone_min_y]
            _emit 0xd8
        _emit 0x25
        _emit 0xa8
        _emit 0x9d
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [eax + edi + 0xec]
            lea esi, [eax + edi]
            fcomp dword ptr [ecx + 0x54]
            fnstsw ax
            test ah, 0x41
            jne L004514a4
            mov edx, dword ptr [esi + 0x38]
            mov eax, dword ptr [esi]
            push 5
            push edx
            push eax
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x38]
            add esp, 0x10
            cmp eax, 5
            je L004515cc
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            test eax, eax
            je L00451470
            mov edx, 4
            mov ecx, esi
            call eax
    L00451470:
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov edx, dword ptr [esi + 0x3c]
            mov eax, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x30], ecx
            mov dword ptr [esi + 0x40], edx
            mov dword ptr [esi + 0x3c], eax
            mov dword ptr [esi + 0x38], 5
            mov eax, dword ptr [gDrone_state_functions+0x14]
            test eax, eax
            je L004515cc
            xor edx, edx
            mov ecx, esi
            call eax
            jmp L004515cc
    L004514a4:
            call CalcRenderBoundsCentre
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [ecx + 0x10]
            mov ecx, dword ptr [esi + 0xec]
            add ecx, 0x50
            call dword ptr [edx*4 + gDrone_form_within_rendering_distance_functions]
            test al, al
            mov byte ptr [esi + 0x45], al
            jne L004514eb
            mov eax, dword ptr [esi + 4]
            test byte ptr [eax + 0x2c], 4
            jne L004514e6
            mov ecx, dword ptr [esi + 0xec]
            mov eax, dword ptr [eax + 0x10]
            add ecx, 0x50
            call dword ptr [eax*4 + gDrone_form_within_processing_distance_functions]
            test eax, eax
            je L004514eb
    L004514e6:
            mov eax, 1
    L004514eb:
            test eax, eax
            je L004515ae
            mov al, byte ptr [esi + 0x45]
            test al, al
            je L00451507
            mov eax, dword ptr [gFirst_drone_processing]
            test eax, eax
            je L004515b7
    L00451507:
            mov eax, dword ptr [gShow_drone_paths]
            test eax, eax
            jne L004515b7
            mov al, byte ptr [esi + 0x44]
            test al, al
            jne L004515b7
            mov ecx, dword ptr [esi + 4]
            test byte ptr [ecx + 0x2c], 4
            jne L00451535
            cmp dword ptr [gCount_active_drones], 0xc
            jge L004515b7
    L00451535:
            mov ecx, esi
            call CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing
            test eax, eax
            je L004515b7
            mov ecx, esi
            call ReallyAddDroneToPHIL
            test eax, eax
            je L004515b7
            mov edx, dword ptr [esi + 0xec]
            lea eax, [esi + 0x184]
            add edx, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            mov ecx, dword ptr [esi + 4]
            mov byte ptr [esi + 0x44], 1
            add esp, 8
            test byte ptr [ecx + 0x2c], 4
            jne L00451577
            inc dword ptr [gCount_active_drones]
    L00451577:
            mov ecx, esi
            call DoDefaultDroneStateAction
            mov edx, dword ptr [esi + 0x38]
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [gFrame]
            push edx
            push eax
            push ecx
            push offset gMatchFloat_00594dc8
            call DoNotDprintf
            mov edx, dword ptr [esi + 0xec]
            add esp, 0x10
            add edx, 0x50
            mov ecx, offset gMatchString_00594dc0
            call CrappyLittleVector3DPrintf
            jmp L004515b7
    L004515ae:
            xor edx, edx
            mov ecx, esi
            call StopProcessingThisDrone
    L004515b7:
            mov al, byte ptr [esi + 0x45]
            mov ecx, esi
            test al, al
            je L004515c7
            call StartRenderingThisDrone
            jmp L004515cc
    L004515c7:
            call StopRenderingThisDrone
    L004515cc:
            mov eax, dword ptr [gDrone_specs]
            cmp dword ptr [eax + edi + 0x38], 5
            je L004515e4
            mov ecx, ebp
            call ProcessThisDrone
            mov eax, dword ptr [gDrone_specs]
    L004515e4:
            mov edx, dword ptr [eax + edi + 0x38]
            mov eax, dword ptr [eax + edi]
            push edx
            push eax
            push offset gMatchFloat_00595140
            call DoNotDprintf
            mov eax, dword ptr [gCount_drones]
            add esp, 0xc
            inc ebp
            add edi, 0x5d8
            cmp ebp, eax
            jl L00451415
    L0045160e:
            pop edi
            pop esi
            pop ebp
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
            nop
            nop
    }
}
