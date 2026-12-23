/* Original assembly of CreateSmashedGlassFragments. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ec370
void C2_HOOK_FASTCALL CreateSmashedGlassFragments(tU32 pSeed, br_vector3* pDirection,
        br_actor* pSource_actor, tU32 pTime, int pFace_count, const tU16* pSource_faces,
        int pVertex_count, const tU16* pSource_vertices, br_material* pOwner, tU32 pFlags,
        float pLongest_edge_squared, tSmashable_initial_speed_spec* pInitial_speed,
C2_NAKED         const int* pLifetime_range, tU32 pFragment_owner, br_matrix34* pSource_transform) {
    __asm {
            mov eax, 0x3ed8
            call _chkstk
            mov dword ptr [esp + 0x50], edx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x3eec]
            push edi
            test esi, esi
            mov edi, ecx
            je L004ecc2e
            mov eax, dword ptr [esp + 0x3ef4]
            test eax, eax
            je L004ecc2e
            mov ebp, dword ptr [esp + 0x3ef8]
            test ebp, ebp
            je L004ecc2e
            mov eax, dword ptr [esp + 0x3efc]
            test eax, eax
            je L004ecc2e
            push ebx
            call rand
            push edi
            mov dword ptr [esp + 0x68], eax
            call srand
            add esp, 4
            mov ecx, 0x7d0
            xor eax, eax
            lea edi, [esp + 0x68]
            test ebp, ebp
            rep stosd
            jle L004ec42e
            mov eax, dword ptr [esp + 0x3eec]
            mov edx, dword ptr [esp + 0x3f00]
            lea ebx, [esp + 0x68]
            mov ecx, dword ptr [eax + 0x18]
            mov dword ptr [esp + 0x1c], ecx
    L004ec3fc:
            mov ecx, dword ptr [esp + 0x1c]
            xor eax, eax
            mov ax, word ptr [edx]
            mov edi, ebx
            mov ecx, dword ptr [ecx + 8]
            add edx, 2
            lea eax, [eax + eax*4]
            add ebx, 0x28
            dec ebp
            lea esi, [ecx + eax*8]
            mov ecx, 0xa
            rep movsd
            jne L004ec3fc
            mov esi, dword ptr [esp + 0x3ef4]
            mov ebp, dword ptr [esp + 0x3efc]
    L004ec42e:
            mov ecx, 0x7d0
            xor eax, eax
            lea edi, [esp + 0x1fa8]
            mov ebx, ebp
            rep stosd
            mov ecx, dword ptr [esp + 0x3ef8]
            mov dword ptr [esp + 0x34], ebx
            test esi, esi
            jle L004ec487
            lea eax, [esp + 0x1fb8]
            mov edx, esi
    L004ec458:
            mov esi, ecx
            lea edi, [eax - 0x10]
            add eax, 0x28
            add ecx, 6
            mov ebp, dword ptr [esi]
            dec edx
            mov dword ptr [edi], ebp
            mov si, word ptr [esi + 4]
            mov word ptr [edi + 4], si
            mov esi, dword ptr [esp + 0x3f04]
            mov dword ptr [eax - 0x30], esi
            mov byte ptr [eax - 0x28], 0
            jne L004ec458
            mov esi, dword ptr [esp + 0x3ef4]
    L004ec487:
            mov eax, esi
            lea edx, [esp + 0x1fa8]
            test esi, esi
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x30], 0
            mov dword ptr [esp + 0x50], edx
            jle L004ec833
    L004ec4a8:
            cmp eax, 0xc7
            jge L004ec833
            cmp ebx, 0xc7
            jge L004ec833
            lea ecx, [eax + eax*4]
            mov dword ptr [esp + 0x1c], 0
            lea edx, [esp + ecx*8 + 0x1fa8]
            lea ecx, [ebx + ebx*4]
            mov dword ptr [esp + 0x4c], edx
            lea edi, [esp + ecx*8 + 0x68]
            jmp L004ec4ea
    L004ec4de:
            mov edi, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x20]
    L004ec4ea:
            cmp eax, 0xc7
            jge L004ec817
            cmp ebx, 0xc7
            jge L004ec817
            mov ecx, dword ptr [esp + 0x50]
            lea edx, [esp + 0x38]
            mov esi, 3
    L004ec50e:
            xor eax, eax
            add edx, 4
            mov ax, word ptr [ecx]
            add ecx, 2
            dec esi
            lea eax, [eax + eax*4]
            lea eax, [esp + eax*8 + 0x68]
            mov dword ptr [edx - 4], eax
            jne L004ec50e
            mov eax, dword ptr [esp + 0x38]
            mov ecx, dword ptr [esp + 0x3c]
            mov edx, dword ptr [esp + 0x40]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x21
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [eax + 4]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [eax + 8]
            fxch st(5)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [edx + 4]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(3)
            fsub dword ptr [edx + 4]
            fxch st(5)
            fsub dword ptr [edx + 8]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(4)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x3f0c]
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x22
            fnstsw ax
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fsub dword ptr [ecx + 4]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [edx + 8]
            fsub dword ptr [ecx + 8]
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x21
            fxch st(1)
            faddp st(3), st(0)
            test ah, 1
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            je L004ec62f
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x3f0c]
            fnstsw ax
            test ah, 1
            je L004ec62f
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x3f0c]
            fnstsw ax
            test ah, 1
            je L004ec62f
            xor ecx, ecx
            call PercentageChance
            test eax, eax
            je L004ec813
    L004ec62f:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L004ec665
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            je L004ec665
            mov edx, 1
            xor ecx, ecx
            call IRandomBetween
            lea ecx, [eax + eax*2]
            lea esi, [ecx*4 + gSplit_triangle_vertex_orders+0x30]
            jmp L004ec6b1
    L004ec665:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L004ec69b
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004ec69b
            mov edx, 1
            xor ecx, ecx
            call IRandomBetween
            lea edx, [eax + eax*2]
            lea esi, [edx*4 + gSplit_triangle_vertex_orders]
            jmp L004ec6b1
    L004ec69b:
            mov edx, 1
            xor ecx, ecx
            call IRandomBetween
            lea eax, [eax + eax*2]
            lea esi, [eax*4 + gSplit_triangle_vertex_orders+0x18]
    L004ec6b1:
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [esi]
            mov ebp, edi
            add edi, 0x28
            inc ebx
            mov dword ptr [esp + 0x48], edi
            inc ebx
            add edi, 0x28
            push 0x3f4ccccd
            mov dword ptr [esp + 0x48], ebp
            mov dword ptr [esp + 0x38], ebx
            mov ebx, dword ptr [esp + ecx*4 + 0x3c]
            mov dword ptr [esp + 0x14], edi
            mov edi, dword ptr [esp + edx*4 + 0x3c]
            push 0x3e4ccccd
            call FRandomBetween
            mov ecx, ebx
            mov edx, ebp
            sub ecx, edi
            mov eax, edi
            sub edx, edi
            mov ebx, 3
    L004ec6f6:
            fld dword ptr [ecx + eax]
            _emit 0xd8
        _emit 0x20
            add eax, 4
            dec ebx
            fmul st(0), st(1)
            fadd dword ptr [eax - 4]
            fstp dword ptr [edx + eax - 4]
            jne L004ec6f6
            lea eax, [edi + 0xc]
            mov edi, 2
    L004ec712:
            fld dword ptr [eax + ecx]
            _emit 0xd8
        _emit 0x20
            add eax, 4
            dec edi
            fmul st(0), st(1)
            fadd dword ptr [eax - 4]
            fstp dword ptr [eax + edx - 4]
            jne L004ec712
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi]
            push 0x3f4ccccd
            push 0x3e4ccccd
            mov ebx, dword ptr [esp + eax*4 + 0x40]
            mov edi, dword ptr [esp + ecx*4 + 0x40]
            fstp st(0)
            call FRandomBetween
            mov ecx, ebx
            mov eax, edi
            mov edx, dword ptr [esp + 0x48]
            sub ecx, edi
            sub edx, edi
            mov ebx, 3
    L004ec755:
            fld dword ptr [ecx + eax]
            _emit 0xd8
        _emit 0x20
            add eax, 4
            dec ebx
            fmul st(0), st(1)
            fadd dword ptr [eax - 4]
            fstp dword ptr [edx + eax - 4]
            jne L004ec755
            lea eax, [edi + 0xc]
            mov edi, 2
    L004ec771:
            fld dword ptr [eax + ecx]
            _emit 0xd8
        _emit 0x20
            add eax, 4
            dec edi
            fmul st(0), st(1)
            fadd dword ptr [eax - 4]
            fstp dword ptr [eax + edx - 4]
            jne L004ec771
            mov edx, dword ptr [esp + 0x4c]
            mov ebp, dword ptr [esp + 0x3f04]
            mov ebx, dword ptr [esp + 0x50]
            mov eax, edx
            mov edi, dword ptr [esp + 0x20]
            add edx, 0x28
            mov ecx, edx
            add edx, 0x28
            mov dword ptr [esp + 0x4c], edx
            mov dword ptr [eax + 8], ebp
            mov byte ptr [eax + 0x10], 0
            mov edx, dword ptr [esi + 4]
            inc edi
            mov dx, word ptr [ebx + edx*2]
            inc edi
            mov word ptr [eax], dx
            mov edx, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x20], edi
            lea edi, [edx - 2]
            dec edx
            mov word ptr [eax + 2], di
            mov word ptr [eax + 4], dx
            mov dword ptr [ecx + 8], ebp
            mov byte ptr [ecx + 0x10], 0
            mov eax, dword ptr [esi + 4]
            fstp st(0)
            mov ax, word ptr [ebx + eax*2]
            mov word ptr [ecx], ax
            mov eax, dword ptr [esi + 8]
            mov ax, word ptr [ebx + eax*2]
            mov word ptr [ecx + 4], dx
            mov word ptr [ecx + 2], ax
            mov ecx, dword ptr [esi + 4]
            mov word ptr [ebx + ecx*2], di
            mov eax, dword ptr [esi + 8]
            mov word ptr [ebx + eax*2], dx
            mov eax, dword ptr [esp + 0x1c]
            inc eax
            cmp eax, 4
            mov dword ptr [esp + 0x1c], eax
            jl L004ec4de
            mov ebx, dword ptr [esp + 0x34]
    L004ec813:
            mov eax, dword ptr [esp + 0x20]
    L004ec817:
            mov ecx, dword ptr [esp + 0x30]
            mov esi, dword ptr [esp + 0x50]
            inc ecx
            add esi, 0x28
            cmp ecx, eax
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x50], esi
            jl L004ec4a8
    L004ec833:
            test ebx, ebx
            mov dword ptr [esp + 0x38], 0
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
            lea esi, [esp + 0x68]
            jle L004ec8c7
            mov edi, dword ptr [esp + 0x3f08]
            mov ebp, ebx
            mov ebx, dword ptr [esp + 0x3f1c]
            and edi, 1
    L004ec866:
            push ebx
            lea ecx, [esp + 0x58]
            push esi
            push ecx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x64]
            mov edx, esi
            add esp, 0xc
            test edi, edi
            mov dword ptr [edx], eax
            mov eax, dword ptr [esp + 0x5c]
            mov dword ptr [edx + 4], ecx
            mov dword ptr [edx + 8], eax
            je L004ec8bd
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0x54]
            fxch st(1)
            fadd dword ptr [esp + 0x58]
            fxch st(2)
            fadd dword ptr [esp + 0x5c]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
    L004ec8bd:
            add esi, 0x28
            dec ebp
            jne L004ec866
            mov eax, dword ptr [esp + 0x20]
    L004ec8c7:
            fild dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(1)
            test eax, eax
            mov dword ptr [esp + 0x30], 0
            fdiv st(0), st(3)
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            jle L004ecc20
            lea ebx, [esp + 0x1faa]
    L004ec90c:
            mov edx, dword ptr [esp + 0x3f18]
            push 3
            xor ecx, ecx
            call FindShrapnelFragment
            mov esi, eax
            test esi, esi
            je L004ecc20
            mov ecx, dword ptr [esi]
            xor eax, eax
            mov ax, word ptr [ebx - 2]
            mov edx, dword ptr [ecx + 0x18]
            lea eax, [eax + eax*4]
            mov ecx, dword ptr [edx + 8]
            shl eax, 3
            mov edx, dword ptr [esp + eax + 0x68]
            mov dword ptr [ecx], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x6c]
            mov dword ptr [ecx + 4], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x70]
            mov dword ptr [ecx + 8], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x01
            mov dword ptr [esp + 0x28], edx
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x2c], edx
            mov edx, dword ptr [esp + eax + 0x74]
            mov dword ptr [ecx + 0xc], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x78]
            mov dword ptr [ecx + 0x10], edx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x18]
            mov eax, dword ptr [ebx + 6]
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [esi]
            xor eax, eax
            mov ax, word ptr [ebx]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov edx, dword ptr [esp + eax + 0x68]
            mov dword ptr [ecx + 0x28], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x6c]
            mov dword ptr [ecx + 0x2c], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x70]
            mov dword ptr [ecx + 0x30], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x74]
            fadd dword ptr [ecx + 0x28]
            fld dword ptr [ecx + 0x2c]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ecx + 0x30]
            mov dword ptr [ecx + 0x34], edx
            mov ecx, dword ptr [esi]
            fadd dword ptr [esp + 0x2c]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x78]
            fstp dword ptr [esp + 0x2c]
            xor eax, eax
            mov dword ptr [ecx + 0x38], edx
            mov ax, word ptr [ebx + 2]
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x68]
            mov dword ptr [ecx + 0x50], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x6c]
            mov dword ptr [ecx + 0x54], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x70]
            mov dword ptr [ecx + 0x58], edx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x74]
            fadd dword ptr [ecx + 0x50]
            fld dword ptr [ecx + 0x54]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ecx + 0x58]
            mov dword ptr [ecx + 0x5c], edx
            mov ecx, dword ptr [esi]
            fadd dword ptr [esp + 0x2c]
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + eax + 0x78]
            fstp dword ptr [esp + 0x2c]
            mov dword ptr [ecx + 0x60], edx
            mov eax, dword ptr [esi]
            xor ecx, ecx
            xor edx, edx
            mov eax, dword ptr [eax + 0x18]
            mov cx, word ptr [eax + 0x10]
            mov dword ptr [esp + 0x4c], ecx
            fild dword ptr [esp + 0x4c]
            test ecx, ecx
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x2c]
            jle L004ecb04
            xor ecx, ecx
    L004ecab8:
            mov eax, dword ptr [eax + 8]
            xor edi, edi
            add eax, ecx
            inc edx
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esi]
            mov eax, dword ptr [eax + 0x18]
            mov eax, dword ptr [eax + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [esp + 0x28]
            lea eax, [eax + ecx + 4]
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esi]
            mov eax, dword ptr [eax + 0x18]
            mov eax, dword ptr [eax + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [esp + 0x2c]
            lea eax, [eax + ecx + 8]
            add ecx, 0x28
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esi]
            mov eax, dword ptr [eax + 0x18]
            mov di, word ptr [eax + 0x10]
            cmp edx, edi
            jl L004ecab8
    L004ecb04:
            mov ecx, dword ptr [esi]
            add ecx, 0x2c
            push ecx
            call BrMatrix34Identity
            mov ebp, dword ptr [esp + 0x3f0c]
            add esp, 4
            and ebp, 1
            xor edi, edi
    L004ecb1e:
            test ebp, ebp
            je L004ecb38
            push 0x3d23d70a
            call FRandomPosNeg
            fadd dword ptr [esp + edi + 0x38]
            mov edx, dword ptr [esi]
            fstp dword ptr [edx + edi + 0x50]
            jmp L004ecb4c
    L004ecb38:
            push 0x3c75c28f
            call FRandomPosNeg
            fadd dword ptr [esp + edi + 0x24]
            mov eax, dword ptr [esi]
            fstp dword ptr [eax + edi + 0x50]
    L004ecb4c:
            add edi, 4
            cmp edi, 0xc
            jl L004ecb1e
            mov ecx, dword ptr [esi]
            push 0x15
            mov edx, dword ptr [ecx + 0x18]
            push edx
            call BrModelUpdate
            mov eax, dword ptr [esi]
            add esp, 8
            fld dword ptr [gFloat_0058aec0]
            mov ecx, dword ptr [eax + 0x18]
            mov edx, 3
            lea eax, [ecx + 0x34]
    L004ecb77:
            fld dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x20
            add eax, 4
            dec edx
            faddp st(1), st(0)
            jne L004ecb77
            fcom qword ptr [gDOUBLE_0058aef8]
            fnstsw ax
            test ah, 1
            je L004ecba3
            fsubr qword ptr [gMatchDouble_0058af00]
            fmul qword ptr [gMatchDouble_0058af08]
            fstp dword ptr [esp + 0x1c]
            jmp L004ecbad
    L004ecba3:
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0x3f000000
    L004ecbad:
            mov ecx, dword ptr [ecx + 0x4c]
            push 0
            push 0
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [edx + 4]
            lea edx, [esi + 0x28]
            add eax, 0xc
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x3f20]
            lea eax, [esi + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x74]
            push eax
            call ApplyInitialMovement
            mov edi, dword ptr [esp + 0x3ef0]
            mov eax, dword ptr [esp + 0x3f14]
            mov dword ptr [esi + 0xc], edi
            mov dword ptr [esi + 0x14], edi
            mov edx, dword ptr [eax + 4]
            mov ecx, edi
            add ecx, edx
            mov dword ptr [esi + 8], ecx
            mov edx, dword ptr [eax + 4]
            mov ecx, dword ptr [eax]
            call IRandomBetween
            mov ecx, dword ptr [esp + 0x20]
            add eax, edi
            mov dword ptr [esi + 0x10], eax
            mov eax, dword ptr [esp + 0x30]
            inc eax
            add ebx, 0x28
            cmp eax, ecx
            mov dword ptr [esp + 0x30], eax
            jl L004ec90c
    L004ecc20:
            mov edx, dword ptr [esp + 0x64]
            push edx
            call srand
            add esp, 4
            pop ebx
    L004ecc2e:
            pop edi
            pop esi
            pop ebp
            add esp, 0x3ed8
            ret 0x34
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
