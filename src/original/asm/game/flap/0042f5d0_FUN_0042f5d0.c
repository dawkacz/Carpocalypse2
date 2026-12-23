/* Original assembly of FUN_0042f5d0. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042f5d0
void C2_NAKED C2_HOOK_FASTCALL FUN_0042f5d0(br_model* pSource_model, br_model** pModel_out1, br_model** pModel_out2, float* pPlane, int pArg5) {
    __asm {
            mov eax, 0x2034
            call _chkstk
            mov dword ptr [esp + 0x30], edx
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov dword ptr [esp + 0x18], ebp
            cmp word ptr [ebp + 0x10], 0x400
            jbe L0042f5fa
            mov ecx, offset gMatchData_0058facc
            call PDFatalError
    L0042f5fa:
            mov cx, word ptr [ebp + 0x12]
            mov ax, word ptr [ebp + 0x10]
            mov edx, dword ptr [ebp + 8]
            mov word ptr [esp + 0x3c], cx
            xor ecx, ecx
            xor esi, esi
            mov dword ptr [gSplit_polyhedron_source_vertices], edx
            mov edx, dword ptr [ebp + 8]
            test ax, ax
            mov dword ptr [esp + 0x2c], eax
            jbe L0042f682
            mov ebp, eax
            lea edi, [esp + 0x44]
            lea ebx, [esp + 0x444]
            and ebp, 0xffff
    L0042f633:
            mov eax, dword ptr [esp + 0x204c]
            fld dword ptr [edx + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [eax + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsub dword ptr [eax + 0xc]
            fld st(0)
            fcomp dword ptr [gCrushZero]
            _emit 0xd9
        _emit 0x1b
            fnstsw ax
            test ah, 0x41
            jne L0042f670
            mov byte ptr [edi], 0
            inc ecx
            jmp L0042f674
    L0042f670:
            mov byte ptr [edi], 1
            inc esi
    L0042f674:
            add ebx, 4
            inc edi
            add edx, 0x28
            dec ebp
            jne L0042f633
            mov ebp, dword ptr [esp + 0x18]
    L0042f682:
            mov eax, offset gSplit_polyhedron_edge_map+0x4
            mov edx, 0x200
    L0042f68c:
            mov word ptr [eax], 0
            add eax, 0xa
            dec edx
            jne L0042f68c
            mov eax, dword ptr [ebp + 0xc]
            xor ebx, ebx
            xor edx, edx
            cmp word ptr [esp + 0x3c], bx
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x14], ebx
            mov dword ptr [esp + 0x1c], ebx
            mov dword ptr [gSplit_polyhedron_source_faces], eax
            jbe L0042f90d
    L0042f6ba:
            mov bx, word ptr [eax + 4]
            mov dx, word ptr [eax]
            mov di, word ptr [eax + 2]
            mov eax, ebx
            and eax, 0xffff
            mov ebp, edi
            and ebp, 0xffff
            mov al, byte ptr [esp + eax + 0x44]
            shl al, 1
            or al, byte ptr [esp + ebp + 0x44]
            mov ebp, edx
            and ebp, 0xffff
            shl al, 1
            or al, byte ptr [esp + ebp + 0x44]
            mov ebp, dword ptr [esp + 0x1c]
            and ebp, 0xffff
            mov byte ptr [esp + ebp + 0x1c44], al
            movsx eax, al
            cmp eax, 7
            ja L0042f8e0
            jmp dword ptr [eax*4 + 0x430104]
            inc dword ptr [esp + 0x10]
            jmp L0042f8e0
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f73d
    L0042f728:
            cmp word ptr [eax], di
            jne L0042f733
            cmp word ptr [eax + 2], dx
            je L0042f752
    L0042f733:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f728
    L0042f73d:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov word ptr [eax], di
            mov word ptr [eax + 2], dx
            mov byte ptr [eax + 8], 1
            inc esi
    L0042f752:
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f77a
    L0042f761:
            cmp word ptr [eax], bx
            jne L0042f770
            cmp word ptr [eax + 2], dx
            je L0042f8d2
    L0042f770:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f761
    L0042f77a:
            mov word ptr [eax], bx
            mov word ptr [eax + 2], dx
            jmp L0042f8c4
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f7aa
    L0042f795:
            cmp word ptr [eax], dx
            jne L0042f7a0
            cmp word ptr [eax + 2], di
            je L0042f7bf
    L0042f7a0:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f795
    L0042f7aa:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov word ptr [eax], dx
            mov word ptr [eax + 2], di
            mov byte ptr [eax + 8], 1
            inc esi
    L0042f7bf:
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f7e7
    L0042f7ce:
            cmp word ptr [eax], bx
            jne L0042f7dd
            cmp word ptr [eax + 2], di
            je L0042f8d2
    L0042f7dd:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f7ce
    L0042f7e7:
            mov word ptr [eax], bx
            mov word ptr [eax + 2], di
            jmp L0042f8c4
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f817
    L0042f802:
            cmp word ptr [eax], bx
            jne L0042f80d
            cmp word ptr [eax + 2], dx
            je L0042f82c
    L0042f80d:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f802
    L0042f817:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov word ptr [eax], bx
            mov word ptr [eax + 2], dx
            mov byte ptr [eax + 8], 1
            inc esi
    L0042f82c:
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f854
    L0042f83b:
            cmp word ptr [eax], bx
            jne L0042f84a
            cmp word ptr [eax + 2], di
            je L004300ee
    L0042f84a:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f83b
    L0042f854:
            mov word ptr [eax], bx
            mov word ptr [eax + 2], di
            jmp L004300e0
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f884
    L0042f86f:
            cmp word ptr [eax], dx
            jne L0042f87a
            cmp word ptr [eax + 2], bx
            je L0042f899
    L0042f87a:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f86f
    L0042f884:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov word ptr [eax], dx
            mov word ptr [eax + 2], bx
            mov byte ptr [eax + 8], 1
            inc esi
    L0042f899:
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0042f8bd
    L0042f8a8:
            cmp word ptr [eax], di
            jne L0042f8b3
            cmp word ptr [eax + 2], bx
            je L0042f8d2
    L0042f8b3:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0042f8a8
    L0042f8bd:
            mov word ptr [eax], di
            mov word ptr [eax + 2], bx
    L0042f8c4:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov byte ptr [eax + 8], 1
            inc esi
    L0042f8d2:
            add dword ptr [esp + 0x10], 2
            mov eax, dword ptr [esp + 0x14]
            inc eax
    L0042f8dc:
            mov dword ptr [esp + 0x14], eax
    L0042f8e0:
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [gSplit_polyhedron_source_faces]
            inc edx
            add eax, 0x28
            cmp dx, word ptr [esp + 0x3c]
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [gSplit_polyhedron_source_faces], eax
            jb L0042f6ba
            mov ebp, dword ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
    L0042f90d:
            and edx, 0xffff
            and ecx, 0xffff
            push edx
            push ecx
            mov ecx, dword ptr [ebp + 4]
            push ecx
            call BrModelAllocate
            mov edi, dword ptr [esp + 0x4c]
            add esp, 0xc
            and ebx, 0xffff
            and esi, 0xffff
            mov dword ptr [edi], eax
            mov edx, dword ptr [ebp + 4]
            push ebx
            push esi
            push edx
            call BrModelAllocate
            mov ecx, dword ptr [esp + 0x2054]
            mov edx, 0x880
            xor ebx, ebx
            add esp, 0xc
            mov dword ptr [ecx], eax
            mov eax, dword ptr [edi]
            or word ptr [eax + 0x20], dx
            mov eax, dword ptr [ecx]
            or word ptr [eax + 0x20], dx
            mov eax, dword ptr [edi]
            xor edi, edi
            cmp word ptr [esp + 0x2c], bx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [gSplit_polyhedron_positive_vertices], edx
            mov eax, dword ptr [ecx]
            mov esi, dword ptr [eax + 8]
            mov dword ptr [gSplit_polyhedron_negative_vertices], esi
            mov eax, dword ptr [ebp + 8]
            jbe L0042fa21
            mov ebp, dword ptr [esp + 0x2c]
            lea ecx, [edx + 8]
            lea edx, [esi + 8]
            lea esi, [esp + 0x44]
            and ebp, 0xffff
            mov dword ptr [esp + 0x1c], esi
            lea esi, [esp + 0x1444]
            mov dword ptr [esp + 0x2c], ebp
    L0042f9ac:
            mov ebp, dword ptr [esp + 0x1c]
            cmp byte ptr [ebp], 0
            mov ebp, dword ptr [eax]
            je L0042f9db
            mov dword ptr [edx - 8], ebp
            mov ebp, dword ptr [eax + 4]
            mov dword ptr [edx - 4], ebp
            mov ebp, dword ptr [eax + 8]
            mov dword ptr [edx], ebp
            mov ebp, dword ptr [eax + 0xc]
            mov dword ptr [edx + 4], ebp
            mov ebp, dword ptr [eax + 0x10]
            mov word ptr [esi], bx
            mov dword ptr [edx + 8], ebp
            inc ebx
            add edx, 0x28
            jmp L0042f9fc
    L0042f9db:
            mov dword ptr [ecx - 8], ebp
            mov ebp, dword ptr [eax + 4]
            mov dword ptr [ecx - 4], ebp
            mov ebp, dword ptr [eax + 8]
            mov dword ptr [ecx], ebp
            mov ebp, dword ptr [eax + 0xc]
            mov dword ptr [ecx + 4], ebp
            mov ebp, dword ptr [eax + 0x10]
            mov word ptr [esi], di
            mov dword ptr [ecx + 8], ebp
            inc edi
            add ecx, 0x28
    L0042f9fc:
            mov ebp, dword ptr [esp + 0x1c]
            add esi, 2
            inc ebp
            add eax, 0x28
            mov dword ptr [esp + 0x1c], ebp
            mov ebp, dword ptr [esp + 0x2c]
            dec ebp
            mov dword ptr [esp + 0x2c], ebp
            jne L0042f9ac
            mov ecx, dword ptr [esp + 0x2048]
            mov ebp, dword ptr [esp + 0x18]
    L0042fa21:
            mov edx, dword ptr [esp + 0x40]
            mov ecx, dword ptr [ecx]
            mov eax, dword ptr [edx]
            mov edx, dword ptr [ebp + 0xc]
            mov esi, dword ptr [ecx + 0xc]
            mov edi, dword ptr [eax + 0xc]
            mov eax, dword ptr [esp + 0x3c]
            test ax, ax
            mov dword ptr [gSplit_polyhedron_source_faces], edx
            jbe L0042ffa6
            lea ecx, [esp + 0x1c44]
            and eax, 0xffff
            mov dword ptr [esp + 0x3c], ecx
            mov dword ptr [esp + 0x2c], eax
            jmp L0042fa61
    L0042fa5b:
            mov edx, dword ptr [gSplit_polyhedron_source_faces]
    L0042fa61:
            mov ax, word ptr [edx]
            mov cx, word ptr [edx + 2]
            mov dx, word ptr [edx + 4]
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], edx
            and edx, 0xffff
            and eax, 0xffff
            mov dword ptr [esp + 0x10], ecx
            mov bx, word ptr [esp + edx*2 + 0x1444]
            mov edx, dword ptr [esp + 0x3c]
            mov bp, word ptr [esp + eax*2 + 0x1444]
            and ecx, 0xffff
            movsx eax, byte ptr [edx]
            mov cx, word ptr [esp + ecx*2 + 0x1444]
            cmp eax, 7
            mov dword ptr [esp + 0x1c], ecx
            ja L0042ff7f
            jmp dword ptr [eax*4 + 0x430124]
            mov eax, edi
            add edi, 0x28
            jmp L0042ff5a
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x38]
            push eax
            lea edx, [esp + 0x28]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_00430150
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0x34]
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_00430150
            mov eax, esi
            add esi, 0x28
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x38]
            mov word ptr [eax], bp
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x24]
            mov dx, word ptr [esp + 0x1c]
            mov eax, edi
            add edi, 0x28
            mov word ptr [eax], dx
            mov word ptr [eax + 2], bx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x30]
            mov eax, edi
            add edi, 0x28
            mov word ptr [eax], bx
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            jmp L0042ff65
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x24]
            push eax
            lea edx, [esp + 0x3c]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esp + 0x1c]
            call FUN_00430150
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x28]
            push eax
            lea edx, [esp + 0x24]
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x1c]
            call FUN_00430150
            mov eax, edi
            add edi, 0x28
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x38]
            mov word ptr [eax], bp
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov eax, dword ptr [esp + 0x28]
            mov dx, word ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], eax
            mov eax, esi
            add esi, 0x28
            mov word ptr [eax], dx
            mov dx, word ptr [esp + 0x18]
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x20]
            mov eax, edi
            add edi, 0x28
            mov word ptr [eax], bx
            mov word ptr [eax + 2], bp
            mov word ptr [eax + 4], cx
            jmp L0042ff65
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0x34]
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_00430150
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x28]
            push eax
            lea edx, [esp + 0x24]
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x1c]
            call FUN_00430150
            mov eax, esi
            add esi, 0x28
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x28]
            mov word ptr [eax], bp
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x28]
            mov dx, word ptr [esp + 0x1c]
            mov eax, esi
            add esi, 0x28
            mov word ptr [eax], dx
            mov word ptr [eax + 2], cx
            mov word ptr [eax + 4], bp
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x30]
            mov eax, edi
            add edi, 0x28
            mov word ptr [eax], bx
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            jmp L0042ff65
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x30]
            push eax
            lea edx, [esp + 0x38]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esp + 0x20]
            call FUN_00430150
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x20]
            push eax
            lea edx, [esp + 0x2c]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x20]
            call FUN_00430150
            mov eax, edi
            add edi, 0x28
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x28]
            mov word ptr [eax], bp
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x28]
            mov dx, word ptr [esp + 0x1c]
            mov eax, edi
            add edi, 0x28
            mov word ptr [eax], dx
            mov word ptr [eax + 2], cx
            mov word ptr [eax + 4], bp
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x30]
            mov eax, esi
            add esi, 0x28
            mov word ptr [eax], bx
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            jmp L0042ff65
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x38]
            push eax
            lea edx, [esp + 0x28]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_00430150
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x20]
            push eax
            lea edx, [esp + 0x2c]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x20]
            call FUN_00430150
            mov eax, esi
            add esi, 0x28
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x38]
            mov word ptr [eax], bp
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov eax, dword ptr [esp + 0x28]
            mov dx, word ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], eax
            mov eax, edi
            add edi, 0x28
            mov word ptr [eax], dx
            mov dx, word ptr [esp + 0x18]
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x20]
            mov eax, esi
            add esi, 0x28
            mov word ptr [eax], bx
            mov word ptr [eax + 2], bp
            mov word ptr [eax + 4], cx
            jmp L0042ff65
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x24]
            push eax
            lea edx, [esp + 0x3c]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esp + 0x1c]
            call FUN_00430150
            lea eax, [esp + 0x444]
            lea ecx, [esp + 0x30]
            push eax
            lea edx, [esp + 0x38]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esp + 0x20]
            call FUN_00430150
            mov eax, edi
            add edi, 0x28
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x38]
            mov word ptr [eax], bp
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x24]
            mov dx, word ptr [esp + 0x1c]
            mov eax, esi
            add esi, 0x28
            mov word ptr [eax], dx
            mov word ptr [eax + 2], bx
            mov word ptr [eax + 4], cx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x30]
            mov eax, esi
            add esi, 0x28
            mov word ptr [eax], bx
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], cx
            jmp L0042ff65
            mov eax, esi
            add esi, 0x28
    L0042ff5a:
            mov word ptr [eax], bp
            mov word ptr [eax + 2], cx
            mov word ptr [eax + 4], bx
    L0042ff65:
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov dx, word ptr [ecx + 6]
            mov word ptr [eax + 6], dx
    L0042ff7f:
            mov edx, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [gSplit_polyhedron_source_faces]
            mov eax, dword ptr [esp + 0x2c]
            inc edx
            add ecx, 0x28
            dec eax
            mov dword ptr [esp + 0x3c], edx
            mov dword ptr [gSplit_polyhedron_source_faces], ecx
            mov dword ptr [esp + 0x2c], eax
            jne L0042fa5b
    L0042ffa6:
            mov esi, dword ptr [esp + 0x40]
            mov edx, 1
            mov ecx, esi
            call WhitenVertexRGB
            mov eax, dword ptr [esi]
            push eax
            call BrModelAdd
            mov eax, dword ptr [esp + 0x2054]
            add esp, 4
            test eax, eax
            je L0042ffeb
            mov ecx, dword ptr [esp + 0x2048]
            mov edx, dword ptr [ecx]
            push edx
            call BrModelFree
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2034
            ret 0xc
    L0042ffeb:
            mov esi, dword ptr [esp + 0x2048]
            mov edx, 1
            mov ecx, esi
            call WhitenVertexRGB
            mov eax, dword ptr [esi]
            push eax
            call BrModelAdd
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2034
            ret 0xc
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L0043003a
    L00430025:
            cmp word ptr [eax], di
            jne L00430030
            cmp word ptr [eax + 2], dx
            je L0043004f
    L00430030:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L00430025
    L0043003a:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov word ptr [eax], di
            mov word ptr [eax + 2], dx
            mov byte ptr [eax + 8], 1
            inc esi
    L0043004f:
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L00430077
    L0043005e:
            cmp word ptr [eax], di
            jne L0043006d
            cmp word ptr [eax + 2], bx
            je L004300ee
    L0043006d:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0043005e
    L00430077:
            mov word ptr [eax], di
            jmp L004300dc
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L004300a0
    L0043008b:
            cmp word ptr [eax], dx
            jne L00430096
            cmp word ptr [eax + 2], di
            je L004300b5
    L00430096:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L0043008b
    L004300a0:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov word ptr [eax], dx
            mov word ptr [eax + 2], di
            mov byte ptr [eax + 8], 1
            inc esi
    L004300b5:
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            mov eax, offset gSplit_polyhedron_edge_map
            je L004300d9
    L004300c4:
            cmp word ptr [eax], dx
            jne L004300cf
            cmp word ptr [eax + 2], bx
            je L004300ee
    L004300cf:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L004300c4
    L004300d9:
            mov word ptr [eax], dx
    L004300dc:
            mov word ptr [eax + 2], bx
    L004300e0:
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], si
            inc ecx
            mov byte ptr [eax + 8], 1
            inc esi
    L004300ee:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            inc edx
            add eax, 2
            mov dword ptr [esp + 0x10], edx
            jmp L0042f8dc
            nop
            _emit 0x10
            _emit 0xf7
            _emit 0x42
            _emit 0x00
            _emit 0x19
            _emit 0xf7
            _emit 0x42
            _emit 0x00
            _emit 0x86
            _emit 0xf7
            _emit 0x42
            _emit 0x00
            _emit 0xf3
            _emit 0xf7
            _emit 0x42
            _emit 0x00
            _emit 0x60
            _emit 0xf8
            _emit 0x42
            _emit 0x00
            _emit 0x16
            _emit 0x00
            _emit 0x43
            _emit 0x00
            _emit 0x7c
            _emit 0x00
            _emit 0x43
            _emit 0x00
            _emit 0xd7
            _emit 0xf8
            _emit 0x42
            _emit 0x00
            _emit 0xbc
            _emit 0xfa
            _emit 0x42
            _emit 0x00
            _emit 0xc6
            _emit 0xfa
            _emit 0x42
            _emit 0x00
            _emit 0x86
            _emit 0xfb
            _emit 0x42
            _emit 0x00
            _emit 0x4f
            _emit 0xfc
            _emit 0x42
            _emit 0x00
            _emit 0x0f
            _emit 0xfd
            _emit 0x42
            _emit 0x00
            _emit 0xcf
            _emit 0xfd
            _emit 0x42
            _emit 0x00
            _emit 0x98
            _emit 0xfe
            _emit 0x42
            _emit 0x00
            _emit 0x55
            _emit 0xff
            _emit 0x42
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
