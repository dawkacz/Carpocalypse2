/* Original assembly of ShowDronePaths. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00453460
void C2_NAKED C2_HOOK_FASTCALL ShowDronePaths(void) {
    __asm {
            mov ecx, dword ptr [gSelected_drone_path_index]
            push ebx
            push ebp
            push esi
            test ecx, ecx
            push edi
            jl L00453496
            mov eax, ecx
            mov edx, dword ptr [gDrone_specs]
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [edx + ecx*8 + 0xec]
            mov byte ptr [eax + 0x20], 4
            mov dword ptr [gSelected_drone_path_index], 0xffffffff
    L00453496:
            mov eax, dword ptr [gShow_drone_paths]
            test eax, eax
            jne L0045365a
            call InitialiseEditModelsEtc
            test eax, eax
            jne L004534c9
            push offset gMatchFloat_00595544
            push -1
            push 0x1388
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004534c9:
            mov ebx, 1
            mov dword ptr [gShow_drone_paths], ebx
            call PutOpponentsInNeutral
            mov eax, dword ptr [gCount_drones]
            xor ebp, ebp
            test eax, eax
            jle L00453638
            xor edi, edi
    L004534ea:
            mov ecx, dword ptr [gDrone_specs]
            mov al, byte ptr [ecx + edi + 0x44]
            lea esi, [ecx + edi]
            test al, al
            je L004535c2
            mov byte ptr [esi + 0x44], 0
            mov ecx, dword ptr [gCount_active_drones]
            dec ecx
            mov dword ptr [gCount_active_drones], ecx
            mov edx, dword ptr [esi + 0xec]
            cmp byte ptr [edx + 0x20], 4
            jne L00453549
            mov eax, dword ptr [esi]
            push eax
            push 0x5948c8
            call DoNotDprintf
            mov eax, dword ptr [gCount_rendered_drones]
            add esp, 8
            dec eax
            xor edx, edx
            mov dword ptr [gCount_rendered_drones], eax
            mov ecx, dword ptr [esi + 0xec]
            mov byte ptr [ecx + 0x20], bl
            mov ecx, esi
            call PipeSingleDroneRender
    L00453549:
            lea ecx, [esi + 0xf8]
            call PHILRemoveObject
            mov edx, dword ptr [esi + 0x38]
            mov eax, dword ptr [edx*4 + gDrone_state_functions]
            test eax, eax
            je L0045356b
            mov edx, 2
            mov ecx, esi
            call eax
    L0045356b:
            mov eax, dword ptr [esi + 0x38]
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [gFrame]
            push eax
            push ecx
            push edx
            push 0x594898
            call DoNotDprintf
            mov esi, dword ptr [esi + 0xec]
            add esp, 0x10
            add esi, 0x50
            sub esp, 8
            sub esp, 8
            mov eax, dword ptr [gFrame]
            fld dword ptr [esi + 8]
            fstp qword ptr [esp + 8]
            fld dword ptr [esi + 4]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x06
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push 0x59488c
            push eax
            push 0x594870
            call DoNotDprintf
            add esp, 0x24
    L004535c2:
            mov ecx, dword ptr [gDrone_specs]
            push ebx
            mov edx, dword ptr [ecx + edi + 0x38]
            mov eax, dword ptr [ecx + edi]
            lea esi, [ecx + edi]
            push edx
            push eax
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x38]
            add esp, 0x10
            cmp eax, ebx
            je L00453624
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            test eax, eax
            je L004535fd
            mov edx, 4
            mov ecx, esi
            call eax
    L004535fd:
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov edx, dword ptr [esi + 0x3c]
            mov eax, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x30], ecx
            mov dword ptr [esi + 0x40], edx
            mov dword ptr [esi + 0x3c], eax
            mov dword ptr [esi + 0x38], ebx
            mov eax, dword ptr [gDrone_state_functions+0x4]
            test eax, eax
            je L00453624
            xor edx, edx
            mov ecx, esi
            call eax
    L00453624:
            mov eax, dword ptr [gCount_drones]
            inc ebp
            add edi, 0x5d8
            cmp ebp, eax
            jl L004534ea
    L00453638:
            push offset gMatchData_00595530
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            call SelectNearestDrone
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0045365a:
            push offset gMatchFloat_00595514
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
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
            mov ecx, dword ptr [gSelected_drone_path_index]
            test ecx, ecx
            jl L004536b2
            mov eax, ecx
            mov edx, dword ptr [gDrone_specs]
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [edx + ecx*8 + 0xec]
            mov byte ptr [eax + 0x20], 4
            mov dword ptr [gSelected_drone_path_index], 0xffffffff
    L004536b2:
            mov eax, dword ptr [gShow_drone_paths]
            test eax, eax
            je L004536fd
            mov eax, dword ptr [gStatic_drone_path_model_actor]
            mov cl, 1
            test eax, eax
            je L004536c9
            mov byte ptr [eax + 0x20], cl
    L004536c9:
            mov eax, dword ptr [gDrone_path_model_actor]
            test eax, eax
            je L004536d5
            mov byte ptr [eax + 0x20], cl
    L004536d5:
            call WriteOutDronePaths
            xor edx, edx
            mov ecx, 4
            push offset gMatchFloat_00595590
            push -1
            push 0xbb8
            mov dword ptr [gShow_drone_paths], 0
            call NewTextHeadupSlot
            ret
    L004536fd:
            push offset gMatchFloat_00595574
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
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
            mov eax, dword ptr [gShow_drone_paths]
            push esi
            test eax, eax
            jne L00453744
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00453744:
            mov ecx, 1
            call L004538a0
            test eax, eax
            je L004537cc
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            test eax, eax
            jl L004537cc
            mov ecx, dword ptr [gSelected_drone_path_node_index]
            cmp eax, ecx
            je L004537cc
            lea edx, [ecx + ecx*8]
            mov esi, dword ptr [gDrone_path_nodes]
            lea edx, [ecx + edx*2]
            lea ecx, [ecx + edx*4]
            shl ecx, 2
            mov dx, word ptr [esi + ecx + 0x12c]
            cmp dx, 8
            jae L004537b0
            and edx, 0xffff
            lea edx, [edx + edx*8]
            lea edx, [esi + edx*4]
            mov word ptr [edx + ecx + 0xc], ax
            mov eax, dword ptr [gDrone_path_nodes]
            inc word ptr [eax + ecx + 0x12c]
    L004537b0:
            call InitialiseEditModelsEtc
            mov eax, dword ptr [gDrone_path_model_actor]
            mov dword ptr [gDrone_paths_elasticating], 0
            test eax, eax
            je L004537cc
            mov byte ptr [eax + 0x20], 1
    L004537cc:
            pop esi
            ret
            nop
            nop
    L004537d0:
            sub esp, 0x10
            fld dword ptr [gMatchData_00589e84]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            push ebx
            push esi
            push edi
            mov edi, dword ptr [gCount_drone_path_nodes]
            or ebx, 0xffffffff
            xor edx, edx
            fstp dword ptr [esp + 0xc]
            test edi, edi
            jle L00453868
            mov eax, dword ptr [gDrone_path_nodes]
            lea esi, [eax + 8]
    L004537ff:
            fld dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [esi - 8]
            fxch st(1)
            fsub dword ptr [esi - 4]
            fld dword ptr [ecx + 8]
            _emit 0xd8
        _emit 0x26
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
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0045385d
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L0045385d
            fstp st(0)
            fld dword ptr [esp + 0x20]
            mov ebx, edx
    L0045385d:
            inc edx
            add esi, 0x134
            cmp edx, edi
            jl L004537ff
    L00453868:
            test ebx, ebx
            fstp st(0)
            jge L00453886
            push offset gMatchFloat_005955c4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
    L00453886:
            pop edi
            mov eax, ebx
            pop esi
            pop ebx
            add esp, 0x10
            ret 4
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
            nop
    L004538a0:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L0045391d
            mov eax, dword ptr [gSelected_drone_path_node_index]
            test ecx, ecx
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            lea eax, [edx + eax*4]
            mov edx, dword ptr [gProgram_state+0xbc]
            fld dword ptr [edx + 0x50]
            _emit 0xd8
        _emit 0x20
            fld dword ptr [edx + 0x54]
            fsub dword ptr [eax + 4]
            fld dword ptr [edx + 0x58]
            fsub dword ptr [eax + 8]
            je L00453911
            fld st(2)
            fld st(2)
            fxch st(1)
            fmulp st(4), st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(4), st(0)
            faddp st(3), st(0)
            fxch st(2)
            fsqrt
            fxch st(2)
            fstp st(0)
            fstp st(0)
            fcomp dword ptr [gMatchFloat_00589e88]
            fnstsw ax
            test ah, 0x41
            jne L00453917
            push offset gMatchFloat_00595604
            jmp L00453926
    L00453911:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00453917:
            mov eax, 1
            ret
    L0045391d:
            test ecx, ecx
            je L00453939
            push offset gMatchFloat_005955e0
    L00453926:
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
    L00453939:
            xor eax, eax
            ret
            nop
            nop
            nop
            nop
            mov eax, dword ptr [gShow_drone_paths]
            push esi
            test eax, eax
            jne L00453964
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00453964:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L00453987
            push offset gMatchFloat_0059563c
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00453987:
            call L00453ab0
            test eax, eax
            je L00453aa2
            mov eax, dword ptr [gCount_drone_path_nodes]
            mov esi, eax
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            lea ecx, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            inc eax
            mov dword ptr [gCount_drone_path_nodes], eax
            mov eax, dword ptr [gProgram_state+0xbc]
            lea ecx, [edx + ecx*4]
            mov edx, dword ptr [eax + 0x50]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [eax + 0x58]
            lea eax, [ecx + 0xc]
            mov dword ptr [ecx + 8], edx
            mov edx, 8
    L004539db:
            mov word ptr [eax], 0xffff
            add eax, 0x24
            dec edx
            jne L004539db
            mov byte ptr [ecx + 0x12e], 0
            mov word ptr [ecx + 0x12c], 0
            mov word ptr [ecx + 0x130], 0xffff
            call InitialiseEditModelsEtc
            mov eax, dword ptr [gDrone_path_model_actor]
            test eax, eax
            je L00453a77
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            test ecx, ecx
            je L00453a77
            mov dword ptr [gDrone_paths_elasticating], 1
            mov byte ptr [eax + 0x20], 4
            mov eax, dword ptr [gMat_lt_grn]
            mov ecx, dword ptr [gMat_dk_grn]
            mov edx, dword ptr [gProgram_state+0xbc]
            push eax
            lea eax, [esi + esi*8]
            push ecx
            add edx, 0x50
            mov dword ptr [gSelected_drone_path_node_index], esi
            lea ecx, [esi + eax*2]
            mov eax, dword ptr [gDrone_path_nodes]
            push edx
            lea edx, [esi + ecx*4]
            lea ecx, [eax + edx*4]
            xor edx, edx
            push ecx
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            push 0
            call MakeAISimpleEditSectionHere
            mov edx, dword ptr [gElasticatey_drone_path_model]
            push 0x7fff
            push edx
            call BrModelUpdate
            add esp, 8
    L00453a77:
            push esi
            push offset gMatchData_0059561c
            push offset gDrone_selection_buffer
            call sprintf
            add esp, 0xc
            xor edx, edx
            mov ecx, 4
            push offset gDrone_selection_buffer
            push -1
            push 0x7d0
            call NewTextHeadupSlot
    L00453aa2:
            pop esi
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
    L00453ab0:
            sub esp, 0x18
            push esi
            mov esi, dword ptr [gCount_drone_path_nodes]
            cmp esi, 0xc8
            jl L00453acc
            push offset gMatchFloat_0059566c
            jmp L00453b5a
    L00453acc:
            mov eax, dword ptr [gProgram_state+0xbc]
            mov ecx, dword ptr [eax + 0x50]
            mov edx, dword ptr [eax + 0x54]
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esp + 4], ecx
            xor ecx, ecx
            mov dword ptr [esp + 8], edx
            test esi, esi
            mov dword ptr [esp + 0xc], eax
            jle L00453b74
            mov edx, dword ptr [gDrone_path_nodes]
            add edx, 8
    L00453af9:
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 4]
            fsub dword ptr [edx - 8]
            fxch st(1)
            fsub dword ptr [edx - 4]
            fld dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x22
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
            fcomp dword ptr [gMatchFloat_00589dd0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L00453b55
            inc ecx
            add edx, 0x134
            cmp ecx, esi
            jl L00453af9
            mov eax, 1
            pop esi
            add esp, 0x18
            ret
    L00453b55:
            push offset gMatchFloat_00595654
    L00453b5a:
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            xor eax, eax
            pop esi
            add esp, 0x18
            ret
    L00453b74:
            mov eax, 1
            pop esi
            add esp, 0x18
            ret
            nop
            nop
            mov eax, dword ptr [gShow_drone_paths]
            push esi
            test eax, eax
            jne L00453ba4
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00453ba4:
            xor ecx, ecx
            call L004538a0
            test eax, eax
            je L00453c94
            mov ecx, dword ptr [gCount_drone_path_nodes]
            mov esi, ecx
            lea eax, [ecx + ecx*8]
            lea edx, [ecx + eax*2]
            lea eax, [ecx + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            inc ecx
            mov dword ptr [gCount_drone_path_nodes], ecx
            mov ecx, dword ptr [gProgram_state+0xbc]
            lea eax, [edx + eax*4]
            mov edx, dword ptr [ecx + 0x50]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [ecx + 0x54]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [ecx + 0x58]
            lea ecx, [eax + 0xc]
            mov dword ptr [eax + 8], edx
            mov edx, 8
    L00453bff:
            mov word ptr [ecx], 0xffff
            add ecx, 0x24
            dec edx
            jne L00453bff
            mov byte ptr [eax + 0x12e], 0
            mov word ptr [eax + 0x12c], 0
            mov word ptr [eax + 0x130], 0xffff
            mov eax, dword ptr [gSelected_drone_path_node_index]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            shl eax, 2
            mov cx, word ptr [edx + eax + 0x12c]
            cmp cx, 8
            jae L00453c67
            and ecx, 0xffff
            lea ecx, [ecx + ecx*8]
            lea edx, [edx + ecx*4]
            mov word ptr [edx + eax + 0xc], si
            mov ecx, dword ptr [gDrone_path_nodes]
            inc word ptr [ecx + eax + 0x12c]
    L00453c67:
            push esi
            push offset gMatchData_0059561c
            push offset gDrone_selection_buffer
            call sprintf
            add esp, 0xc
            xor edx, edx
            mov ecx, 4
            push offset gDrone_selection_buffer
            push -1
            push 0x7d0
            call NewTextHeadupSlot
            jmp L00453ce1
    L00453c94:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            mov esi, eax
            test esi, esi
            jl L00453ce1
            lea ecx, [esi + esi*8]
            lea edx, [esi + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [esi + edx*4]
            cmp word ptr [ecx + eax*4 + 0x12c], 8
            jb L00453ce1
            push offset gMatchFloat_00595688
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            or esi, 0xffffffff
    L00453ce1:
            call InitialiseEditModelsEtc
            test esi, esi
            jl L00453d5e
            mov eax, dword ptr [gDrone_path_model_actor]
            test eax, eax
            je L00453d5e
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            test ecx, ecx
            je L00453d5e
            mov dword ptr [gDrone_paths_elasticating], 1
            mov byte ptr [eax + 0x20], 4
            mov edx, dword ptr [gMat_lt_grn]
            mov eax, dword ptr [gMat_dk_grn]
            mov ecx, dword ptr [gProgram_state+0xbc]
            push edx
            lea edx, [esi + esi*8]
            push eax
            add ecx, 0x50
            mov dword ptr [gSelected_drone_path_node_index], esi
            lea eax, [esi + edx*2]
            mov edx, dword ptr [gDrone_path_nodes]
            push ecx
            lea ecx, [esi + eax*4]
            lea eax, [edx + ecx*4]
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            push eax
            push 0
            xor edx, edx
            call MakeAISimpleEditSectionHere
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            push 0x7fff
            push ecx
            call BrModelUpdate
            add esp, 8
    L00453d5e:
            pop esi
            ret
            mov eax, dword ptr [gDrone_path_model_actor]
            mov dword ptr [gDrone_paths_elasticating], 0
            test eax, eax
            je L00453d77
            mov byte ptr [eax + 0x20], 1
    L00453d77:
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            mov eax, dword ptr [gShow_drone_paths]
            push esi
            test eax, eax
            jne L00453da4
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00453da4:
            mov ecx, 1
            call L004538a0
            test eax, eax
            je L00453ec3
            call L00453ab0
            test eax, eax
            je L00453ec3
            mov ecx, dword ptr [gCount_drone_path_nodes]
            mov esi, ecx
            lea eax, [ecx + ecx*8]
            lea edx, [ecx + eax*2]
            lea eax, [ecx + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            inc ecx
            mov dword ptr [gCount_drone_path_nodes], ecx
            mov ecx, dword ptr [gProgram_state+0xbc]
            lea eax, [edx + eax*4]
            mov edx, dword ptr [ecx + 0x50]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [ecx + 0x54]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [ecx + 0x58]
            lea ecx, [eax + 0xc]
            mov dword ptr [eax + 8], edx
            mov edx, 8
    L00453e0f:
            mov word ptr [ecx], 0xffff
            add ecx, 0x24
            dec edx
            jne L00453e0f
            mov byte ptr [eax + 0x12e], 0
            mov word ptr [eax + 0x12c], 0
            mov word ptr [eax + 0x130], 0xffff
            mov eax, dword ptr [gSelected_drone_path_node_index]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            shl eax, 2
            mov cx, word ptr [edx + eax + 0x12c]
            cmp cx, 8
            jae L00453e77
            and ecx, 0xffff
            lea ecx, [ecx + ecx*8]
            lea edx, [edx + ecx*4]
            mov word ptr [edx + eax + 0xc], si
            mov ecx, dword ptr [gDrone_path_nodes]
            inc word ptr [ecx + eax + 0x12c]
    L00453e77:
            call InitialiseEditModelsEtc
            mov eax, dword ptr [gDrone_path_model_actor]
            mov dword ptr [gDrone_paths_elasticating], 0
            test eax, eax
            je L00453e93
            mov byte ptr [eax + 0x20], 1
    L00453e93:
            mov eax, dword ptr [gCount_drone_path_nodes]
            push eax
            push offset gMatchData_0059561c
            push offset gDrone_selection_buffer
            call sprintf
            add esp, 0xc
            xor edx, edx
            mov ecx, 4
            push offset gDrone_selection_buffer
            push -1
            push 0x7d0
            call NewTextHeadupSlot
    L00453ec3:
            pop esi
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
            nop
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
            nop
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
            nop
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
            nop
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
            nop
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
            nop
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
            nop
            mov eax, dword ptr [gShow_drone_paths]
            sub esp, 8
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L00453f70
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00453f70:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L00453f99
            push offset gMatchFloat_0059563c
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00453f99:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            mov ebp, eax
            test ebp, ebp
            jl L00454353
            lea ecx, [ebp + ebp*8]
            mov esi, dword ptr [gDrone_path_nodes]
            lea edx, [ebp + ecx*2]
            lea ebx, [ebp + edx*4]
            shl ebx, 2
            mov dword ptr [esp + 0x10], ebx
            mov al, byte ptr [esi + ebx + 0x12e]
            lea ecx, [esi + ebx]
            test al, 1
            je L004540fd
            mov edi, dword ptr [gCount_drone_path_nodes]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x10], 0
    L00453ff2:
            xor ebx, ebx
            xor ecx, ecx
            test edi, edi
            jle L00454028
            lea edx, [esi + 0xc]
    L00453ffd:
            movsx eax, word ptr [edx]
            cmp eax, dword ptr [esp + 0x14]
            je L00454013
            inc ecx
            add edx, 0x134
            cmp ecx, edi
            jl L00453ffd
            jmp L00454028
    L00454013:
            cmp ecx, ebp
            mov dword ptr [esp + 0x14], ecx
            jne L00454023
            mov dword ptr [esp + 0x10], 1
    L00454023:
            mov ebx, 1
    L00454028:
            test ebx, ebx
            je L00454034
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00453ff2
    L00454034:
            mov eax, dword ptr [esp + 0x10]
            or edi, 0xffffffff
            test eax, eax
            mov eax, edi
            jne L00454045
            mov eax, dword ptr [esp + 0x14]
    L00454045:
            test eax, eax
            jge L004540a0
            mov eax, ebp
            mov dl, 0xfe
    L0045404d:
            lea ecx, [eax + eax*8]
            lea ecx, [eax + ecx*2]
            lea eax, [eax + ecx*4]
            shl eax, 2
            mov word ptr [esi + eax + 0x30], di
            mov ecx, dword ptr [gDrone_path_nodes]
            mov word ptr [ecx + eax + 0x12c], 1
            mov ecx, dword ptr [gDrone_path_nodes]
            mov bl, byte ptr [ecx + eax + 0x12e]
            and bl, dl
            mov byte ptr [ecx + eax + 0x12e], bl
            mov esi, dword ptr [gDrone_path_nodes]
            movsx eax, word ptr [esi + eax + 0xc]
            cmp eax, ebp
            jne L0045404d
            call InitialiseEditModelsEtc
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004540a0:
            mov dl, 0xfe
    L004540a2:
            lea ecx, [eax + eax*8]
            xor ebx, ebx
            lea ecx, [eax + ecx*2]
            lea eax, [eax + ecx*4]
            shl eax, 2
            mov word ptr [esi + eax + 0x30], di
            mov ecx, dword ptr [gDrone_path_nodes]
            cmp word ptr [ecx + eax + 0xc], bx
            setge bl
            mov word ptr [ecx + eax + 0x12c], bx
            mov ecx, dword ptr [gDrone_path_nodes]
            mov bl, byte ptr [ecx + eax + 0x12e]
            and bl, dl
            mov byte ptr [ecx + eax + 0x12e], bl
            mov esi, dword ptr [gDrone_path_nodes]
            movsx eax, word ptr [esi + eax + 0xc]
            test eax, eax
            jge L004540a2
            call InitialiseEditModelsEtc
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004540fd:
            movsx eax, word ptr [ecx + 0xc]
            lea edx, [eax + eax*8]
            lea ecx, [eax + edx*2]
            lea edx, [eax + ecx*4]
            lea ecx, [esi + edx*4]
            mov edx, 1
            cmp word ptr [ecx + 0x12c], dx
            jne L0045411f
            cmp eax, ebp
            jne L004540fd
    L0045411f:
            lea ecx, [eax + eax*8]
            lea ecx, [eax + ecx*2]
            lea eax, [eax + ecx*4]
            cmp word ptr [esi + eax*4 + 0x12c], dx
            ja L0045433b
            mov edi, dword ptr [gCount_drone_path_nodes]
            mov dword ptr [esp + 0x14], ebp
    L00454140:
            or edx, 0xffffffff
            xor eax, eax
            test edi, edi
            jle L00454178
            lea ecx, [esi + 0xc]
    L0045414c:
            cmp word ptr [ecx + 0x120], 0
            je L00454169
            movsx ebx, word ptr [ecx]
            cmp ebx, dword ptr [esp + 0x14]
            jne L00454169
            test edx, edx
            jge L0045433b
            mov edx, eax
    L00454169:
            inc eax
            add ecx, 0x134
            cmp eax, edi
            jl L0045414c
            mov ebx, dword ptr [esp + 0x10]
    L00454178:
            test edx, edx
            mov dword ptr [esp + 0x14], edx
            jl L00454184
            cmp edx, ebp
            jne L00454140
    L00454184:
            mov ecx, ebp
            call L00454360
            test eax, eax
            jge L0045422b
            mov eax, dword ptr [gDrone_path_nodes]
            mov edi, 2
            mov edx, ebp
            mov cl, byte ptr [eax + ebx + 0x12e]
            or cl, 1
            mov byte ptr [eax + ebx + 0x12e], cl
            mov ecx, dword ptr [gDrone_path_nodes]
            mov word ptr [ecx + ebx + 0x12c], di
            mov eax, dword ptr [gDrone_path_nodes]
            mov word ptr [eax + ebx + 0x30], 0xffff
            mov esi, dword ptr [gDrone_path_nodes]
            movsx ecx, word ptr [esi + ebx + 0xc]
    L004541d5:
            lea eax, [ecx + ecx*8]
            lea eax, [ecx + eax*2]
            lea eax, [ecx + eax*4]
            shl eax, 2
            mov bl, byte ptr [esi + eax + 0x12e]
            or bl, 1
            mov byte ptr [esi + eax + 0x12e], bl
            mov esi, dword ptr [gDrone_path_nodes]
            mov word ptr [esi + eax + 0x12c], di
            mov esi, dword ptr [gDrone_path_nodes]
            mov word ptr [esi + eax + 0x30], dx
            mov esi, dword ptr [gDrone_path_nodes]
            mov edx, ecx
            movsx ecx, word ptr [esi + eax + 0xc]
            cmp edx, ebp
            jne L004541d5
            call InitialiseEditModelsEtc
            push offset gMatchString_005956bc
            jmp L00454340
    L0045422b:
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            lea ecx, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            shl ecx, 2
            cmp word ptr [edx + ecx + 0x12c], 0
            je L0045432f
            mov bl, byte ptr [edx + ecx + 0x12e]
            lea edx, [edx + ecx + 0x12e]
            or bl, 1
            mov edi, 2
            mov byte ptr [edx], bl
            mov edx, dword ptr [gDrone_path_nodes]
            or ebx, 0xffffffff
            mov word ptr [edx + ecx + 0x12c], di
            mov edx, dword ptr [gDrone_path_nodes]
            mov word ptr [edx + ecx + 0x30], bx
            mov esi, dword ptr [gDrone_path_nodes]
            movsx ecx, word ptr [esi + ecx + 0xc]
            lea edx, [ecx + ecx*8]
            lea edx, [ecx + edx*2]
            lea edx, [ecx + edx*4]
            shl edx, 2
            cmp word ptr [esi + edx + 0x12c], 0
            je L004542ee
    L004542a2:
            or byte ptr [esi + edx + 0x12e], 1
            lea esi, [esi + edx + 0x12e]
            mov esi, dword ptr [gDrone_path_nodes]
            mov word ptr [esi + edx + 0x12c], di
            mov esi, dword ptr [gDrone_path_nodes]
            mov word ptr [esi + edx + 0x30], ax
            mov esi, dword ptr [gDrone_path_nodes]
            mov eax, ecx
            movsx ecx, word ptr [esi + edx + 0xc]
            lea edx, [ecx + ecx*8]
            lea edx, [ecx + edx*2]
            lea edx, [ecx + edx*4]
            shl edx, 2
            cmp word ptr [esi + edx + 0x12c], 0
            jne L004542a2
    L004542ee:
            lea edx, [ecx + ecx*8]
            lea edx, [ecx + edx*2]
            lea ecx, [ecx + edx*4]
            shl ecx, 2
            mov dl, byte ptr [esi + ecx + 0x12e]
            or dl, 1
            mov byte ptr [esi + ecx + 0x12e], dl
            mov edx, dword ptr [gDrone_path_nodes]
            mov word ptr [edx + ecx + 0x12c], di
            mov edx, dword ptr [gDrone_path_nodes]
            mov word ptr [edx + ecx + 0xc], bx
            mov edx, dword ptr [gDrone_path_nodes]
            mov word ptr [edx + ecx + 0x30], ax
    L0045432f:
            call InitialiseEditModelsEtc
            push offset gMatchString_005956bc
            jmp L00454340
    L0045433b:
            push offset gMatchFloat_005956a8
    L00454340:
            push -1
            push 0x7d0
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
    L00454353:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
            nop
            nop
            nop
            nop
            nop
    L00454360:
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [gCount_drone_path_nodes]
            push edi
            mov dword ptr [esp + 0x10], ecx
            mov ebx, ecx
            xor ebp, ebp
    L00454373:
            xor edi, edi
            xor eax, eax
            test esi, esi
            jle L004543ac
            mov ecx, dword ptr [gDrone_path_nodes]
            lea edx, [ecx + 0xc]
    L00454384:
            movsx ecx, word ptr [edx]
            cmp ecx, ebx
            je L00454398
            inc eax
            add edx, 0x134
            cmp eax, esi
            jl L00454384
            jmp L004543ac
    L00454398:
            mov ecx, dword ptr [esp + 0x10]
            mov ebx, eax
            cmp eax, ecx
            jne L004543a7
            mov ebp, 1
    L004543a7:
            mov edi, 1
    L004543ac:
            test edi, edi
            je L004543b4
            test ebp, ebp
            je L00454373
    L004543b4:
            test ebp, ebp
            je L004543c1
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004543c1:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            mov eax, dword ptr [gShow_drone_paths]
            push esi
            test eax, eax
            jne L004543e1
            push offset gMatchFloat_005955a4
            jmp L004543ef
    L004543e1:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L00454404
            push offset gMatchFloat_0059563c
    L004543ef:
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00454404:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            mov esi, eax
            test esi, esi
            jl L00454464
            lea ecx, [esi + esi*8]
            lea edx, [esi + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [esi + edx*4]
            lea ecx, [ecx + eax*4 + 0x12e]
            mov al, byte ptr [ecx]
            test al, 0x10
            je L0045443c
            and al, 0xef
            jmp L0045443e
    L0045443c:
            or al, 0x10
    L0045443e:
            mov byte ptr [ecx], al
            mov ecx, esi
            call L00454470
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [gSelected_edit_drone_path], esi
            add edx, 0x3e8
            mov dword ptr [gNext_drone_edit_path_munge], edx
            call InitialiseEditModelsEtc
    L00454464:
            pop esi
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
    L00454470:
            sub esp, 0x100
            lea eax, [esp]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            push esi
            push offset gMatchFloat_0059571c
            push eax
            call sprintf
            lea ecx, [esi + esi*8]
            add esp, 0xc
            lea ebx, [esp + 0x10]
            mov edi, offset gMatchString_0059570c
            lea edx, [esi + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [esi + edx*4]
            lea edx, [ecx + eax*4 + 0x12e]
            mov al, byte ptr [ecx + eax*4 + 0x12e]
            test al, 0x10
            jne L004544be
            mov edi, offset gMatchString_00595700
    L004544be:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebx, [esp + 0x10]
            and ecx, 3
            rep movsb
            mov edi, offset gMatchData_005956fc
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebx, [esp + 0x10]
            and ecx, 3
            rep movsb
            mov al, byte ptr [edx]
            mov edi, offset gMatchString_005956f4
            test al, 2
            jne L00454523
            mov edi, offset gMatchString_005956e8
    L00454523:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebx, [esp + 0x10]
            and ecx, 3
            rep movsb
            mov edi, offset gMatchData_005956fc
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebx, [esp + 0x10]
            and ecx, 3
            rep movsb
            mov al, byte ptr [edx]
            mov edi, offset gMatchString_005956d8
            test al, 4
            jne L00454588
            mov edi, 0x5956d4
    L00454588:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebx, [esp + 0x10]
            and ecx, 3
            rep movsb
            mov edi, offset gMatchData_005956fc
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
            mov al, byte ptr [edx]
            lea edx, [esp + 0x10]
            test al, 8
            mov edi, offset gMatchString_005956cc
            jne L004545ed
            mov edi, 0x5956d4
    L004545ed:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea eax, [esp + 0x10]
            and ecx, 3
            push eax
            rep movsb
            push -1
            push 0x3e8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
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
            jmp WriteOutDronePaths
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
            jmp WriteOutDronePaths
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
            jmp WriteOutDronePaths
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
            jmp WriteOutDronePaths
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
            jmp WriteOutDronePaths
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
            mov eax, dword ptr [gShow_drone_paths]
            sub esp, 0x100
            test eax, eax
            jne L004546be
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            add esp, 0x100
            ret
    L004546be:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            test eax, eax
            jl L004546ff
            push eax
            lea ecx, [esp + 4]
            push offset gMatchString_00595730
            push ecx
            call sprintf
            add esp, 0xc
            lea edx, [esp]
            mov ecx, 4
            push edx
            push -1
            push 0x3e8
            xor edx, edx
            call NewTextHeadupSlot
    L004546ff:
            add esp, 0x100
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
            mov eax, dword ptr [gShow_drone_paths]
            test eax, eax
            jne L00454720
            push offset gMatchFloat_005955a4
            jmp L0045472e
    L00454720:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L00454742
            push offset gMatchFloat_0059563c
    L0045472e:
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
    L00454741:
            ret
    L00454742:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            test eax, eax
            jl L00454741
            mov ecx, eax
            jmp L00454470
            nop
            mov eax, dword ptr [gShow_drone_paths]
            sub esp, 0xc
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L00454790
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L00454790:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L004547b9
            push offset gMatchFloat_0059563c
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L004547b9:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            mov ebx, eax
            test ebx, ebx
            mov dword ptr [esp + 0x18], ebx
            jl L004549db
            mov ecx, dword ptr [gCount_drone_path_nodes]
            push ecx
            push ebx
            push offset gMatchFloat_0059599c
            call DoNotDprintf
            mov eax, dword ptr [gCount_drones]
            add esp, 0xc
            xor edi, edi
            test eax, eax
            jle L0045488a
            xor esi, esi
    L004547ff:
            mov edx, dword ptr [gDrone_specs]
            movsx eax, word ptr [edx + esi + 8]
            cmp eax, ebx
            jne L00454876
            push ebx
            push edi
            push offset gMatchFloat_00595950
            call DoNotDprintf
            add esp, 0xc
            push edi
            push offset gMatchFloat_0059592c
            call dr_dprintf
            mov ecx, dword ptr [gCount_drones]
            lea edx, [esi + 0x5d8]
            mov eax, ecx
            add esp, 8
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gDrone_specs]
            shl ecx, 3
            sub ecx, edx
            add edx, eax
            push ecx
            add eax, esi
            push edx
            push eax
            call memmove
            mov eax, dword ptr [gCount_drones]
            add esp, 0xc
            dec eax
            push eax
            push offset gMatchFloat_00595904
            mov dword ptr [gCount_drones], eax
            call dr_dprintf
            add esp, 8
    L00454876:
            mov eax, dword ptr [gCount_drones]
            inc edi
            add esi, 0x5d8
            cmp edi, eax
            jl L004547ff
    L0045488a:
            mov ecx, ebx
            call L004549f0
            mov edx, dword ptr [gCount_drone_path_nodes]
            or edi, 0xffffffff
            test edi, edi
            jl L004548cc
    L0045489e:
            push edi
            push offset gMatchFloat_005958bc
            call DoNotDprintf
            add esp, 8
            mov ecx, edi
            call L004549f0
            mov eax, dword ptr [gCount_drone_path_nodes]
            push eax
            push offset gMatchFloat_00595874
            call DoNotDprintf
            mov edx, dword ptr [gCount_drone_path_nodes]
            add esp, 8
    L004548cc:
            or edi, 0xffffffff
            xor esi, esi
            test edx, edx
            mov dword ptr [esp + 0x14], edi
            jle L00454981
            mov dword ptr [esp + 0x10], esi
    L004548e1:
            mov ebx, dword ptr [gDrone_path_nodes]
            mov ecx, dword ptr [esp + 0x10]
            cmp word ptr [ebx + ecx + 0x12c], 0
            jne L00454953
            xor edi, edi
            test edx, edx
            jle L0045496b
            add ebx, 0x12c
    L00454902:
            cmp edi, esi
            je L0045492c
            xor eax, eax
            xor ecx, ecx
            mov ax, word ptr [ebx]
            test eax, eax
            jle L0045492c
            lea edx, [ebx - 0x120]
    L00454917:
            movsx ebp, word ptr [edx]
            cmp ebp, esi
            je L00454939
            inc ecx
            add edx, 0x24
            cmp ecx, eax
            jl L00454917
            mov edx, dword ptr [gCount_drone_path_nodes]
    L0045492c:
            inc edi
            add ebx, 0x134
            cmp edi, edx
            jge L0045496b
            jmp L00454902
    L00454939:
            push ecx
            push edi
            push esi
            push offset gMatchFloat_00595834
            call DoNotDprintf
            mov edx, dword ptr [gCount_drone_path_nodes]
            mov edi, dword ptr [esp + 0x24]
            add esp, 0x10
    L00454953:
            mov ecx, dword ptr [esp + 0x10]
            inc esi
            add ecx, 0x134
            cmp esi, edx
            mov dword ptr [esp + 0x10], ecx
            jge L00454981
            jmp L004548e1
    L0045496b:
            push esi
            push offset gMatchFloat_005957c8
            call DoNotDprintf
            mov edx, dword ptr [gCount_drone_path_nodes]
            add esp, 8
            mov edi, esi
    L00454981:
            test edi, edi
            jge L0045489e
            mov eax, dword ptr [gCount_drones]
            push eax
            push edx
            push offset gMatchFloat_00595774
            call DoNotDprintf
            add esp, 0xc
            mov dword ptr [gDrones_unmodified], 0
            call InitialiseEditModelsEtc
            mov ecx, dword ptr [esp + 0x18]
            push ecx
            push offset gMatchFloat_00595740
            push offset gDrone_selection_buffer
            call sprintf
            add esp, 0xc
            xor edx, edx
            mov ecx, 4
            push offset gDrone_selection_buffer
            push -1
            push 0xdac
            call NewTextHeadupSlot
    L004549db:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
    L004549f0:
            sub esp, 8
            push ebp
            mov ebp, ecx
            push esi
            push ebp
            push offset gMatchFloat_00595b90
            mov dword ptr [esp + 0x14], ebp
            call DoNotDprintf
            mov eax, dword ptr [gCount_drone_path_nodes]
            add esp, 8
            xor ecx, ecx
            test eax, eax
            mov dword ptr [esp + 8], ecx
            jle L00454afb
            push edi
            push ebx
            mov ebx, 0x12c
    L00454a23:
            cmp ecx, ebp
            je L00454ae6
            mov edx, dword ptr [gDrone_path_nodes]
            lea esi, [ebx - 0x12c]
            xor edi, edi
            cmp word ptr [edx + esi + 0x12c], di
            jbe L00454ae6
            mov ebp, 0x24
    L00454a4c:
            movsx eax, word ptr [edx + esi + 0xc]
            mov edx, dword ptr [esp + 0x14]
            cmp eax, edx
            jle L00454a75
            push eax
            push edi
            push ecx
            push offset gMatchFloat_00595b40
            call DoNotDprintf
            mov eax, dword ptr [gDrone_path_nodes]
            add esp, 0x10
            dec word ptr [eax + esi + 0xc]
            jmp L00454abe
    L00454a75:
            jne L00454ac2
            push eax
            push edi
            push ecx
            push offset gMatchFloat_00595af4
            call DoNotDprintf
            mov ecx, dword ptr [gDrone_path_nodes]
            xor eax, eax
            add esp, 0x10
            mov ax, word ptr [ecx + ebx]
            lea edx, [ecx + esi + 0x30]
            lea eax, [eax + eax*8]
            shl eax, 2
            sub eax, ebp
            push eax
            lea eax, [ecx + esi + 0xc]
            push edx
            push eax
            call memmove
            mov eax, dword ptr [gDrone_path_nodes]
            add esp, 0xc
            sub ebp, 0x24
            dec word ptr [eax + ebx]
            dec edi
            sub esi, 0x24
    L00454abe:
            mov ecx, dword ptr [esp + 0x10]
    L00454ac2:
            mov edx, dword ptr [gDrone_path_nodes]
            xor eax, eax
            inc edi
            add ebp, 0x24
            mov ax, word ptr [edx + ebx]
            add esi, 0x24
            cmp edi, eax
            jl L00454a4c
            mov ebp, dword ptr [esp + 0x14]
            mov eax, dword ptr [gCount_drone_path_nodes]
    L00454ae6:
            inc ecx
            add ebx, 0x134
            cmp ecx, eax
            mov dword ptr [esp + 0x10], ecx
            jl L00454a23
            pop ebx
            pop edi
    L00454afb:
            lea ecx, [ebp + 1]
            lea edx, [ecx + ecx*8]
            lea edx, [ecx + edx*2]
            lea esi, [ecx + edx*4]
            lea ecx, [eax + eax*8]
            shl esi, 2
            lea edx, [eax + ecx*2]
            lea ecx, [eax + edx*4]
            sub eax, ebp
            shl ecx, 2
            sub ecx, esi
            dec eax
            push ecx
            push eax
            push 0x134
            push ebp
            push offset gMatchFloat_00595a60
            call DoNotDprintf
            add esp, 0x14
            push 0x134
            push 0x5d8
            push 0x134
            push 0x24
            push offset gMatchFloat_00595a04
            call DoNotDprintf
            mov eax, dword ptr [gCount_drone_path_nodes]
            add esp, 0x14
            lea edx, [eax + eax*8]
            lea ecx, [eax + edx*2]
            lea edx, [eax + ecx*4]
            mov eax, dword ptr [gDrone_path_nodes]
            shl edx, 2
            sub edx, esi
            lea ecx, [eax + esi]
            push edx
            lea edx, [ebp + ebp*8]
            push ecx
            lea ecx, [ebp + edx*2]
            lea edx, [ebp + ecx*4]
            lea eax, [eax + edx*4]
            push eax
            call memmove
            mov edx, dword ptr [gCount_drone_path_nodes]
            add esp, 0xc
            dec edx
            push offset gMatchFloat_005959e4
            mov dword ptr [gCount_drone_path_nodes], edx
            call DoNotDprintf
            add esp, 4
            pop esi
            pop ebp
            add esp, 8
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
            mov eax, dword ptr [gShow_drone_paths]
            test eax, eax
            jne L00454bd2
            push offset gMatchFloat_005955a4
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            ret
    L00454bd2:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L00454bf4
            push offset gMatchFloat_0059563c
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            ret
    L00454bf4:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            test eax, eax
            jl L00454c7a
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [gProgram_state+0xbc]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [ecx + 0x50]
            mov ecx, dword ptr [gDrone_path_nodes]
            shl eax, 2
            mov dword ptr [ecx + eax], edx
            mov edx, dword ptr [gProgram_state+0xbc]
            mov ecx, dword ptr [edx + 0x54]
            mov edx, dword ptr [gDrone_path_nodes]
            mov dword ptr [edx + eax + 4], ecx
            mov ecx, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [ecx + 0x58]
            mov ecx, dword ptr [gDrone_path_nodes]
            mov dword ptr [ecx + eax + 8], edx
            call PreprocessDronePaths
            mov dword ptr [gDrones_unmodified], 0
            call InitialiseEditModelsEtc
            xor edx, edx
            mov ecx, 4
            push offset gMatchString_00595bb4
            push -1
            push 0x7d0
            call NewTextHeadupSlot
    L00454c7a:
            ret
            nop
            nop
            nop
            nop
            nop
            mov ecx, dword ptr [gSelected_drone_path_index]
            test ecx, ecx
            jge L00454ca3
            push offset gMatchFloat_00595bbc
            push -4
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            ret
    L00454ca3:
            mov edx, dword ptr [gSelected_drone_form_index]
            mov eax, dword ptr [gCount_drone_forms]
            inc edx
            cmp edx, eax
            mov dword ptr [gSelected_drone_form_index], edx
            jl L00454cc1
            xor edx, edx
            mov dword ptr [gSelected_drone_form_index], edx
    L00454cc1:
            mov eax, ecx
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gDrone_specs]
            lea ecx, [eax + ecx*8]
            mov eax, edx
            shl eax, 4
            add eax, edx
            lea edx, [eax*8 + gDrone_forms]
            mov dword ptr [ecx + 4], edx
            call LoadDroneActorsModels
            jmp WriteOutDronePaths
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
            nop
            mov ecx, dword ptr [gSelected_drone_path_index]
            test ecx, ecx
            jge L00454d23
            push offset gMatchFloat_00595bbc
            push -4
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            ret
    L00454d23:
            mov edx, dword ptr [gSelected_drone_form_index]
            dec edx
            mov dword ptr [gSelected_drone_form_index], edx
            jns L00454d40
            mov eax, dword ptr [gCount_drone_forms]
            lea edx, [eax - 1]
            mov dword ptr [gSelected_drone_form_index], edx
    L00454d40:
            mov eax, ecx
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gDrone_specs]
            lea ecx, [eax + ecx*8]
            mov eax, edx
            shl eax, 4
            add eax, edx
            lea edx, [eax*8 + gDrone_forms]
            mov dword ptr [ecx + 4], edx
            call LoadDroneActorsModels
            jmp WriteOutDronePaths
            mov eax, dword ptr [gShow_drone_paths]
            push esi
            test eax, eax
            jne L00454d81
            push offset gMatchFloat_005955a4
            jmp L00454d8f
    L00454d81:
            mov eax, dword ptr [gDrone_paths_elasticating]
            test eax, eax
            je L00454da4
            push offset gMatchFloat_0059563c
    L00454d8f:
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00454da4:
            mov eax, dword ptr [gProgram_state+0xbc]
            push 0x40000000
            lea ecx, [eax + 0x50]
            call L004537d0
            test eax, eax
            jl L00454f39
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            lea ecx, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            cmp word ptr [edx + ecx*4 + 0x130], 0
            lea ecx, [edx + ecx*4 + 0x130]
            jl L00454df9
            push eax
            push offset gMatchFloat_00595bec
            push offset gDrone_selection_buffer
            call sprintf
            add esp, 0xc
            push offset gDrone_selection_buffer
            jmp L00454e0a
    L00454df9:
            cmp dword ptr [gCount_drones], 0xc8
            jl L00454e1f
            push offset gMatchFloat_00595bd4
    L00454e0a:
            push -1
            push 0xdac
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            pop esi
            ret
    L00454e1f:
            mov edx, dword ptr [gSelected_drone_form_index]
            test edx, edx
            jge L00454e31
            xor edx, edx
            mov dword ptr [gSelected_drone_form_index], edx
    L00454e31:
            mov word ptr [ecx], dx
            mov ecx, dword ptr [gCount_drones]
            mov edx, eax
            mov eax, ecx
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gDrone_specs]
            lea ecx, [eax + ecx*8]
            call InitDroneSpec
            mov ecx, dword ptr [gCount_drones]
            mov eax, ecx
            shl eax, 5
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov edx, dword ptr [gDrone_specs]
            mov dword ptr [edx + eax*8], ecx
            mov ecx, dword ptr [gCount_drones]
            mov eax, ecx
            mov edx, dword ptr [gDrone_specs]
            shl eax, 5
            sub eax, ecx
            mov dword ptr [gSelected_drone_path_index], ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gSelected_drone_form_index]
            lea ecx, [edx + ecx*8]
            mov edx, eax
            shl edx, 4
            add edx, eax
            lea eax, [edx*8 + gDrone_forms]
            mov dword ptr [ecx + 4], eax
            call LoadDroneActorsModels
            mov ecx, dword ptr [gCount_drones]
            mov eax, ecx
            push 1
            shl eax, 5
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [gDrone_specs]
            mov edx, dword ptr [ecx + eax*8 + 0x38]
            lea esi, [ecx + eax*8]
            push edx
            mov eax, dword ptr [esi]
            push eax
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x38]
            add esp, 0x10
            cmp eax, 1
            je L00454f29
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            test eax, eax
            je L00454efe
            mov edx, 4
            mov ecx, esi
            call eax
    L00454efe:
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov edx, dword ptr [esi + 0x3c]
            mov eax, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x30], ecx
            mov dword ptr [esi + 0x40], edx
            mov dword ptr [esi + 0x3c], eax
            mov dword ptr [esi + 0x38], 1
            mov eax, dword ptr [gDrone_state_functions+0x4]
            test eax, eax
            je L00454f29
            xor edx, edx
            mov ecx, esi
            call eax
    L00454f29:
            inc dword ptr [gCount_drones]
            call SelectNearestDrone
            call WriteOutDronePaths
    L00454f39:
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
