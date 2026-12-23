/* Original assembly of PolyhedronCollisionShape_AddPoint. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00421790
int C2_NAKED C2_HOOK_FASTCALL PolyhedronCollisionShape_AddPoint(tCollision_shape_polyhedron_data* pPolyhedron, br_vector3* pVertex, tU8 pVertex_index, tPolyhedron_edge_indexes* pEdge_to_plane_indices) {
    __asm {
            mov eax, 0x4ac8
            call _chkstk
            mov dword ptr [esp + 0x38], edx
            mov byte ptr [esp + 4], 0
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [ecx + 8]
            mov ebp, 1
            test edi, edi
            jle L00421838
            mov ebx, dword ptr [ecx + 0x14]
            xor esi, esi
    L004217bc:
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            mov eax, esi
            shl eax, 4
            add eax, ebx
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x15
        _emit 0x5c
        _emit 0x99
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L004217fc
            fstp st(0)
            mov eax, 1
            jmp L00421812
    L004217fc:
            _emit 0xd8
        _emit 0x1d
        _emit 0x58
        _emit 0x99
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L00421810
            mov eax, 2
            jmp L00421812
    L00421810:
            xor eax, eax
    L00421812:
            mov dword ptr [esp + esi*4 + 0xe50], eax
            not eax
            and eax, 1
            and ebp, eax
            mov al, byte ptr [esp + 0x14]
            inc al
            mov byte ptr [esp + 0x14], al
            mov esi, dword ptr [esp + 0x14]
            and esi, 0xff
            cmp esi, edi
            jl L004217bc
    L00421838:
            test ebp, ebp
            je L0042184b
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4ac8
            ret 8
    L0042184b:
            mov eax, dword ptr [ecx + 4]
            xor ebp, ebp
            test eax, eax
            mov dword ptr [esp + 0x34], ebp
            mov dword ptr [esp + 0x30], ebp
            mov byte ptr [esp + 0x14], 0
            jle L00421d58
            lea eax, [esp + 0x58]
            lea edx, [esp + 0x755]
            mov dword ptr [esp + 0x2c], eax
            lea eax, [esp + 0x754]
            xor esi, esi
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x10], eax
            lea edi, [esp + 0x25a0]
    L0042188c:
            mov ebx, dword ptr [esp + 0x4ae0]
            lea edx, [esi + esi]
            xor eax, eax
            mov al, byte ptr [ebx + edx]
            mov dword ptr [esp + 0x20], eax
            mov eax, dword ptr [esp + eax*4 + 0xe50]
            mov dword ptr [esp + 0x28], eax
            xor eax, eax
            mov al, byte ptr [ebx + edx + 1]
            mov ebx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x44], eax
            mov eax, dword ptr [esp + eax*4 + 0xe50]
            test ebx, ebx
            je L004218cb
            test eax, eax
            je L004218cb
            xor ebx, ebx
            jmp L004218d0
    L004218cb:
            mov ebx, 1
    L004218d0:
            mov dword ptr [esp + esi*4 + 0x17a0], ebx
            mov esi, dword ptr [esp + 0x28]
            mov ebx, eax
            xor ebx, esi
            test bl, 1
            je L00421d39
            and esi, 2
            jne L00421c49
            test al, 2
            jne L00421c49
            mov eax, dword ptr [ecx + 0x10]
            mov ebp, dword ptr [ecx + 0xc]
            xor ebx, ebx
            mov bl, byte ptr [eax + edx]
            lea esi, [eax + edx]
            xor eax, eax
            mov al, byte ptr [esi + 1]
            mov esi, ebx
            lea ebx, [esi + esi*2]
            lea esi, [eax + eax*2]
            lea eax, [ebp + ebx*4]
            mov ebx, dword ptr [esp + 0x48]
            lea ebp, [ebp + esi*4]
            _emit 0xd9
        _emit 0x03
            fld dword ptr [ebx + 4]
            fld dword ptr [ebp + 4]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [ebp + 8]
            fxch st(4)
            _emit 0xd8
        _emit 0x20
            fxch st(3)
            fsub dword ptr [eax + 4]
            fld dword ptr [ebx + 8]
            fxch st(4)
            fstp dword ptr [esp + 0x38]
            fxch st(4)
            fsub dword ptr [eax + 8]
            fxch st(3)
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0x4c]
            fld st(1)
            fmul dword ptr [esp + 0x38]
            fld st(2)
            fxch st(6)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(4)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fst dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(4)
            fsubp st(1), st(0)
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [edi - 8]
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(2)
            fstp st(1)
            fld st(0)
            fxch st(2)
            fstp dword ptr [edi - 4]
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [edi - 4]
            fld dword ptr [edi - 8]
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589940]
            fnstsw ax
            test ah, 0x41
            jne L00421a14
            fdivr qword ptr [gMatchDouble_00589948]
            fld dword ptr [edi - 8]
            fmul st(0), st(1)
            fstp dword ptr [edi - 8]
            fld dword ptr [edi - 4]
            fmul st(0), st(1)
            fstp dword ptr [edi - 4]
            _emit 0xd9
        _emit 0x07
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x1f
            fstp st(0)
            jmp L00421a2a
    L00421a14:
            mov dword ptr [edi - 8], 0x3f800000
            mov dword ptr [edi - 4], 0
            fstp st(0)
            mov dword ptr [edi], 0
    L00421a2a:
            mov esi, dword ptr [esp + 0x44]
            mov eax, dword ptr [esp + 0x20]
            mov ebp, dword ptr [ecx + 0x14]
            shl esi, 4
            shl eax, 4
            add esi, ebp
            add eax, ebp
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fld st(2)
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [edi - 8]
            fld dword ptr [edi - 4]
            fmul dword ptr [esi + 4]
            faddp st(1), st(0)
            fld dword ptr [edi - 4]
            _emit 0xd9
        _emit 0x07
            fmul dword ptr [esi + 8]
            faddp st(2), st(0)
            fld dword ptr [eax + 4]
            fxch st(5)
            fmul dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x00
            fxch st(5)
            fmul dword ptr [esp + 0x20]
            faddp st(1), st(0)
            fxch st(3)
            fmul st(0), st(6)
            faddp st(3), st(0)
            fxch st(2)
            fmulp st(1), st(0)
            fld dword ptr [esi + 8]
            fxch st(3)
            fmul dword ptr [edi - 8]
            fld dword ptr [eax + 8]
            fxch st(5)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(2), st(0)
            _emit 0xd9
        _emit 0x00
            _emit 0xd9
        _emit 0x07
            fmul dword ptr [eax + 8]
            faddp st(3), st(0)
            _emit 0xd8
        _emit 0x0e
            fld dword ptr [esi + 4]
            fxch st(5)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fld dword ptr [eax + 4]
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(2), st(0)
            fxch st(1)
            fmulp st(1), st(0)
            fsubp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589954]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00421aee
            fld dword ptr [edi - 8]
            fchs
            fstp dword ptr [edi - 8]
            fld dword ptr [edi - 4]
            fchs
            fstp dword ptr [edi - 4]
            _emit 0xd9
        _emit 0x07
            fchs
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [edi + 4]
            fchs
            fstp dword ptr [edi + 4]
    L00421aee:
            fld dword ptr [edi - 8]
            fld dword ptr [edi - 4]
            fld dword ptr [ebx + 4]
            _emit 0xd9
        _emit 0x07
            fxch st(3)
            _emit 0xd8
        _emit 0x0b
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebx + 8]
            mov eax, dword ptr [esp + 0x28]
            mov bl, byte ptr [ecx + 8]
            test eax, eax
            faddp st(1), st(0)
            mov al, byte ptr [esp + 0x30]
            fchs
            fstp dword ptr [edi + 4]
            je L00421b2e
            mov esi, dword ptr [esp + 0x4ae0]
            add al, bl
            mov byte ptr [esi + edx], al
            jmp L00421b3b
    L00421b2e:
            mov esi, dword ptr [esp + 0x4ae0]
            add al, bl
            mov byte ptr [esi + edx + 1], al
    L00421b3b:
            mov eax, dword ptr [ecx + 8]
            mov esi, dword ptr [esp + 0x30]
            mov ebp, dword ptr [esp + 0x34]
            lea ebx, [esi + eax]
            mov eax, dword ptr [ecx + 0x10]
            add edx, eax
            xor eax, eax
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x20], ebx
            mov dl, byte ptr [edx]
            test ebp, ebp
            jle L00421b85
            lea esi, [esp + 0x755]
    L00421b65:
            cmp byte ptr [esi - 1], dl
            jne L00421b7d
            mov bl, byte ptr [esp + 0x4adc]
            cmp byte ptr [esi], bl
            mov ebx, dword ptr [esp + 0x20]
            je L00421fc2
    L00421b7d:
            inc eax
            add esi, 2
            cmp eax, ebp
            jl L00421b65
    L00421b85:
            mov esi, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x24]
            inc ebp
            add eax, 2
            mov byte ptr [esi], dl
            mov dl, byte ptr [esp + 0x4adc]
            mov byte ptr [eax - 2], dl
            mov edx, dword ptr [esp + 0x2c]
            add esi, 2
            mov dword ptr [esp + 0x34], ebp
            mov byte ptr [edx], bl
            add edx, 2
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x2c], edx
    L00421bb9:
            mov eax, dword ptr [esp + 0x1c]
            mov dl, byte ptr [eax + 1]
            xor eax, eax
            test ebp, ebp
            mov byte ptr [esp + 0x1b], dl
            jle L00421c04
            lea esi, [esp + 0x755]
    L00421bd1:
            cmp byte ptr [esi - 1], dl
            jne L00421be5
            mov dl, byte ptr [esp + 0x4adc]
            cmp byte ptr [esi], dl
            je L00421bef
            mov dl, byte ptr [esp + 0x1b]
    L00421be5:
            inc eax
            add esi, 2
            cmp eax, ebp
            jl L00421bd1
            jmp L00421c04
    L00421bef:
            mov edx, dword ptr [esp + 0x30]
            mov byte ptr [esp + eax*2 + 0x59], bl
            inc edx
            add edi, 0x10
            mov dword ptr [esp + 0x30], edx
            jmp L00421d39
    L00421c04:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x24]
            inc ebp
            add esi, 2
            mov byte ptr [eax], dl
            mov dl, byte ptr [esp + 0x4adc]
            mov byte ptr [esi - 2], dl
            mov edx, dword ptr [esp + 0x2c]
            add eax, 2
            mov dword ptr [esp + 0x34], ebp
            mov byte ptr [edx], bl
            add edx, 2
            mov dword ptr [esp + 0x2c], edx
            mov edx, dword ptr [esp + 0x30]
            inc edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x24], esi
            mov dword ptr [esp + 0x30], edx
            add edi, 0x10
            jmp L00421d39
    L00421c49:
            mov ebx, dword ptr [esp + 0x20]
            test esi, esi
            jne L00421c55
            mov ebx, dword ptr [esp + 0x44]
    L00421c55:
            mov eax, dword ptr [ecx + 0x10]
            mov dword ptr [esp + 0x28], ebx
            add edx, eax
            xor eax, eax
            mov dword ptr [esp + 0x1c], edx
            mov dl, byte ptr [edx]
            test ebp, ebp
            jle L00421c95
            lea esi, [esp + 0x755]
    L00421c71:
            cmp byte ptr [esi - 1], dl
            jne L00421c85
            mov bl, byte ptr [esp + 0x4adc]
            cmp byte ptr [esi], bl
            mov ebx, dword ptr [esp + 0x28]
            je L00421c8f
    L00421c85:
            inc eax
            add esi, 2
            cmp eax, ebp
            jl L00421c71
            jmp L00421c95
    L00421c8f:
            mov byte ptr [esp + eax*2 + 0x59], bl
            jmp L00421cc9
    L00421c95:
            mov esi, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x24]
            inc ebp
            add eax, 2
            mov byte ptr [esi], dl
            mov dl, byte ptr [esp + 0x4adc]
            mov byte ptr [eax - 2], dl
            mov edx, dword ptr [esp + 0x2c]
            add esi, 2
            mov dword ptr [esp + 0x34], ebp
            mov byte ptr [edx], bl
            add edx, 2
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x2c], edx
    L00421cc9:
            mov eax, dword ptr [esp + 0x1c]
            mov dl, byte ptr [eax + 1]
            xor eax, eax
            test ebp, ebp
            mov byte ptr [esp + 0x1b], dl
            jle L00421d05
            lea esi, [esp + 0x755]
    L00421ce1:
            cmp byte ptr [esi - 1], dl
            jne L00421cf5
            mov dl, byte ptr [esp + 0x4adc]
            cmp byte ptr [esi], dl
            je L00421cff
            mov dl, byte ptr [esp + 0x1b]
    L00421cf5:
            inc eax
            add esi, 2
            cmp eax, ebp
            jl L00421ce1
            jmp L00421d05
    L00421cff:
            mov byte ptr [esp + eax*2 + 0x59], bl
            jmp L00421d39
    L00421d05:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x24]
            inc ebp
            add esi, 2
            mov byte ptr [eax], dl
            mov dl, byte ptr [esp + 0x4adc]
            mov byte ptr [esi - 2], dl
            mov edx, dword ptr [esp + 0x2c]
            add eax, 2
            mov dword ptr [esp + 0x34], ebp
            mov byte ptr [edx], bl
            add edx, 2
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x24], esi
            mov dword ptr [esp + 0x2c], edx
    L00421d39:
            mov bl, byte ptr [esp + 0x14]
            mov eax, dword ptr [ecx + 4]
            inc bl
            mov byte ptr [esp + 0x14], bl
            mov esi, dword ptr [esp + 0x14]
            and esi, 0xff
            cmp esi, eax
            jl L0042188c
    L00421d58:
            mov eax, dword ptr [ecx + 4]
            mov byte ptr [esp + 0x10], 0
            test eax, eax
            mov byte ptr [esp + 0x14], 0
            jle L00421dc9
            mov edi, dword ptr [esp + 0x4ae0]
            xor esi, esi
    L00421d72:
            mov eax, dword ptr [esp + esi*4 + 0x17a0]
            test eax, eax
            je L00421dae
            mov al, byte ptr [esp + 0x14]
            mov dl, byte ptr [esp + 0x10]
            cmp dl, al
            je L00421daa
            mov eax, dword ptr [esp + 0x10]
            lea edx, [esi + esi]
            mov esi, dword ptr [ecx + 0x10]
            and eax, 0xff
            shl eax, 1
            mov bx, word ptr [esi + edx]
            mov word ptr [eax + esi], bx
            mov dx, word ptr [edi + edx]
            mov word ptr [edi + eax], dx
    L00421daa:
            inc byte ptr [esp + 0x10]
    L00421dae:
            mov bl, byte ptr [esp + 0x14]
            mov eax, dword ptr [ecx + 4]
            inc bl
            mov byte ptr [esp + 0x14], bl
            mov esi, dword ptr [esp + 0x14]
            and esi, 0xff
            cmp esi, eax
            jl L00421d72
    L00421dc9:
            xor bl, bl
            test ebp, ebp
            jle L00421e1b
            xor eax, eax
    L00421dd1:
            mov esi, dword ptr [ecx + 0x10]
            lea edx, [eax + eax]
            mov eax, dword ptr [esp + 0x10]
            mov di, word ptr [esp + edx + 0x754]
            mov dx, word ptr [esp + edx + 0x58]
            and eax, 0xff
            shl eax, 1
            mov word ptr [esi + eax], di
            mov esi, dword ptr [esp + 0x4ae0]
            mov word ptr [esi + eax], dx
            mov al, byte ptr [esp + 0x10]
            inc al
            inc bl
            mov byte ptr [esp + 0x14], bl
            mov byte ptr [esp + 0x10], al
            mov eax, dword ptr [esp + 0x14]
            and eax, 0xff
            cmp eax, ebp
            jl L00421dd1
    L00421e1b:
            mov eax, dword ptr [esp + 0x10]
            xor bl, bl
            and eax, 0xff
            mov byte ptr [esp + 0x10], 0
            mov dword ptr [ecx + 4], eax
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            jle L00421edc
            mov edi, dword ptr [esp + 0x4ae0]
            xor esi, esi
    L00421e42:
            test byte ptr [esp + esi*4 + 0xe50], 1
            jne L00421ebf
            cmp byte ptr [esp + 0x10], bl
            je L00421ebb
            mov eax, dword ptr [esp + 0x10]
            shl esi, 4
            mov edx, esi
            mov esi, dword ptr [ecx + 0x14]
            and eax, 0xff
            mov ebp, dword ptr [esi + edx]
            shl eax, 4
            mov dword ptr [eax + esi], ebp
            mov esi, dword ptr [ecx + 0x14]
            mov ebp, dword ptr [esi + edx + 4]
            mov dword ptr [eax + esi + 4], ebp
            mov esi, dword ptr [ecx + 0x14]
            mov ebp, dword ptr [esi + edx + 8]
            mov dword ptr [eax + esi + 8], ebp
            mov esi, dword ptr [ecx + 0x14]
            mov edx, dword ptr [esi + edx + 0xc]
            mov dword ptr [eax + esi + 0xc], edx
            mov eax, dword ptr [ecx + 4]
            xor esi, esi
            test eax, eax
            jle L00421ebb
            mov eax, edi
    L00421e98:
            cmp byte ptr [eax], bl
            jne L00421ea4
            mov dl, byte ptr [esp + 0x10]
            mov byte ptr [eax], dl
            jmp L00421eb0
    L00421ea4:
            cmp byte ptr [eax + 1], bl
            jne L00421eb0
            mov dl, byte ptr [esp + 0x10]
            mov byte ptr [eax + 1], dl
    L00421eb0:
            mov edx, dword ptr [ecx + 4]
            inc esi
            add eax, 2
            cmp esi, edx
            jl L00421e98
    L00421ebb:
            inc byte ptr [esp + 0x10]
    L00421ebf:
            mov eax, dword ptr [ecx + 8]
            inc bl
            mov byte ptr [esp + 0x14], bl
            mov esi, dword ptr [esp + 0x14]
            and esi, 0xff
            cmp esi, eax
            jl L00421e42
            jmp L00421ee3
    L00421edc:
            mov edi, dword ptr [esp + 0x4ae0]
    L00421ee3:
            mov eax, dword ptr [esp + 0x30]
            mov byte ptr [esp + 0x14], 0
            test eax, eax
            jle L00421fa4
            xor edx, edx
    L00421ef6:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [ecx + 0x14]
            shl edx, 4
            and eax, 0xff
            mov ebx, dword ptr [esp + edx + 0x2598]
            shl eax, 4
            mov dword ptr [eax + esi], ebx
            mov esi, dword ptr [ecx + 0x14]
            mov ebx, dword ptr [esp + edx + 0x259c]
            mov dword ptr [eax + esi + 4], ebx
            mov esi, dword ptr [ecx + 0x14]
            mov ebx, dword ptr [esp + edx + 0x25a0]
            mov edx, dword ptr [esp + edx + 0x25a4]
            mov dword ptr [eax + esi + 8], ebx
            mov esi, dword ptr [ecx + 0x14]
            mov dword ptr [eax + esi + 0xc], edx
            mov dl, byte ptr [esp + 0x14]
            mov bl, byte ptr [ecx + 8]
            mov eax, dword ptr [ecx + 4]
            add dl, bl
            xor esi, esi
            test eax, eax
            jle L00421f7a
            mov eax, edi
    L00421f50:
            cmp byte ptr [eax], dl
            jne L00421f5c
            mov bl, byte ptr [esp + 0x10]
            mov byte ptr [eax], bl
            jmp L00421f68
    L00421f5c:
            cmp byte ptr [eax + 1], dl
            jne L00421f68
            mov bl, byte ptr [esp + 0x10]
            mov byte ptr [eax + 1], bl
    L00421f68:
            mov edi, dword ptr [ecx + 4]
            inc esi
            add eax, 2
            cmp esi, edi
            jl L00421f50
            mov edi, dword ptr [esp + 0x4ae0]
    L00421f7a:
            mov al, byte ptr [esp + 0x10]
            mov bl, byte ptr [esp + 0x14]
            inc al
            inc bl
            mov byte ptr [esp + 0x14], bl
            mov byte ptr [esp + 0x10], al
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x30]
            and edx, 0xff
            cmp edx, eax
            jl L00421ef6
    L00421fa4:
            mov eax, dword ptr [esp + 0x10]
            pop edi
            and eax, 0xff
            pop esi
            mov dword ptr [ecx + 8], eax
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 0x4ac8
            ret 8
    L00421fc2:
            mov byte ptr [esp + eax*2 + 0x59], bl
            jmp L00421bb9
            nop
            nop
            nop
            nop
            nop
    }
}
