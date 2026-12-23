/* Original assembly of ReadSmashableEnvironment. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f0450
void C2_NAKED C2_HOOK_FASTCALL ReadSmashableEnvironment(FILE* pF, const char* pPath) {
    __asm {
            sub esp, 0x214
            push ebx
            push ebp
            push esi
            push edi
            xor esi, esi
            push 0xf9
            mov edi, edx
            mov ebx, ecx
            push 0xc80
            mov dword ptr [gCount_smashable_noncars], esi
            mov dword ptr [gCount_smashable_noncar_shrapnel_actors], esi
            call BrMemAllocate
            add esp, 8
            mov ecx, ebx
            mov dword ptr [gSmashable_noncars], eax
            call GetAnInt
            mov dword ptr [gCount_track_smashable_environment_specs], eax
            mov dword ptr [gCount_track_smashable_environment_specs_2], eax
            add eax, 0x1e
            push 0xf9
            lea eax, [eax + eax*4]
            mov dword ptr [gCapacity_track_smashables], eax
            lea ecx, [eax + eax*2]
            shl ecx, 3
            sub ecx, eax
            shl ecx, 5
            push ecx
            call BrMemAllocate
            mov ebp, eax
            mov dword ptr [gSmashable_track_environment_path], edi
            mov ecx, 0x64
            xor eax, eax
            mov edi, offset gSmashable_track_indexable_triggers
            add esp, 8
            rep stosd
            mov eax, dword ptr [gCount_track_smashable_environment_specs]
            xor ecx, ecx
            mov edi, ebp
            cmp eax, esi
            mov dword ptr [gTrack_smashable_environment_specs], ebp
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x10], edi
            jle L004f0912
            add ebp, 0x2d0
            jmp L004f04fb
    L004f04f5:
            mov edi, dword ptr [esp + 0x10]
            xor esi, esi
    L004f04fb:
            mov ecx, ebx
            call GetAnInt
            lea edx, [esp + 0x24]
            mov ecx, ebx
            mov dword ptr [edi], eax
            mov dword ptr [ebp - 0x2c0], esi
            call GetAString
            mov al, byte ptr [esp + 0x24]
            cmp al, 0x26
            jne L004f0543
            mov cl, byte ptr [esp + 0x25]
            cmp cl, 0x30
            jl L004f053f
            cmp cl, 0x39
            jg L004f053f
            mov cl, byte ptr [esp + 0x27]
            test cl, cl
            jne L004f053f
            mov dword ptr [ebp - 0x2c8], 2
            jmp L004f05ad
    L004f053f:
            cmp al, 0x26
            je L004f05a3
    L004f0543:
            lea edx, [esp + 0x24]
            push offset gFrontend_QUIT+0xbb7c
            push edx
            call strstr
            add esp, 8
            test eax, eax
            jne L004f05a3
            lea eax, [esp + 0x24]
            push offset gSplit_triangle_vertex_orders+0x1a4
            push eax
            call strstr
            add esp, 8
            test eax, eax
            jne L004f05a3
            lea ecx, [esp + 0x24]
            push offset gDefault_drone_direction+0x6dc
            push ecx
            call strstr
            add esp, 8
            test eax, eax
            jne L004f05a3
            lea edx, [esp + 0x24]
            push offset gSplit_triangle_vertex_orders+0x19c
            push edx
            call strstr
            add esp, 8
            test eax, eax
            jne L004f05a3
            mov dword ptr [ebp - 0x2c8], esi
            jmp L004f05ad
    L004f05a3:
            mov dword ptr [ebp - 0x2c8], 1
    L004f05ad:
            mov eax, dword ptr [ebp - 0x2c8]
            sub eax, esi
            je L004f0611
            dec eax
            je L004f05f1
            dec eax
            jne L004f0637
            mov al, byte ptr [esp + 0x25]
            mov cl, 0xa
            add al, 0x18
            imul cl
            mov cl, byte ptr [esp + 0x26]
            add al, cl
            mov ecx, ebx
            mov byte ptr [ebp - 0x2cc], al
            call GetAnInt
            xor edx, edx
            mov byte ptr [ebp - 0x2cb], al
            mov dl, byte ptr [ebp - 0x2cc]
            mov dword ptr [edx*4 + gSmashable_track_indexable_triggers], edi
            jmp L004f0637
    L004f05f1:
            lea eax, [esp + 0x24]
            push eax
            call BrModelFind
            add esp, 4
            cmp eax, esi
            mov dword ptr [ebp - 0x2cc], eax
            jne L004f0637
            lea ecx, [esp + 0x24]
            push ecx
            push 0x79
            jmp L004f062f
    L004f0611:
            lea edx, [esp + 0x24]
            push edx
            call BrMaterialFind
            add esp, 4
            cmp eax, esi
            mov dword ptr [ebp - 0x2cc], eax
            jne L004f0637
            lea eax, [esp + 0x24]
            push eax
            push 0x78
    L004f062f:
            call FatalError
            add esp, 8
    L004f0637:
            push 6
            mov edx, offset gSmashable_item_mode_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            cmp eax, 1
            mov dword ptr [ebp - 0x2c4], eax
            je L004f0792
            cmp eax, 2
            je L004f0792
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp - 0x2bc]
            mov ecx, ebx
            call GetAnInt
            xor edi, edi
            cmp eax, esi
            mov dword ptr [ebp - 0x2b8], eax
            jle L004f06a8
            lea esi, [ebp - 0x2b4]
    L004f0683:
            mov ecx, ebx
            call GetAnInt
            mov edx, eax
            mov ecx, offset gTrack_storage_space
            call LoadSingleSound
            mov dword ptr [esi], eax
            mov eax, dword ptr [ebp - 0x2b8]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L004f0683
            xor esi, esi
    L004f06a8:
            lea ecx, [ebp - 0x2a8]
            lea edx, [ebp - 0x2a4]
            push ecx
            mov ecx, ebx
            call ReadShrapnelSpec
            lea edi, [ebp - 0x94]
            mov ecx, ebx
            mov edx, edi
            call ReadExplosion
            lea edx, [edi + 8]
            mov ecx, ebx
            call ReadSpillData
            lea edi, [ebp - 0x5c]
            mov ecx, ebx
            mov edx, edi
            call ReadNonCarCuboidActivation
            lea edx, [edi + 8]
            mov ecx, ebx
            call ReadShrapnelSideEffects
            mov ecx, ebx
            call GetAnInt
            test al, 1
            mov dword ptr [edi + 0x14], eax
            je L004f0703
            mov ecx, ebx
            call GetAnInt
            mov dword ptr [edi + 0x10], eax
    L004f0703:
            mov ecx, ebx
            call GetAnInt
            mov edx, offset gRepeatability_names
            mov ecx, ebx
            push 4
            mov dword ptr [edi + 0x18], eax
            call GetALineAndInterpretCommand
            cmp eax, esi
            mov dword ptr [ebp - 0x40], eax
            je L004f074a
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp - 0x3c]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp - 0x38]
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp - 0x34], eax
            call GetAnInt
            mov dword ptr [ebp - 0x30], eax
    L004f074a:
            mov ecx, ebx
            call GetAnInt
            test al, al
            mov byte ptr [ebp - 0x28], al
            jbe L004f084f
            lea edi, [ebp - 0x26]
    L004f075f:
            lea edx, [esp + 0x18]
            mov ecx, ebx
            push edx
            lea edx, [esp + 0x24]
            call GetPairOfInts
            xor edx, edx
            inc esi
            mov ax, word ptr [esp + 0x20]
            mov cx, word ptr [esp + 0x18]
            mov word ptr [edi + 2], ax
            mov word ptr [edi], cx
            mov dl, byte ptr [ebp - 0x28]
            add edi, 4
            cmp esi, edx
            jl L004f075f
            jmp L004f084f
    L004f0792:
            lea edi, [esp + 0x124]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp - 0x26c]
            repne scasb
            not ecx
            mov dword ptr [edx], esi
            lea esi, [ebp - 0x2bc]
            sub edi, ecx
            mov dword ptr [esp + 0x1c], esi
            mov eax, ecx
            mov esi, edi
            mov edi, dword ptr [esp + 0x1c]
            push offset gTrack_storage_space
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            or ecx, 0xffffffff
            mov dword ptr [ebp - 0x27c], ecx
            mov eax, dword ptr [ebp - 0x2cc]
            mov dword ptr [ebp - 0x278], eax
            xor eax, eax
            mov dword ptr [ebp - 0x270], eax
            mov dword ptr [ebp - 0x27c], ecx
            mov dword ptr [ebp - 0x250], eax
            mov dword ptr [ebp - 0x24c], eax
            mov dword ptr [ebp - 0x248], eax
            mov dword ptr [ebp - 0x244], eax
            mov dword ptr [ebp - 0x268], eax
            mov dword ptr [ebp - 0x264], eax
            mov dword ptr [ebp - 0x260], eax
            mov dword ptr [ebp - 0x25c], 0x3f800000
            mov dword ptr [ebp - 0x258], eax
            mov dword ptr [ebp - 0x254], eax
            mov edi, dword ptr [ebp - 0x2c4]
            xor ecx, ecx
            cmp edi, 2
            lea eax, [ebp - 0x274]
            sete cl
            push ecx
            push eax
            mov ecx, ebx
            call LoadSmashableLevels
    L004f084f:
            mov eax, dword ptr [ebp - 0x2c4]
            cmp eax, 3
            je L004f08bc
            cmp eax, 4
            jne L004f08bc
            lea edx, [esp + 0x124]
            mov ecx, ebx
            call GetAString
            lea ecx, [esp + 0x124]
            push ecx
            call BrModelFind
            add esp, 4
            mov dword ptr [ebp - 0x10], eax
            test eax, eax
            jne L004f0899
            lea edx, [esp + 0x124]
            push edx
            push 0x81
            call FatalError
            add esp, 8
    L004f0899:
            mov ecx, ebx
            call GetAnInt
            test eax, eax
            mov dword ptr [ebp - 0xc], eax
            je L004f08bc
            mov ecx, ebx
            call GetAnInt
            lea edx, [ebp - 4]
            mov ecx, ebx
            push ebp
            mov dword ptr [ebp - 8], eax
            call GetPairOfInts
    L004f08bc:
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            call GetAnInt
            mov esi, dword ptr [esp + 0x10]
            xor eax, eax
            mov dword ptr [ebp + 8], eax
            mov dword ptr [ebp + 4], eax
            mov byte ptr [ebp + 0xc], al
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCount_track_smashable_environment_specs]
            inc eax
            add esi, 0x2e0
            add ebp, 0x2e0
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], esi
            jl L004f04f5
            mov ecx, eax
            mov edi, esi
    L004f0912:
            cmp ecx, dword ptr [gCapacity_track_smashables]
            jge L004f0933
            lea eax, [edi + 8]
    L004f091d:
            mov dword ptr [eax], 0xffffffff
            mov edx, dword ptr [gCapacity_track_smashables]
            inc ecx
            add eax, 0x2e0
            cmp ecx, edx
            jl L004f091d
    L004f0933:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret
    }
}
