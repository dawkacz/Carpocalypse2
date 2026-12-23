/* Original assembly of ValueQuery. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052d8e0
br_error C2_NAKED C2_HOOK_STDCALL ValueQuery(br_token_value* tv, void** pextra, br_size_t* pextra_size, void* block, br_tv_template_entry* tep) {
    __asm {
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            push ebx
            push ebp
            mov cl, byte ptr [eax + 0xc]
            push esi
            test cl, 8
            push edi
            je L0052d8f9
            lea esi, [eax + 8]
            jmp L0052d8fe
    L0052d8f9:
            mov esi, dword ptr [eax + 8]
            add esi, edx
    L0052d8fe:
            movsx ecx, word ptr [eax + 0xe]
            dec ecx
            cmp ecx, 0x1f
            ja L0052e1a3
            jmp dword ptr [ecx*4 + 0x52e1b0]
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esi]
            mov dword ptr [ecx + 4], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [eax + 4], edx
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            movsx ecx, byte ptr [esi]
            mov edx, dword ptr [esp + 0x14]
            xor eax, eax
            mov dword ptr [edx + 4], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            movsx eax, word ptr [esi]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [ecx + 4], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov eax, dword ptr [esp + 0x14]
            xor edx, edx
            mov dl, byte ptr [esi]
            mov dword ptr [eax + 4], edx
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov edx, dword ptr [esp + 0x14]
            xor ecx, ecx
            mov cx, word ptr [esi]
            xor eax, eax
            mov dword ptr [edx + 4], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov eax, dword ptr [eax + 0x10]
            mov edi, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x14]
            and eax, edi
            neg eax
            sbb eax, eax
            neg eax
            mov dword ptr [ecx + 4], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov edx, dword ptr [eax + 0x10]
            mov edi, dword ptr [esi]
            mov eax, dword ptr [esp + 0x14]
            and edx, edi
            neg edx
            sbb edx, edx
            inc edx
            mov dword ptr [eax + 4], edx
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [ecx + 4], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [esp + 0x14]
            xor eax, eax
            fmul qword ptr [gMatchDouble_0058b870]
            fstp dword ptr [edx + 4]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            je L0052e143
            mov ebp, dword ptr [edi]
            test ebp, ebp
            je L0052e143
            mov ecx, dword ptr [esp + 0x1c]
            test ecx, ecx
            je L0052e143
            mov eax, dword ptr [ecx]
            cmp eax, 8
            jb L0052e143
            add eax, -8
            mov ebx, 2
            mov dword ptr [ecx], eax
    L0052da2c:
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov ecx, dword ptr [edi]
            add esi, 4
            mov dword ptr [ecx], eax
            mov edx, dword ptr [edi]
            add edx, 4
            dec ebx
            mov dword ptr [edi], edx
            jne L0052da2c
            mov eax, ebp
            jmp L0052e145
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 8
            jb L0052e0e7
            add ecx, -8
            mov dword ptr [edx], ecx
            mov ecx, 2
    L0052da88:
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [eax]
            add esi, 4
            fmul qword ptr [gMatchDouble_0058b870]
            _emit 0xd9
        _emit 0x1a
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec ecx
            mov dword ptr [eax], ebx
            jne L0052da88
            mov eax, edi
            jmp L0052e0e9
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            je L0052e0e7
            mov ebp, dword ptr [edi]
            test ebp, ebp
            je L0052e0e7
            mov ecx, dword ptr [esp + 0x1c]
            test ecx, ecx
            je L0052e0e7
            mov eax, dword ptr [ecx]
            cmp eax, 0xc
            jb L0052e0e7
            add eax, -0xc
            mov ebx, 3
            mov dword ptr [ecx], eax
    L0052dadf:
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov edx, dword ptr [edi]
            add esi, 4
            mov dword ptr [edx], eax
            mov edx, dword ptr [edi]
            add edx, 4
            dec ebx
            mov dword ptr [edi], edx
            jne L0052dadf
            mov eax, ebp
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0xc
            jb L0052e0e7
            add ecx, -0xc
            mov dword ptr [edx], ecx
            mov ecx, 3
    L0052db3b:
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [eax]
            add esi, 4
            fmul qword ptr [gMatchDouble_0058b870]
            _emit 0xd9
        _emit 0x1a
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec ecx
            mov dword ptr [eax], ebx
            jne L0052db3b
            mov eax, edi
            jmp L0052e0e9
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            je L0052e0e7
            mov ebp, dword ptr [edi]
            test ebp, ebp
            je L0052e0e7
            mov ecx, dword ptr [esp + 0x1c]
            test ecx, ecx
            je L0052e0e7
            mov eax, dword ptr [ecx]
            cmp eax, 0x10
            jb L0052e0e7
            add eax, -0x10
            mov ebx, 4
            mov dword ptr [ecx], eax
    L0052db92:
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov edx, dword ptr [edi]
            add esi, 4
            mov dword ptr [edx], eax
            mov edx, dword ptr [edi]
            add edx, 4
            dec ebx
            mov dword ptr [edi], edx
            jne L0052db92
            mov eax, ebp
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x10
            jb L0052e0e7
            add ecx, -0x10
            mov dword ptr [edx], ecx
            mov ecx, 4
    L0052dbee:
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [eax]
            add esi, 4
            fmul qword ptr [gMatchDouble_0058b870]
            _emit 0xd9
        _emit 0x1a
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec ecx
            mov dword ptr [eax], ebx
            jne L0052dbee
            mov eax, edi
            jmp L0052e0e9
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            je L0052e0e7
            mov ebp, dword ptr [edi]
            test ebp, ebp
            je L0052e0e7
            mov ecx, dword ptr [esp + 0x1c]
            test ecx, ecx
            je L0052e0e7
            mov eax, dword ptr [ecx]
            cmp eax, 0x18
            jb L0052e0e7
            add eax, -0x18
            mov ebx, 6
            mov dword ptr [ecx], eax
    L0052dc45:
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov edx, dword ptr [edi]
            add esi, 4
            mov dword ptr [edx], eax
            mov edx, dword ptr [edi]
            add edx, 4
            dec ebx
            mov dword ptr [edi], edx
            jne L0052dc45
            mov eax, ebp
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x18
            jb L0052e0e7
            add ecx, -0x18
            mov dword ptr [edx], ecx
            mov ecx, 6
    L0052dca1:
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [eax]
            add esi, 4
            fmul qword ptr [gMatchDouble_0058b870]
            _emit 0xd9
        _emit 0x1a
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec ecx
            mov dword ptr [eax], ebx
            jne L0052dca1
            mov eax, edi
            jmp L0052e0e9
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            je L0052e0e7
            mov ebp, dword ptr [edi]
            test ebp, ebp
            je L0052e0e7
            mov ecx, dword ptr [esp + 0x1c]
            test ecx, ecx
            je L0052e0e7
            mov eax, dword ptr [ecx]
            cmp eax, 0x40
            jb L0052e0e7
            add eax, -0x40
            mov ebx, 0x10
            mov dword ptr [ecx], eax
    L0052dcf8:
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov edx, dword ptr [edi]
            add esi, 4
            mov dword ptr [edx], eax
            mov edx, dword ptr [edi]
            add edx, 4
            dec ebx
            mov dword ptr [edi], edx
            jne L0052dcf8
            mov eax, ebp
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x40
            jb L0052e0e7
            add ecx, -0x40
            mov dword ptr [edx], ecx
            mov ecx, 0x10
    L0052dd54:
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [eax]
            add esi, 4
            fmul qword ptr [gMatchDouble_0058b870]
            _emit 0xd9
        _emit 0x1a
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec ecx
            mov dword ptr [eax], ebx
            jne L0052dd54
            mov eax, edi
            jmp L0052e0e9
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            je L0052e0e7
            mov ebp, dword ptr [edi]
            test ebp, ebp
            je L0052e0e7
            mov ecx, dword ptr [esp + 0x1c]
            test ecx, ecx
            je L0052e0e7
            mov eax, dword ptr [ecx]
            cmp eax, 0x30
            jb L0052e0e7
            add eax, -0x30
            mov ebx, 0xc
            mov dword ptr [ecx], eax
    L0052ddab:
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov edx, dword ptr [edi]
            add esi, 4
            mov dword ptr [edx], eax
            mov edx, dword ptr [edi]
            add edx, 4
            dec ebx
            mov dword ptr [edi], edx
            jne L0052ddab
            mov eax, ebp
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x30
            jb L0052e0e7
            add ecx, -0x30
            mov dword ptr [edx], ecx
            mov ecx, 0xc
    L0052de07:
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [eax]
            add esi, 4
            fmul qword ptr [gMatchDouble_0058b870]
            _emit 0xd9
        _emit 0x1a
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec ecx
            mov dword ptr [eax], ebx
            jne L0052de07
            mov eax, edi
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 8
            jb L0052e0e7
            add ecx, -8
            mov dword ptr [edx], ecx
            mov ecx, 2
    L0052de5e:
            mov edx, dword ptr [eax]
            mov ebx, dword ptr [esi]
            add esi, 4
            mov dword ptr [edx], ebx
            mov ebp, dword ptr [eax]
            add ebp, 4
            dec ecx
            mov dword ptr [eax], ebp
            jne L0052de5e
            mov eax, edi
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0xc
            jb L0052e0e7
            add ecx, -0xc
            mov dword ptr [edx], ecx
            mov ecx, 3
    L0052deaf:
            mov edx, dword ptr [eax]
            mov ebx, dword ptr [esi]
            add esi, 4
            mov dword ptr [edx], ebx
            mov ebp, dword ptr [eax]
            add ebp, 4
            dec ecx
            mov dword ptr [eax], ebp
            jne L0052deaf
            mov eax, edi
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x10
            jb L0052e0e7
            add ecx, -0x10
            mov dword ptr [edx], ecx
            mov ecx, 4
    L0052df00:
            mov edx, dword ptr [eax]
            mov ebx, dword ptr [esi]
            add esi, 4
            mov dword ptr [edx], ebx
            mov ebp, dword ptr [eax]
            add ebp, 4
            dec ecx
            mov dword ptr [eax], ebp
            jne L0052df00
            mov eax, edi
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x18
            jb L0052e0e7
            add ecx, -0x18
            mov dword ptr [edx], ecx
            mov ecx, 6
    L0052df51:
            mov edx, dword ptr [eax]
            mov ebx, dword ptr [esi]
            add esi, 4
            mov dword ptr [edx], ebx
            mov ebp, dword ptr [eax]
            add ebp, 4
            dec ecx
            mov dword ptr [eax], ebp
            jne L0052df51
            mov eax, edi
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x40
            jb L0052e0e7
            add ecx, -0x40
            mov dword ptr [edx], ecx
            mov ecx, 0x10
    L0052dfa2:
            mov edx, dword ptr [eax]
            mov ebx, dword ptr [esi]
            add esi, 4
            mov dword ptr [edx], ebx
            mov ebp, dword ptr [eax]
            add ebp, 4
            dec ecx
            mov dword ptr [eax], ebp
            jne L0052dfa2
            mov eax, edi
            jmp L0052e0e9
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052e0e7
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e0e7
            mov edx, dword ptr [esp + 0x1c]
            test edx, edx
            je L0052e0e7
            mov ecx, dword ptr [edx]
            cmp ecx, 0x30
            jb L0052e0e7
            add ecx, -0x30
            mov dword ptr [edx], ecx
            mov ecx, 0xc
    L0052dff3:
            mov edx, dword ptr [eax]
            mov ebx, dword ptr [esi]
            add esi, 4
            mov dword ptr [edx], ebx
            mov ebp, dword ptr [eax]
            add ebp, 4
            dec ecx
            mov dword ptr [eax], ebp
            jne L0052dff3
            mov eax, edi
            jmp L0052e0e9
            mov edx, dword ptr [esi]
            push edx
            call BrStrLen
            add esp, 4
            mov esi, dword ptr [esi]
            inc eax
            lea ecx, [eax + 3]
            mov eax, dword ptr [esp + 0x18]
            shr ecx, 2
            test eax, eax
            je L0052e0e7
            mov ebp, dword ptr [eax]
            test ebp, ebp
            je L0052e0e7
            mov ebx, dword ptr [esp + 0x1c]
            test ebx, ebx
            je L0052e0e7
            mov edx, dword ptr [ebx]
            lea edi, [ecx*4]
            cmp edi, edx
            ja L0052e0e7
            sub edx, edi
            mov dword ptr [ebx], edx
            mov edx, ecx
            dec ecx
            test edx, edx
            je L0052e0e3
            inc ecx
    L0052e064:
            mov edx, dword ptr [eax]
            mov edi, dword ptr [esi]
            add esi, 4
            mov dword ptr [edx], edi
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec ecx
            mov dword ptr [eax], ebx
            jne L0052e064
            mov eax, ebp
            jmp L0052e0e9
            mov ecx, dword ptr [esi]
            xor edx, edx
            mov eax, ecx
            test eax, eax
            mov dword ptr [esp + 0x24], eax
            je L0052e100
            mov esi, dword ptr [eax]
            add eax, 4
            test esi, esi
            je L0052e09c
    L0052e092:
            mov esi, dword ptr [eax]
            inc edx
            add eax, 4
            test esi, esi
            jne L0052e092
    L0052e09c:
            mov eax, dword ptr [esp + 0x18]
            lea edi, [edx + 1]
            test eax, eax
            je L0052e0e7
            mov ebp, dword ptr [eax]
            test ebp, ebp
            je L0052e0e7
            mov ebx, dword ptr [esp + 0x1c]
            test ebx, ebx
            je L0052e0e7
            mov edx, dword ptr [ebx]
            lea esi, [edi*4]
            cmp esi, edx
            ja L0052e0e7
            sub edx, esi
            mov dword ptr [ebx], edx
            mov edx, edi
            dec edi
            test edx, edx
            je L0052e0e3
            lea edx, [edi + 1]
    L0052e0d0:
            mov esi, dword ptr [eax]
            mov edi, dword ptr [ecx]
            add ecx, 4
            mov dword ptr [esi], edi
            mov ebx, dword ptr [eax]
            add ebx, 4
            dec edx
            mov dword ptr [eax], ebx
            jne L0052e0d0
    L0052e0e3:
            mov eax, ebp
            jmp L0052e0e9
    L0052e0e7:
            xor eax, eax
    L0052e0e9:
            mov ecx, dword ptr [esp + 0x14]
            test eax, eax
            mov dword ptr [ecx + 4], eax
            jne L0052e16d
            mov eax, 0x1004
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
    L0052e100:
            mov eax, dword ptr [esp + 0x18]
            lea edx, [esp + 0x24]
            test eax, eax
            je L0052e143
            mov edi, dword ptr [eax]
            test edi, edi
            je L0052e143
            mov esi, dword ptr [esp + 0x1c]
            test esi, esi
            je L0052e143
            mov ecx, dword ptr [esi]
            cmp ecx, 4
            jb L0052e143
            add ecx, -4
            mov dword ptr [esi], ecx
            xor ecx, ecx
    L0052e128:
            mov esi, dword ptr [eax]
            mov ebx, dword ptr [edx]
            add edx, 4
            mov dword ptr [esi], ebx
            mov ebx, dword ptr [eax]
            add ebx, 4
            mov esi, ecx
            dec ecx
            mov dword ptr [eax], ebx
            test esi, esi
            jne L0052e128
            mov eax, edi
            jmp L0052e145
    L0052e143:
            xor eax, eax
    L0052e145:
            mov edx, dword ptr [esp + 0x14]
            test eax, eax
            mov dword ptr [edx + 4], eax
            jne L0052e16d
            mov eax, 0x1004
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov ecx, dword ptr [esi]
            xor eax, eax
            cmp ecx, 1
            mov ecx, dword ptr [esp + 0x14]
            setne al
            mov dword ptr [ecx + 4], eax
    L0052e16d:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
            mov ecx, dword ptr [eax + 0x10]
            test ecx, ecx
            je L0052e1a3
            mov ecx, dword ptr [ecx]
            test ecx, ecx
            je L0052e1a3
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x24]
            push edx
            mov edx, dword ptr [esp + 0x20]
            add edx, 4
            push eax
            push edx
            call ecx
            add esp, 0x14
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x14
    L0052e1a3:
            pop edi
            pop esi
            pop ebp
            mov eax, 0x1001
            pop ebx
            ret 0x14
            nop
            _emit 0x25
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0x76
            _emit 0xe1
            _emit 0x52
            _emit 0x00
            _emit 0x13
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0x27
            _emit 0xde
            _emit 0x52
            _emit 0x00
            _emit 0x78
            _emit 0xde
            _emit 0x52
            _emit 0x00
            _emit 0xc9
            _emit 0xde
            _emit 0x52
            _emit 0x00
            _emit 0x1a
            _emit 0xdf
            _emit 0x52
            _emit 0x00
            _emit 0xbc
            _emit 0xdf
            _emit 0x52
            _emit 0x00
            _emit 0x6b
            _emit 0xdf
            _emit 0x52
            _emit 0x00
            _emit 0x38
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0x4b
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0x5e
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0x72
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0xc0
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0xdd
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0xf5
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0x51
            _emit 0xda
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xda
            _emit 0x52
            _emit 0x00
            _emit 0x04
            _emit 0xdb
            _emit 0x52
            _emit 0x00
            _emit 0x5b
            _emit 0xdb
            _emit 0x52
            _emit 0x00
            _emit 0xb7
            _emit 0xdb
            _emit 0x52
            _emit 0x00
            _emit 0x0e
            _emit 0xdc
            _emit 0x52
            _emit 0x00
            _emit 0x6a
            _emit 0xdc
            _emit 0x52
            _emit 0x00
            _emit 0x74
            _emit 0xdd
            _emit 0x52
            _emit 0x00
            _emit 0xd0
            _emit 0xdd
            _emit 0x52
            _emit 0x00
            _emit 0xc1
            _emit 0xdc
            _emit 0x52
            _emit 0x00
            _emit 0x1d
            _emit 0xdd
            _emit 0x52
            _emit 0x00
            _emit 0x0d
            _emit 0xe0
            _emit 0x52
            _emit 0x00
            _emit 0x7b
            _emit 0xe0
            _emit 0x52
            _emit 0x00
            _emit 0x5c
            _emit 0xe1
            _emit 0x52
            _emit 0x00
            _emit 0x87
            _emit 0xd9
            _emit 0x52
            _emit 0x00
            _emit 0xa4
            _emit 0xd9
            _emit 0x52
            _emit 0x00
    }
}
