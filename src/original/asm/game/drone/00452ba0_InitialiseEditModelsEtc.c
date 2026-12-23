/* Original assembly of InitialiseEditModelsEtc. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00452ba0
int C2_NAKED C2_HOOK_FASTCALL InitialiseEditModelsEtc(void) {
    __asm {
            mov eax, dword ptr [gStatic_drone_path_model_actor]
            sub esp, 0xc
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L00452bd0
            push 0
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gStatic_drone_path_model_actor], eax
            push eax
            mov eax, dword ptr [gNon_track_actor]
            push eax
            call BrActorAdd
            add esp, 8
    L00452bd0:
            mov eax, dword ptr [gDrone_path_model_actor]
            test eax, eax
            jne L00452bfa
            push 0
            push 1
            call BrActorAllocate
            mov ecx, dword ptr [gNon_track_actor]
            add esp, 8
            mov dword ptr [gDrone_path_model_actor], eax
            push eax
            push ecx
            call BrActorAdd
            add esp, 8
    L00452bfa:
            mov eax, dword ptr [gStatic_drone_path_model]
            mov esi, 7
            test eax, eax
            jne L00452c31
            push 1
            push 3
            push offset gMatchData_00595418
            call BrModelAllocate
            mov dword ptr [gStatic_drone_path_model], eax
            or word ptr [eax + 0x20], si
            mov edx, dword ptr [gStatic_drone_path_model]
            add esp, 0xc
            push edx
            call BrModelAdd
            add esp, 4
    L00452c31:
            mov eax, dword ptr [gElasticatey_drone_path_model]
            test eax, eax
            jne L00452c62
            push 1
            push 3
            push offset gMatchData_005953fc
            call BrModelAllocate
            mov dword ptr [gElasticatey_drone_path_model], eax
            or word ptr [eax + 0x20], si
            mov eax, dword ptr [gElasticatey_drone_path_model]
            add esp, 0xc
            push eax
            call BrModelAdd
            add esp, 4
    L00452c62:
            mov ecx, dword ptr [gStatic_drone_path_model_actor]
            test ecx, ecx
            je L00452f2f
            mov eax, dword ptr [gDrone_path_model_actor]
            test eax, eax
            je L00452f2f
            mov eax, dword ptr [gStatic_drone_path_model]
            test eax, eax
            je L00452f2f
            mov edx, dword ptr [gElasticatey_drone_path_model]
            test edx, edx
            je L00452f2f
            mov dword ptr [ecx + 0x18], eax
            mov ecx, dword ptr [gStatic_drone_path_model_actor]
            push 4
            mov byte ptr [ecx + 0x12], 1
            mov edx, dword ptr [gCount_drone_path_nodes]
            mov eax, dword ptr [gStatic_drone_path_model_actor]
            neg edx
            sbb edx, edx
            and edx, 3
            inc edx
            mov byte ptr [eax + 0x20], dl
            mov ecx, dword ptr [gDrone_path_model_actor]
            mov edx, dword ptr [gElasticatey_drone_path_model]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [gDrone_path_model_actor]
            mov byte ptr [eax + 0x12], 1
            mov ecx, dword ptr [gDrone_paths_elasticating]
            mov edx, dword ptr [gDrone_path_model_actor]
            neg ecx
            sbb ecx, ecx
            and ecx, 3
            inc ecx
            mov byte ptr [edx + 0x20], cl
            mov ecx, dword ptr [gElasticatey_drone_path_model]
            mov edx, 2
            call FUN_00452f40
            mov eax, dword ptr [gCount_drone_path_nodes]
            lea esi, [eax + eax*2]
            lea edi, [eax*8]
            shl esi, 2
            test eax, eax
            jle L00452d38
            mov ecx, dword ptr [gDrone_path_nodes]
            mov edx, eax
            add ecx, 0x12c
    L00452d20:
            xor eax, eax
            mov ax, word ptr [ecx]
            test eax, eax
            jle L00452d2f
            lea edi, [edi + eax*4]
            lea esi, [esi + eax*2]
    L00452d2f:
            add ecx, 0x134
            dec edx
            jne L00452d20
    L00452d38:
            cmp edi, dword ptr [gStatic_drone_path_model_vertex_capacity]
            jg L00452d5d
            cmp esi, dword ptr [gStatic_drone_path_model_face_capacity]
            jg L00452d5d
            mov edx, dword ptr [gStatic_drone_path_model]
            mov word ptr [edx + 0x10], di
            mov eax, dword ptr [gStatic_drone_path_model]
            mov word ptr [eax + 0x12], si
            jmp L00452d77
    L00452d5d:
            mov ecx, dword ptr [gStatic_drone_path_model]
            push edi
            mov edx, esi
            call FUN_00452f40
            mov dword ptr [gStatic_drone_path_model_vertex_capacity], edi
            mov dword ptr [gStatic_drone_path_model_face_capacity], esi
    L00452d77:
            mov eax, dword ptr [gCount_drone_path_nodes]
            xor edi, edi
            xor esi, esi
            xor ebp, ebp
            test eax, eax
            jle L00452e12
            xor ebx, ebx
    L00452d8c:
            cmp ebp, dword ptr [gSelected_edit_drone_path]
            jne L00452dad
            mov eax, dword ptr [gMat_lt_turq]
            mov edx, dword ptr [gDrone_path_nodes]
            mov ecx, dword ptr [gMat_dk_turq]
            push eax
            push eax
            add edx, ebx
            push ecx
            push edx
            jmp L00452dea
    L00452dad:
            mov eax, dword ptr [gDrone_path_nodes]
            add eax, ebx
            test byte ptr [eax + 0x12e], 1
            je L00452dd4
            mov ecx, dword ptr [gMat_lt_yel]
            mov edx, dword ptr [gMat_md_yel]
            push ecx
            mov ecx, dword ptr [gMat_dk_yel]
            push edx
            push ecx
            jmp L00452de9
    L00452dd4:
            mov edx, dword ptr [gMat_lt_grn]
            mov ecx, dword ptr [gMat_md_grn]
            push edx
            mov edx, dword ptr [gMat_dk_grn]
            push ecx
            push edx
    L00452de9:
            push eax
    L00452dea:
            mov ecx, dword ptr [gStatic_drone_path_model]
            push edi
            mov edx, esi
            call BuildDronePathNodeMesh
            mov eax, dword ptr [gCount_drone_path_nodes]
            add edi, 0xc
            add esi, 8
            inc ebp
            add ebx, 0x134
            cmp ebp, eax
            jl L00452d8c
    L00452e12:
            xor ecx, ecx
            cmp eax, ecx
            mov dword ptr [esp + 0x18], ecx
            jle L00452eea
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [gDrone_path_nodes]
    L00452e2a:
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x10], 0
            lea ebp, [ecx + eax]
            lea ebx, [ebp + 0xc]
    L00452e3c:
            mov dl, byte ptr [ebp + 0x12e]
            and dl, 1
            je L00452e4e
            mov eax, 1
            jmp L00452e57
    L00452e4e:
            xor eax, eax
            mov ax, word ptr [ebp + 0x12c]
    L00452e57:
            cmp dword ptr [esp + 0x10], eax
            jge L00452ec5
            test dl, dl
            je L00452e7c
            mov ax, word ptr [ebx]
            test ax, ax
            jl L00452eae
            mov edx, dword ptr [gMat_lt_yel]
            push edx
            mov edx, dword ptr [gMat_dk_yel]
            push edx
            movsx eax, ax
            jmp L00452e8c
    L00452e7c:
            mov edx, dword ptr [gMat_lt_grn]
            mov eax, dword ptr [gMat_dk_grn]
            push edx
            push eax
            movsx eax, word ptr [ebx]
    L00452e8c:
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, esi
            lea ecx, [ecx + eax*4]
            push ecx
            mov ecx, dword ptr [gStatic_drone_path_model]
            push ebp
            push edi
            call MakeAISimpleEditSectionHere
            mov ecx, dword ptr [gDrone_path_nodes]
    L00452eae:
            mov edx, dword ptr [esp + 0x10]
            add edi, 2
            add esi, 4
            inc edx
            mov dword ptr [esp + 0x10], edx
            add ebx, 0x24
            jmp L00452e3c
    L00452ec5:
            mov eax, dword ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0x14]
            mov edx, dword ptr [gCount_drone_path_nodes]
            inc eax
            add ebx, 0x134
            cmp eax, edx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], ebx
            jl L00452e2a
    L00452eea:
            test esi, esi
            je L00452f14
            mov edx, dword ptr [gStatic_drone_path_model]
            push 0x7fff
            push edx
            call BrModelUpdate
            add esp, 8
            call WriteOutDronePaths
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L00452f14:
            mov eax, dword ptr [gStatic_drone_path_model_actor]
            mov byte ptr [eax + 0x20], 1
            call WriteOutDronePaths
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L00452f2f:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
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
    }
}
