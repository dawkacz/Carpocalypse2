/* Original assembly of DoNetScores2. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00499a00
void C2_NAKED C2_HOOK_FASTCALL DoNetScores2(int pOnly_sort_scores) {
    __asm {
            sub esp, 0x1d8
            mov eax, dword ptr [gCurrent_net_game]
            push ebx
            push ebp
            xor ebx, ebx
            mov eax, dword ptr [eax + 0x74]
            push esi
            cmp eax, 3
            push edi
            mov dword ptr [esp + 0x34], ecx
            je L00499a26
            cmp eax, 6
            mov dword ptr [esp + 0x14], ebx
            jne L00499a2e
    L00499a26:
            mov dword ptr [esp + 0x14], 1
    L00499a2e:
            push offset gNet_score_flash_state
            mov edx, offset gNet_score_last_flash
            mov ecx, 0xc8
            call Flash
            mov esi, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp esi, ebx
            jle L00499acc
            lea ecx, [esp + 0x15c]
            mov ebp, offset gNet_players+0x64
    L00499a5a:
            cmp dword ptr [ebp - 0x1c], 6
            jl L00499a94
            mov esi, dword ptr [ebp]
            mov dword ptr [ecx - 4], edi
            mov eax, esi
            mov dword ptr [ecx], esi
            cdq
            xor eax, edx
            sub eax, edx
            cmp eax, 0xf4240
            je L00499a8b
            cmp esi, ebx
            jge L00499a86
            mov edx, dword ptr [gCurrent_net_game]
            cmp dword ptr [edx + 0x74], 1
            jne L00499a8b
    L00499a86:
            mov dword ptr [ecx + 4], ebx
            jmp L00499ab8
    L00499a8b:
            mov eax, dword ptr [ebp + 0x30]
            inc eax
            mov dword ptr [ecx + 4], eax
            jmp L00499ab8
    L00499a94:
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [ecx - 4], 0xffffffff
            neg edx
            sbb edx, edx
            and edx, 0x1e8482
            add edx, 0xfff0bdbf
            mov dword ptr [ecx], edx
            mov dword ptr [ecx + 4], 0x3e8
    L00499ab8:
            mov esi, dword ptr [gNumber_of_net_players]
            inc edi
            add ebp, 0xd4
            add ecx, 0xc
            cmp edi, esi
            jl L00499a5a
    L00499acc:
            cmp esi, 0xc
            jge L00499b0c
            mov ecx, dword ptr [esp + 0x14]
            lea eax, [esi + esi*2]
            neg ecx
            sbb ecx, ecx
            mov edx, 0xc
            and ecx, 0x1e8482
            lea eax, [esp + eax*4 + 0x15c]
            add ecx, 0xfff0bdbf
            sub edx, esi
    L00499af6:
            mov dword ptr [eax - 4], 0xffffffff
            mov dword ptr [eax], ecx
            mov dword ptr [eax + 4], 0x3e8
            add eax, 0xc
            dec edx
            jne L00499af6
    L00499b0c:
            mov eax, dword ptr [esp + 0x14]
            cmp eax, ebx
            mov eax, offset SortNetScoresAscending
            jne L00499b1e
            mov eax, offset SortNetScoresDescending
    L00499b1e:
            push eax
            push 0xc
            lea ecx, [esp + 0x160]
            push 0xc
            push ecx
            call qsort
            mov edx, dword ptr [gNumber_of_net_players]
            add esp, 0x10
            xor eax, eax
            cmp edx, ebx
            jle L00499b5e
            mov esi, dword ptr [gThis_net_player_index]
            lea ecx, [esp + 0x158]
    L00499b4c:
            cmp dword ptr [ecx], esi
            je L00499b5a
            inc eax
            add ecx, 0xc
            cmp eax, edx
            jl L00499b4c
            jmp L00499b5e
    L00499b5a:
            mov dword ptr [esp + 0x30], eax
    L00499b5e:
            xor eax, eax
            lea edx, [esp + 0x158]
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x1c], 0x74a740
            mov dword ptr [esp + 0x28], 1
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x14], 0xffffffff
    L00499b87:
            mov ecx, dword ptr [esp + 0x24]
            mov edi, dword ptr [ecx]
            cmp edi, ebx
            mov dword ptr [esp + 0x20], edi
            jl L00499ba6
            lea ecx, [edi + edi*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, edi
            mov dword ptr [edx*4 + gNet_players+0x94], eax
    L00499ba6:
            cmp dword ptr [esp + 0x34], ebx
            jne L0049a2e7
            cmp edi, ebx
            jl L0049a2e7
            mov ecx, dword ptr [esp + 0x30]
            cmp ecx, eax
            mov eax, dword ptr [gNet_score_scene_initialised]
            jne L00499c61
            cmp eax, ebx
            jne L00499bd2
            call FUN_0049a410
    L00499bd2:
            cmp dword ptr [gNet_score_scene_initialised], ebx
            je L00499c54
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [gNet_score_materials+0x4]
            push ebx
            push ecx
            mov esi, dword ptr [eax]
            mov eax, dword ptr [esp + 0x1c]
            add eax, 0xf0
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esi + 0x1c], ecx
            fild dword ptr [esp + 0x18]
            mov edx, dword ptr [gNet_score_model]
            lea ecx, [esi + 0x2c]
            mov dword ptr [esi + 0x18], edx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0x435c0000
            push ecx
            call BrMatrix34Translate
            mov edx, dword ptr [gNet_score_root]
            add esp, 0x10
            push esi
            push edx
            call BrActorAdd
            mov eax, dword ptr [gDepth_buffer]
            mov ecx, dword ptr [gRender_screen]
            mov edx, dword ptr [gNet_score_camera]
            add esp, 8
            push eax
            mov eax, dword ptr [gNet_score_root]
            push ecx
            push edx
            push eax
            call BrZbSceneRender
            add esp, 0x10
            push esi
            call BrActorRemove
            add esp, 4
    L00499c54:
            mov dword ptr [esp + 0x10], 0x13
            jmp L00499fd4
    L00499c61:
            cmp eax, ebx
            jne L00499f51
            push ebx
            push ebx
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gNet_score_root], eax
            mov esi, offset gNet_score_actors
    L00499c7d:
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            cmp eax, ebx
            mov dword ptr [esi], eax
            jne L00499c9b
            push offset gMatchFloat_00659cd8
            call BrFailure
            add esp, 4
    L00499c9b:
            mov ecx, dword ptr [esi]
            add esi, 4
            cmp esi, offset gMatchData_0074a770
            mov byte ptr [ecx + 0x20], 4
            jl L00499c7d
            mov esi, 2
            push esi
            push 4
            push offset gMatchString_00659cc8
            call BrModelAllocate
            mov dword ptr [gNet_score_model], eax
            mov edx, dword ptr [eax + 0xc]
            add esp, 0xc
            mov word ptr [edx], bx
            mov eax, dword ptr [gNet_score_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 2], 1
            mov edx, dword ptr [gNet_score_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 4], si
            mov ecx, dword ptr [gNet_score_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x28], 1
            mov eax, dword ptr [gNet_score_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2a], 3
            mov edx, dword ptr [gNet_score_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2c], si
            mov ecx, dword ptr [gNet_score_model]
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [edx + 8], ebx
            mov eax, dword ptr [gNet_score_model]
            mov ecx, dword ptr [eax + 0xc]
            mov dword ptr [ecx + 0x30], ebx
            mov edx, dword ptr [gNet_score_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax], ebx
            mov ecx, dword ptr [gNet_score_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 4], ebx
            mov eax, dword ptr [gNet_score_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0xc0000000
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [gNet_score_model]
            mov ecx, 0x42c80000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x28], ecx
            mov edx, dword ptr [gNet_score_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ebx
            mov edx, dword ptr [gNet_score_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], eax
            mov edx, dword ptr [gNet_score_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], ebx
            mov edx, dword ptr [gNet_score_model]
            mov edi, dword ptr [edx + 8]
            mov edx, 0xc2180000
            mov dword ptr [edi + 0x54], edx
            mov edi, dword ptr [gNet_score_model]
            mov edi, dword ptr [edi + 8]
            mov dword ptr [edi + 0x58], eax
            mov edi, dword ptr [gNet_score_model]
            mov edi, dword ptr [edi + 8]
            mov dword ptr [edi + 0x78], ecx
            mov ecx, dword ptr [gNet_score_model]
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [ecx + 0x7c], edx
            mov edx, dword ptr [gNet_score_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x80], eax
            mov edx, dword ptr [gNet_score_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0xc], ebx
            mov ecx, dword ptr [gNet_score_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x10], ebx
            mov eax, dword ptr [gNet_score_model]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0x3f480000
            mov dword ptr [ecx + 0x34], eax
            mov edx, dword ptr [gNet_score_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x38], ebx
            mov edx, dword ptr [gNet_score_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x5c], ebx
            mov edx, dword ptr [gNet_score_model]
            mov ecx, 0x3e980000
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x60], ecx
            mov edx, dword ptr [gNet_score_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [gNet_score_model]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x88], ecx
            mov eax, dword ptr [gNet_score_model]
            or word ptr [eax + 0x20], si
            mov eax, dword ptr [gNet_score_model]
            push eax
            call BrModelAdd
            add esp, 4
            xor eax, eax
            mov edi, offset gNet_score_materials
    L00499e54:
            inc eax
            lea ecx, [esp + 0x38]
            push eax
            push offset gMatchString_00659cb8
            push ecx
            mov dword ptr [esp + 0x1c], eax
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x38]
            call LoadPixelmap
            mov ebp, eax
            cmp ebp, ebx
            jne L00499e8d
            lea edx, [esp + 0x38]
            push edx
            push offset gMatchFloat_00659c98
            call BrFailure
            add esp, 8
    L00499e8d:
            push ebp
            call BrMapAdd
            add esp, 4
            push offset gMatchFloat_00659c84
            call BrMaterialAllocate
            add esp, 4
            mov esi, eax
            push esi
            mov dword ptr [esi + 8], ebx
            mov dword ptr [esi + 0x40], ebp
            mov dword ptr [esi + 0x20], 0x2800
            call BrMaterialAdd
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [edi], esi
            add edi, 4
            add esp, 4
            cmp edi, offset gNet_score_camera
            jl L00499e54
            push ebx
            push 3
            call BrActorAllocate
            mov dword ptr [gNet_score_camera], eax
            mov dword ptr [eax + 0x14], 0x659c74
            mov eax, dword ptr [gNet_score_camera]
            xor ecx, ecx
            add esp, 8
            mov eax, dword ptr [eax + 0x5c]
            mov byte ptr [eax + 4], bl
            mov dword ptr [eax + 8], 0x3f800000
            mov dword ptr [eax + 0xc], 0x40400000
            mov edx, dword ptr [gScreen]
            mov cx, word ptr [edx + 0x34]
            mov dword ptr [esp + 0x10], ecx
            xor ecx, ecx
            fild dword ptr [esp + 0x10]
            fstp dword ptr [eax + 0x14]
            mov edx, dword ptr [gScreen]
            mov cx, word ptr [edx + 0x36]
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            fstp dword ptr [eax + 0x18]
            mov eax, dword ptr [gNet_score_camera]
            mov ecx, dword ptr [gNet_score_root]
            push eax
            push ecx
            call BrActorAdd
            mov edi, dword ptr [esp + 0x28]
            mov eax, 1
            add esp, 8
            cmp eax, ebx
            mov dword ptr [gNet_score_scene_initialised], eax
            je L00499fcc
    L00499f51:
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [gNet_score_materials]
            push ebx
            mov esi, dword ptr [edx]
            mov edx, dword ptr [esp + 0x18]
            add edx, 0xf0
            mov dword ptr [esi + 0x1c], eax
            mov ecx, dword ptr [gNet_score_model]
            mov dword ptr [esp + 0x14], edx
            push ecx
            fild dword ptr [esp + 0x18]
            lea eax, [esi + 0x2c]
            mov dword ptr [esi + 0x18], ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0x435c0000
            push eax
            call BrMatrix34Translate
            mov ecx, dword ptr [gNet_score_root]
            add esp, 0x10
            push esi
            push ecx
            call BrActorAdd
            mov edx, dword ptr [gDepth_buffer]
            mov eax, dword ptr [gRender_screen]
            mov ecx, dword ptr [gNet_score_camera]
            add esp, 8
            push edx
            mov edx, dword ptr [gNet_score_root]
            push eax
            push ecx
            push edx
            call BrZbSceneRender
            add esp, 0x10
            push esi
            call BrActorRemove
            add esp, 4
    L00499fcc:
            mov dword ptr [esp + 0x10], 0x12
    L00499fd4:
            mov esi, dword ptr [gNet_score_flash_state]
            cmp esi, ebx
            jne L00499ff1
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], 7
            jne L00499ff1
            cmp edi, dword ptr [gIt_or_fox]
            je L0049a06d
    L00499ff1:
            lea esi, [edi + edi*2]
            lea esi, [esi + esi*8]
            shl esi, 1
            sub esi, edi
            shl esi, 2
            cmp dword ptr [esi + gNet_players+0x74], ebx
            je L0049a048
            lea ebp, [esi + gNet_players+0x28]
            mov ecx, offset gFonts+0x15c0
            mov edx, ebp
            call DRTextWidth
            cmp eax, 0x4d
            jle L0049a042
    L0049a01d:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, ebp
            repne scasb
            not ecx
            dec ecx
            mov byte ptr [ecx + ebp - 1], bl
            mov ecx, offset gFonts+0x15c0
            call DRTextWidth
            cmp eax, 0x4d
            jg L0049a01d
            mov edi, dword ptr [esp + 0x20]
    L0049a042:
            mov dword ptr [esi + gNet_players+0x74], ebx
    L0049a048:
            mov edx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x10]
            push ebx
            push ebx
            add edx, 4
            push ecx
            push edx
            mov edx, 0x223
            lea ecx, [esi + gNet_players+0x28]
            call PolyFontText
            mov esi, dword ptr [gNet_score_flash_state]
    L0049a06d:
            lea ebp, [edi + edi*2]
            lea ebp, [ebp + ebp*8]
            shl ebp, 1
            sub ebp, edi
            shl ebp, 2
            mov ecx, dword ptr [ebp + gNet_players+0x64]
            mov eax, ecx
            cdq
            xor eax, edx
            sub eax, edx
            cmp eax, 0xf4240
            jne L0049a0c9
            cmp esi, ebx
            je L0049a1cf
            mov ecx, 0xad
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x58]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            jmp L0049a1d3
    L0049a0c9:
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            cmp eax, 7
            ja L0049a1d3
            jmp dword ptr [eax*4 + 0x49a30c]
            cmp ecx, ebx
            jne L0049a0f8
            mov ecx, 0xc0
            call GetMiscString
            push eax
            push 0x59101c
            jmp L0049a128
    L0049a0f8:
            cmp esi, ebx
            je L0049a1cf
            mov ecx, 0xc1
            jmp L0049a1b5
            push ecx
            lea edx, [esp + 0x5c]
            push offset gMatchString_00655b3c
            push edx
            call sprintf
            add esp, 0xc
            jmp L0049a1d3
            push ecx
            push 0x58f418
    L0049a128:
            lea eax, [esp + 0x60]
            push eax
            call sprintf
            add esp, 0xc
            jmp L0049a1d3
            sar ecx, 0x10
            push ecx
            push offset gMatchString_00659d04
            jmp L0049a1c0
            cmp edi, dword ptr [gIt_or_fox]
            jne L0049a151
            cmp esi, ebx
            je L0049a1cf
    L0049a151:
            push ebx
            push 1
            push ebx
            lea edx, [esp + 0x64]
            call TimerString
            jmp L0049a1d3
            mov esi, dword ptr [gCurrent_race+0x8]
            mov eax, ecx
            cdq
            idiv esi
            mov eax, ecx
            inc edx
            push edx
            cdq
            idiv esi
            lea edx, [esp + 0x5c]
            inc eax
            push eax
            push offset gMatchString_00659cfc
            push edx
            call sprintf
            add esp, 0x10
            jmp L0049a1d3
            cmp ecx, ebx
            jl L0049a1ac
            push ecx
            mov ecx, 0x5c
            call GetMiscString
            push eax
            lea eax, [esp + 0x60]
            push offset gMatchString_00659cf4
            push eax
            call sprintf
            add esp, 0x10
            jmp L0049a1d3
    L0049a1ac:
            cmp esi, ebx
            je L0049a1cf
            mov ecx, 0x5d
    L0049a1b5:
            call GetMiscString
            push eax
            push 0x59101c
    L0049a1c0:
            lea ecx, [esp + 0x60]
            push ecx
            call sprintf
            add esp, 0xc
            jmp L0049a1d3
    L0049a1cf:
            mov byte ptr [esp + 0x58], bl
    L0049a1d3:
            mov dl, byte ptr [esp + 0x2c]
            mov esi, dword ptr [esp + 0x28]
            add dl, 0x30
            push ebx
            push ebx
            lea eax, [esi + 3]
            mov byte ptr [esp + 0x22], dl
            push 0x19
            push eax
            mov edx, 0x270
            lea ecx, [esp + 0x2a]
            mov byte ptr [esp + 0x2b], bl
            call PolyFontText
            mov edx, dword ptr [gCar_icons_model_actor]
            mov edi, dword ptr [esp + 0x14]
            push ebx
            add edx, 0x2c
            lea ecx, [edi - 0x14]
            mov dword ptr [esp + 0x24], ecx
            push ecx
            fild dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0x44188000
            push edx
            call BrMatrix34Translate
            mov eax, dword ptr [ebp + gNet_players+0x4c]
            mov edx, dword ptr [gCar_icons_model_actor]
            add esp, 0x10
            mov ecx, dword ptr [eax*8 + gCar_icons+0x4]
            mov eax, dword ptr [edx + 0x1c]
            push 8
            mov ecx, dword ptr [ecx*4 + gTexture_maps]
            mov dword ptr [eax + 0x40], ecx
            mov edx, dword ptr [gCar_icons_model_actor]
            mov eax, dword ptr [edx + 0x1c]
            push eax
            call BrMaterialUpdate
            mov ecx, dword ptr [ebp + gNet_players+0x4c]
            mov eax, dword ptr [gCar_icons_model_actor]
            add esp, 8
            mov edx, dword ptr [ecx*8 + gCar_icons]
            mov dword ptr [eax + 0x18], edx
            mov ecx, dword ptr [gCar_icons_model_actor]
            mov edx, dword ptr [gNet_score_camera]
            push ecx
            push edx
            call BrActorAdd
            mov eax, dword ptr [gDepth_buffer]
            mov ecx, dword ptr [gBack_screen]
            add esp, 8
            push eax
            mov eax, dword ptr [gNet_score_camera]
            push ecx
            push eax
            push eax
            call BrZbsSceneRender
            mov edx, dword ptr [gCar_icons_model_actor]
            add esp, 0x10
            push edx
            call BrActorRemove
            mov eax, dword ptr [esp + 0x14]
            add esp, 4
            lea ecx, [esi + 0x12]
            mov edx, 0x223
            push ebx
            push ebx
            push eax
            push ecx
            lea ecx, [esp + 0x68]
            call PolyFontText
            sub edi, 0x28
            add esi, 0x28
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x14], edi
            add eax, 4
            mov dword ptr [esp + 0x28], esi
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x2c]
    L0049a2e7:
            mov edx, dword ptr [esp + 0x24]
            inc eax
            add edx, 0xc
            cmp eax, 0xc
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x24], edx
            jl L00499b87
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1d8
            ret
            nop
            _emit 0x0a
            _emit 0xa1
            _emit 0x49
            _emit 0x00
            _emit 0x22
            _emit 0xa1
            _emit 0x49
            _emit 0x00
            _emit 0x22
            _emit 0xa1
            _emit 0x49
            _emit 0x00
            _emit 0x3a
            _emit 0xa1
            _emit 0x49
            _emit 0x00
            _emit 0x88
            _emit 0xa1
            _emit 0x49
            _emit 0x00
            _emit 0x60
            _emit 0xa1
            _emit 0x49
            _emit 0x00
            _emit 0xe2
            _emit 0xa0
            _emit 0x49
            _emit 0x00
            _emit 0x45
            _emit 0xa1
            _emit 0x49
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
