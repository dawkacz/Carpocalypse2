/* Original assembly of ProcessTetrahedronPolyhedronCollisionShape. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004211f0
tPhysicsError C2_NAKED C2_HOOK_FASTCALL ProcessTetrahedronPolyhedronCollisionShape(tCollision_shape_polyhedron_data* pPolyhedron, tPolyhedron_edge_indexes* pEdges) {
    __asm {
            sub esp, 0x30
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ebx, edx
            push edi
            mov ecx, dword ptr [esi + 0xc]
            xor edi, edi
            lea eax, [ecx + 0x18]
            lea edx, [ecx + 0xc]
            push eax
            call Collinear
            test eax, eax
            je L0042123f
            mov ebp, 0xc
    L00421215:
            mov ecx, dword ptr [esi]
            inc edi
            sub ecx, 3
            add ebp, 0xc
            cmp edi, ecx
            je L0042177f
            mov eax, dword ptr [esi + 0xc]
            lea edx, [ebp + eax + 0xc]
            lea ecx, [ebp + eax - 0xc]
            push edx
            lea edx, [ebp + eax]
            call Collinear
            test eax, eax
            jne L00421215
    L0042123f:
            xor ebp, ebp
            cmp edi, ebp
            je L004212ad
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [edi + edi*2]
            shl eax, 2
            mov edx, dword ptr [eax + ecx]
            mov dword ptr [ecx], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 4]
            mov dword ptr [ecx + 4], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 8]
            mov dword ptr [ecx + 8], edx
            mov ecx, dword ptr [esi + 0xc]
            lea edx, [edi + 1]
            lea edx, [edx + edx*2]
            mov edx, dword ptr [ecx + edx*4]
            mov dword ptr [ecx + 0xc], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 0x10]
            mov dword ptr [ecx + 0x10], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 0x14]
            mov dword ptr [ecx + 0x14], edx
            mov ecx, dword ptr [esi + 0xc]
            lea edx, [edi + 2]
            lea edx, [edx + edx*2]
            mov edx, dword ptr [ecx + edx*4]
            mov dword ptr [ecx + 0x18], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 0x1c]
            mov dword ptr [ecx + 0x1c], edx
            mov ecx, dword ptr [esi + 0xc]
            mov eax, dword ptr [eax + ecx + 0x20]
            mov dword ptr [ecx + 0x20], eax
    L004212ad:
            mov ecx, dword ptr [esi + 0x10]
            mov byte ptr [ecx], 0
            mov edx, dword ptr [esi + 0x10]
            mov byte ptr [edx + 1], 1
            mov eax, dword ptr [esi + 0x10]
            mov byte ptr [eax + 2], 1
            mov ecx, dword ptr [esi + 0x10]
            mov al, 2
            mov byte ptr [ecx + 3], al
            mov edx, dword ptr [esi + 0x10]
            mov byte ptr [edx + 4], 0
            mov ecx, dword ptr [esi + 0x10]
            mov byte ptr [ecx + 5], al
            mov eax, dword ptr [esi + 0xc]
            mov edx, dword ptr [esi + 0x14]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            fxch st(3)
            fsub dword ptr [eax + 0x10]
            fxch st(2)
            fsub dword ptr [eax + 0x14]
            fxch st(1)
            fsub dword ptr [eax + 4]
            fxch st(3)
            fsub dword ptr [eax + 8]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x20
            fstp dword ptr [esp + 0x28]
            fsub dword ptr [eax + 0xc]
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x3c]
            fld st(2)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fld st(4)
            fxch st(4)
            fsubp st(6), st(0)
            fxch st(5)
            _emit 0xd9
        _emit 0x1a
            mov eax, dword ptr [esi + 0x14]
            fxch st(4)
            fsubp st(4), st(0)
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            fstp dword ptr [eax + 4]
            fmul dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esi + 0x14]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 8]
            mov ecx, dword ptr [esi + 0x14]
            fstp st(0)
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589940]
            fnstsw ax
            test ah, 0x41
            jne L004213d3
            fdivr qword ptr [gMatchDouble_00589948]
            _emit 0xd9
        _emit 0x01
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x19
            mov eax, dword ptr [esi + 0x14]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov eax, dword ptr [esi + 0x14]
            fld dword ptr [eax + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            fstp st(0)
            jmp L004213e7
    L004213d3:
            mov dword ptr [ecx], 0x3f800000
            mov edx, dword ptr [esi + 0x14]
            fstp st(0)
            mov dword ptr [edx + 4], ebp
            mov eax, dword ptr [esi + 0x14]
            mov dword ptr [eax + 8], ebp
    L004213e7:
            mov ecx, dword ptr [esi + 0xc]
            mov eax, dword ptr [esi + 0x14]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x09
            xor ecx, ecx
            faddp st(1), st(0)
            fchs
            fstp dword ptr [eax + 0xc]
            mov byte ptr [ebx + 4], cl
            mov byte ptr [ebx + 2], cl
            mov byte ptr [ebx], cl
            mov ebp, dword ptr [esi]
            test ebp, ebp
            jle L00421456
            mov edi, dword ptr [esi + 0x14]
            mov edx, dword ptr [esi + 0xc]
    L00421422:
            fld dword ptr [edx + 8]
            fld dword ptr [edi + 8]
            fld dword ptr [edx + 4]
            fld dword ptr [edi + 4]
            _emit 0xd9
        _emit 0x02
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x0f
            faddp st(1), st(0)
            fadd dword ptr [edi + 0xc]
            fabs
            _emit 0xd8
        _emit 0x1d
        _emit 0x58
        _emit 0x99
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L00421456
            inc ecx
            add edx, 0xc
            cmp ecx, ebp
            jl L00421422
    L00421456:
            cmp ecx, ebp
            jne L00421467
            mov eax, 7
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00421467:
            mov edx, dword ptr [esi + 0xc]
            lea eax, [ecx + ecx*2]
            shl eax, 2
            mov ecx, dword ptr [eax + edx]
            mov dword ptr [edx + 0x24], ecx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 4]
            mov dword ptr [ecx + 0x28], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 8]
            mov dword ptr [ecx + 0x2c], edx
            mov edx, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0x14]
            add eax, edx
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(3)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 8]
            faddp st(1), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            faddp st(1), st(0)
            fadd dword ptr [ecx + 0xc]
            _emit 0xd8
        _emit 0x1d
        _emit 0x58
        _emit 0x99
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L004214da
            _emit 0xd9
        _emit 0x01
            fchs
            _emit 0xd9
        _emit 0x19
            fld dword ptr [ecx + 4]
            fchs
            fstp dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fchs
            fstp dword ptr [ecx + 8]
            fld dword ptr [ecx + 0xc]
            fchs
            fstp dword ptr [ecx + 0xc]
    L004214da:
            mov ecx, 0xfffffffa
            xor edi, edi
            mov eax, 1
            lea ebp, [ebx + 6]
            sub ecx, ebx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x18], edi
            mov dword ptr [esp + 0x14], 6
            mov dword ptr [esp + 0x20], ebp
            mov dword ptr [esp + 0x24], ecx
    L00421503:
            mov cl, al
            mov ebx, 3
            cdq
            idiv ebx
            mov ebx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esi + 0x10]
            dec cl
            add ebx, ebp
            mov ebp, dword ptr [esp + 0x14]
            mov byte ptr [esp + 0x13], cl
            mov byte ptr [ebp + eax], cl
            mov ecx, dword ptr [esi + 0x10]
            mov byte ptr [ebx + ecx + 7], 3
            mov eax, dword ptr [esi + 0xc]
            mov ebx, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esi + 0x14]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x28]
            fsub dword ptr [ebx + eax + 4]
            fxch st(1)
            fsub dword ptr [ebx + eax + 8]
            fld dword ptr [eax + 0x24]
            fsub dword ptr [ebx + eax]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x28]
            lea edx, [edx + edx*2]
            fld dword ptr [eax + edx*4 + 8]
            fld dword ptr [eax + edx*4 + 4]
            fsub dword ptr [ebx + eax + 4]
            fxch st(1)
            fsub dword ptr [ebx + eax + 8]
            lea ecx, [eax + edx*4]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [ebx + eax]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fld st(1)
            fmul dword ptr [esp + 0x2c]
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x34]
            fxch st(6)
            fsubp st(3), st(0)
            fxch st(2)
            fstp dword ptr [edi + ebp + 0x10]
            mov eax, dword ptr [esi + 0x14]
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [edi + eax + 0x14]
            mov ecx, dword ptr [esi + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + ecx + 0x18]
            mov ecx, dword ptr [esi + 0x14]
            fstp st(0)
            fld dword ptr [edi + ecx + 0x10]
            fld dword ptr [edi + ecx + 0x14]
            fld dword ptr [edi + ecx + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589940]
            fnstsw ax
            test ah, 0x41
            jne L0042164b
            fdivr qword ptr [gMatchDouble_00589948]
            fld dword ptr [edi + ecx + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [edi + ecx + 0x10]
            mov edx, dword ptr [esi + 0x14]
            fld dword ptr [edi + edx + 0x14]
            lea eax, [edi + edx + 0x14]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esi + 0x14]
            fld dword ptr [edi + eax + 0x18]
            lea eax, [edi + eax + 0x18]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x18
            fstp st(0)
            jmp L00421665
    L0042164b:
            mov dword ptr [edi + ecx + 0x10], 0x3f800000
            mov ecx, dword ptr [esi + 0x14]
            xor eax, eax
            mov dword ptr [edi + ecx + 0x14], eax
            mov edx, dword ptr [esi + 0x14]
            fstp st(0)
            mov dword ptr [edi + edx + 0x18], eax
    L00421665:
            mov eax, dword ptr [esi + 0x14]
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esp + 0x20]
            add ebx, 0xc
            fld dword ptr [edi + eax + 0x10]
            fmul dword ptr [ecx + 0x24]
            fld dword ptr [edi + eax + 0x14]
            fmul dword ptr [ecx + 0x28]
            mov dword ptr [esp + 0x18], ebx
            mov ebx, 2
            add edi, 0x10
            faddp st(1), st(0)
            fld dword ptr [edi + eax + 8]
            fmul dword ptr [ecx + 0x2c]
            mov ecx, 3
            faddp st(1), st(0)
            fchs
            fstp dword ptr [edi + eax + 0xc]
            mov al, byte ptr [esp + 0x13]
            inc al
            mov byte ptr [ebp - 5], al
            mov byte ptr [ebp], al
            mov eax, dword ptr [esp + 0x1c]
            inc eax
            mov dword ptr [esp + 0x20], eax
            cdq
            idiv ecx
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x14]
            add ecx, ebx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x14], ecx
            inc dl
            mov byte ptr [ebp + 1], dl
            lea edx, [eax - 1]
            add ebp, ebx
            cmp edx, 3
            mov dword ptr [esp + 0x20], ebp
            jl L00421503
            xor ecx, ecx
    L004216e5:
            mov eax, ebx
            mov edi, 3
            cdq
            idiv edi
            mov edi, dword ptr [esi + 0x14]
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [ecx + edi + 0x14]
            fld dword ptr [ecx + edi + 0x18]
            fld dword ptr [ecx + edi + 0x10]
            lea edx, [edx + edx*2]
            fld dword ptr [eax + edx*4 + 4]
            fxch st(3)
            fmulp st(3), st(0)
            lea eax, [eax + edx*4]
            fld dword ptr [eax + 8]
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x08
            faddp st(1), st(0)
            fadd dword ptr [ecx + edi + 0x1c]
            _emit 0xd8
        _emit 0x1d
        _emit 0x58
        _emit 0x99
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L00421755
            fld dword ptr [ecx + edi + 0x10]
            fchs
            fstp dword ptr [ecx + edi + 0x10]
            fld dword ptr [ecx + edi + 0x14]
            fchs
            fstp dword ptr [ecx + edi + 0x14]
            fld dword ptr [ecx + edi + 0x18]
            fchs
            fstp dword ptr [ecx + edi + 0x18]
            fld dword ptr [ecx + edi + 0x1c]
            fchs
            fstp dword ptr [ecx + edi + 0x1c]
    L00421755:
            inc ebx
            add ecx, 0x10
            lea eax, [ebx - 2]
            cmp eax, 3
            jl L004216e5
            mov dword ptr [esi], 4
            mov dword ptr [esi + 8], 4
            mov dword ptr [esi + 4], 6
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L0042177f:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 0x30
            ret
            nop
            nop
            nop
            nop
    }
}
