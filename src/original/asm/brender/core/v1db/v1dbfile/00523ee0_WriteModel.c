/* Original assembly of WriteModel. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00523ee0
br_uint_32 C2_NAKED C2_HOOK_CDECL WriteModel(br_model* mp, br_datafile* df) {
    __asm {
            sub esp, 0x68
            xor eax, eax
            push ebx
            mov ebx, dword ptr [esp + 0x70]
            push esi
            push edi
            mov esi, dword ptr [ebx + 0xc]
            mov edi, dword ptr [ebx + 8]
            test esi, esi
            sete al
            xor ecx, ecx
            test edi, edi
            sete cl
            or eax, ecx
            je L00523f4f
            mov ebx, dword ptr [ebx + 4]
            test ebx, ebx
            je L00523f12
            push ebx
            call BrWarning
            add esp, 4
    L00523f12:
            push offset gMatchFloat_00664a70
            call BrWarning
            add esp, 4
            push offset gMatchData_00664aa8
            call BrWarning
            add esp, 4
            push offset gMatchFloat_00664ae0
            call BrWarning
            add esp, 4
            push offset gMatchFloat_00664b1c
            call BrFailure
            add esp, 4
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x68
            ret
    L00523f4f:
            push ebp
            mov ebp, 1
            test esi, esi
            je L00524002
            mov eax, dword ptr [v1db+0x4b4]
            xor edx, edx
            mov dx, word ptr [ebx + 0x12]
            push 9
            shl edx, 2
            push edx
            push eax
            call BrResAllocate
            xor edx, edx
            add esp, 0xc
            cmp word ptr [ebx + 0x12], dx
            mov esi, eax
            mov dword ptr [esp + 0x10], esi
            jbe L00523fa4
            xor eax, eax
            mov ecx, esi
    L00523f89:
            mov edi, dword ptr [ebx + 0xc]
            inc edx
            add ecx, 4
            mov edi, dword ptr [eax + edi + 8]
            add eax, 0x28
            mov dword ptr [ecx - 4], edi
            xor edi, edi
            mov di, word ptr [ebx + 0x12]
            cmp edx, edi
            jl L00523f89
    L00523fa4:
            xor ecx, ecx
            push offset PtrCompare
            mov cx, word ptr [ebx + 0x12]
            push 4
            push ecx
            push esi
            call BrQsort
            add esp, 0x10
            cmp word ptr [ebx + 0x12], bp
            mov edi, ebp
            mov esi, ebp
            mov dword ptr [esp + 0x7c], edi
            jbe L00523ff1
            mov edx, dword ptr [esp + 0x10]
            add edx, 4
            mov ecx, edx
    L00523fd2:
            mov eax, dword ptr [ecx]
            cmp eax, dword ptr [ecx - 4]
            je L00523fdf
            mov dword ptr [edx], eax
            inc edi
            add edx, 4
    L00523fdf:
            xor eax, eax
            inc esi
            mov ax, word ptr [ebx + 0x12]
            add ecx, 4
            cmp esi, eax
            jl L00523fd2
            mov dword ptr [esp + 0x7c], edi
    L00523ff1:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + edi*4 - 4]
            test eax, eax
            jne L00524002
            dec edi
            mov dword ptr [esp + 0x7c], edi
    L00524002:
            mov eax, dword ptr [ebx + 8]
            xor ecx, ecx
            mov cx, word ptr [ebx + 0x10]
            xor edx, edx
            cmp ecx, edx
            mov dword ptr [esp + 0x14], edx
            jle L00524045
            lea esi, [eax + 0x10]
    L00524018:
            fld dword ptr [esi - 4]
            fcomp dword ptr [gMatchData_0058b7dc]
            fnstsw ax
            test ah, 0x40
            je L00524041
            _emit 0xd9
        _emit 0x06
            fcomp dword ptr [gMatchData_0058b7dc]
            fnstsw ax
            test ah, 0x40
            je L00524041
            inc edx
            add esi, 0x28
            cmp edx, ecx
            jl L00524018
            jmp L00524045
    L00524041:
            mov dword ptr [esp + 0x14], ebp
    L00524045:
            mov ecx, 0x17
            mov esi, ebx
            lea edi, [esp + 0x1c]
            lea edx, [esp + 0x1c]
            rep movsd
            mov esi, dword ptr [esp + 0x80]
            and word ptr [esp + 0x3c], 0x17
            push edx
            push offset br_model_F
            mov edi, dword ptr [esi + 4]
            push esi
            call dword ptr [edi + 0x24]
            push eax
            push 0x36
            push esi
            call dword ptr [edi + 8]
            mov eax, dword ptr [esi + 4]
            lea ecx, [esp + 0x1c]
            push ecx
            push offset br_model_F
            push esi
            call dword ptr [eax + 0x1c]
            mov ax, word ptr [ebx + 0x10]
            test ax, ax
            je L0052414c
            mov edx, dword ptr [ebx + 8]
            and eax, 0xffff
            mov edi, eax
            mov eax, dword ptr [esi + 4]
            push 0
            push offset br_vertex_F
            push esi
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x8c], eax
            call dword ptr [eax + 0x24]
            mov ebp, eax
            mov eax, dword ptr [esi + 4]
            push esi
            imul ebp, edi
            call dword ptr [eax + 0x18]
            mov ecx, dword ptr [esp + 0x80]
            add ebp, eax
            push ebp
            push 0x17
            push esi
            call dword ptr [ecx + 8]
            mov edx, dword ptr [esi + 4]
            push edi
            push esi
            call dword ptr [edx + 0x10]
            mov eax, dword ptr [esp + 0x18]
            push edi
            push eax
            push offset br_vertex_F
            push esi
            call DfStructWriteArray
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0052414c
            mov ecx, dword ptr [ebx + 8]
            mov eax, dword ptr [esi + 4]
            push 0
            xor edi, edi
            mov di, word ptr [ebx + 0x10]
            push offset br_vertex_uv_F
            push esi
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x8c], eax
            call dword ptr [eax + 0x24]
            mov edx, dword ptr [esi + 4]
            mov ebp, eax
            push esi
            imul ebp, edi
            call dword ptr [edx + 0x18]
            add ebp, eax
            mov eax, dword ptr [esp + 0x80]
            push ebp
            push 0x18
            push esi
            call dword ptr [eax + 8]
            mov ecx, dword ptr [esi + 4]
            push edi
            push esi
            call dword ptr [ecx + 0x10]
            mov edx, dword ptr [esp + 0x18]
            push edi
            push edx
            push offset br_vertex_uv_F
            push esi
            call DfStructWriteArray
    L0052414c:
            mov di, word ptr [ebx + 0x12]
            test di, di
            je L005242ed
            mov eax, dword ptr [ebx + 0xc]
            push 0
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esi + 4]
            push offset br_face_F
            push esi
            and edi, 0xffff
            mov dword ptr [esp + 0x8c], eax
            call dword ptr [eax + 0x24]
            mov ecx, dword ptr [esi + 4]
            mov ebp, eax
            push esi
            imul ebp, edi
            call dword ptr [ecx + 0x18]
            mov edx, dword ptr [esp + 0x80]
            add ebp, eax
            push ebp
            push 0x35
            push esi
            call dword ptr [edx + 8]
            mov eax, dword ptr [esi + 4]
            push edi
            push esi
            call dword ptr [eax + 0x10]
            mov ecx, dword ptr [esp + 0x18]
            push edi
            push ecx
            push offset br_face_F
            push esi
            call DfStructWriteArray
            mov edi, dword ptr [esp + 0x7c]
            test edi, edi
            je L005242ed
            mov edx, dword ptr [esi + 4]
            push esi
            call dword ptr [edx + 0x18]
            test edi, edi
            mov ebp, eax
            jle L005241ff
            mov eax, dword ptr [esp + 0x7c]
            mov edi, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x80], eax
    L005241d8:
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 4]
            push eax
            push esi
            call dword ptr [ecx + 0x3c]
            add ebp, eax
            mov eax, dword ptr [esp + 0x80]
            add edi, 4
            dec eax
            mov dword ptr [esp + 0x80], eax
            jne L005241d8
            mov edi, dword ptr [esp + 0x7c]
    L005241ff:
            mov ecx, dword ptr [esi + 4]
            push ebp
            push 0x16
            push esi
            call dword ptr [ecx + 8]
            mov edx, dword ptr [esi + 4]
            push edi
            push esi
            call dword ptr [edx + 0x10]
            test edi, edi
            jle L00524234
            mov edi, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x7c]
    L0052421d:
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [ecx + 4]
            push edx
            push esi
            call dword ptr [eax + 0x34]
            add edi, 4
            dec ebp
            jne L0052421d
            mov edi, dword ptr [esp + 0x7c]
    L00524234:
            mov ecx, dword ptr [v1db+0x4b4]
            xor eax, eax
            mov ax, word ptr [ebx + 0x12]
            mov ebp, dword ptr [ebx + 0xc]
            mov dword ptr [esp + 0x7c], eax
            add eax, eax
            push 9
            push eax
            push ecx
            call BrResAllocate
            mov ecx, dword ptr [esp + 0x88]
            add esp, 0xc
            test ecx, ecx
            mov dword ptr [esp + 0x14], eax
            mov ebx, eax
            jle L005242b7
            add ebp, 8
            mov dword ptr [esp + 0x80], ecx
    L00524270:
            mov word ptr [ebx], 0
            mov edx, dword ptr [ebp]
            test edx, edx
            je L00524298
            xor eax, eax
            test edi, edi
            jle L00524298
            mov ecx, dword ptr [esp + 0x10]
    L00524286:
            cmp dword ptr [ecx], edx
            je L00524294
            inc eax
            add ecx, 4
            cmp eax, edi
            jl L00524286
            jmp L00524298
    L00524294:
            inc eax
            mov word ptr [ebx], ax
    L00524298:
            mov eax, dword ptr [esp + 0x80]
            add ebp, 0x28
            add ebx, 2
            dec eax
            mov dword ptr [esp + 0x80], eax
            jne L00524270
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x7c]
    L005242b7:
            mov edi, dword ptr [esi + 4]
            push 2
            push 1
            push 0
            push ecx
            push eax
            push esi
            call dword ptr [edi + 0x30]
            push eax
            push 0x1a
            push esi
            call dword ptr [edi + 8]
            mov eax, dword ptr [esp + 0x7c]
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 4]
            push 2
            push 1
            push 0
            push eax
            push edi
            push esi
            call dword ptr [edx + 0x28]
            push edi
            call BrResFree
            add esp, 4
    L005242ed:
            push esi
            call FopWrite_END
            mov ecx, dword ptr [esp + 0x10]
            push ecx
            call BrResFree
            add esp, 4
            xor eax, eax
            pop ebp
            pop edi
            pop esi
            pop ebx
            add esp, 0x68
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
