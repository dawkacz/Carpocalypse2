/* Original assembly of AddPolyhedronCollisionShapePlanes. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00420910
tPhysicsError C2_NAKED C2_HOOK_FASTCALL AddPolyhedronCollisionShapePlanes(tCollision_shape_polyhedron_data* pPolyhedron) {
    __asm {
            mov eax, 0x12e4
            call _chkstk
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            xor edi, edi
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [ecx + 0x18]
            lea edx, [ecx + 0xc]
            push eax
            call Collinear
            test eax, eax
            je L00420963
            mov ebx, 0xc
    L0042093a:
            mov ecx, dword ptr [esi]
            inc edi
            sub ecx, 3
            add ebx, 0xc
            cmp edi, ecx
            je L00420d45
            mov eax, dword ptr [esi + 0xc]
            lea edx, [ebx + eax + 0xc]
            lea ecx, [ebx + eax - 0xc]
            push edx
            lea edx, [ebx + eax]
            call Collinear
            test eax, eax
            jne L0042093a
    L00420963:
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [edi + 2]
            lea edx, [edi + 1]
            lea edi, [edi + edi*2]
            lea eax, [eax + eax*2]
            lea edx, [edx + edx*2]
            fld dword ptr [ecx + eax*4]
            fld dword ptr [ecx + edi*4 + 0x1c]
            fld dword ptr [ecx + edi*4 + 0x20]
            fld dword ptr [ecx + edx*4]
            lea eax, [ecx + edi*4]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            fxch st(2)
            _emit 0xd8
        _emit 0x20
            fstp dword ptr [esp + 0x14]
            fxch st(4)
            _emit 0xd8
        _emit 0x20
            fxch st(3)
            fsub dword ptr [eax + 4]
            fxch st(2)
            fsub dword ptr [eax + 8]
            fxch st(4)
            fsub dword ptr [eax + 4]
            fxch st(1)
            fsub dword ptr [eax + 8]
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fld st(4)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fxch st(2)
            fld st(2)
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(3), st(0)
            fsubp st(1), st(0)
            fld st(0)
            fmul st(0), st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fcom dword ptr [gMatchFloat_00589940]
            fnstsw ax
            test ah, 0x41
            jne L00420a53
            fdivr qword ptr [gMatchDouble_00589948]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [gPhysics_reference_normal_comparison]
            fxch st(1)
            fstp dword ptr [gPhysics_reference_normal_comparison+0x4]
            fstp dword ptr [gPhysics_reference_normal_comparison+0x8]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L00420a79
    L00420a53:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [gPhysics_reference_normal_comparison], 0x3f800000
            mov dword ptr [gPhysics_reference_normal_comparison+0x4], 0
            mov dword ptr [gPhysics_reference_normal_comparison+0x8], 0
    L00420a79:
            mov eax, dword ptr [esi]
            mov edi, 1
            xor ebx, ebx
            cmp eax, edi
            jle L00420af6
            mov eax, dword ptr [esi + 0xc]
            mov ebp, 0xfffffffc
            xor edx, edx
            sub ebp, eax
            lea ecx, [eax + 0x10]
    L00420a95:
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [ecx - 4]
            fcomp dword ptr [edx + eax]
            fnstsw ax
            test ah, 1
            jne L00420ae6
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [ecx - 4]
            fcomp dword ptr [edx + eax]
            fnstsw ax
            test ah, 0x40
            je L00420aec
            mov eax, dword ptr [esi + 0xc]
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [edx + eax + 4]
            fnstsw ax
            test ah, 1
            jne L00420ae6
            mov eax, dword ptr [esi + 0xc]
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [edx + eax + 4]
            fnstsw ax
            test ah, 0x40
            je L00420aec
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [ecx + 4]
            fcomp dword ptr [edx + eax + 8]
            fnstsw ax
            test ah, 1
            je L00420aec
    L00420ae6:
            mov ebx, edi
            lea edx, [ebp + ecx]
    L00420aec:
            mov eax, dword ptr [esi]
            inc edi
            add ecx, 0xc
            cmp edi, eax
            jl L00420a95
    L00420af6:
            mov ecx, dword ptr [esi + 0xc]
            mov eax, dword ptr [ecx + 4]
            mov edx, dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            mov dword ptr [esp + 0x18], eax
            lea eax, [ebx + ebx*2]
            shl eax, 2
            mov dword ptr [esp + 0x1c], edx
            mov edx, dword ptr [eax + ecx]
            mov dword ptr [ecx], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 4]
            mov dword ptr [ecx + 4], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + ecx + 8]
            mov dword ptr [ecx + 8], edx
            mov ecx, dword ptr [esi + 0xc]
            fstp dword ptr [ecx + eax]
            mov edx, dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x18]
            fstp dword ptr [edx + eax + 4]
            mov ecx, dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x1c]
            fstp dword ptr [ecx + eax + 8]
            mov ecx, dword ptr [esi]
            xor eax, eax
            test ecx, ecx
            jle L00420b5a
            lea edx, [esp + 0x34]
    L00420b50:
            mov dword ptr [edx], eax
            inc eax
            add edx, 4
            cmp eax, ecx
            jl L00420b50
    L00420b5a:
            mov dword ptr [gPolyhedron_to_sort], esi
            mov edx, dword ptr [esi]
            push offset CompareAngle
            dec edx
            push 4
            lea eax, [esp + 0x40]
            push edx
            push eax
            call qsort
            mov ecx, dword ptr [esi]
            add esp, 0x10
            mov eax, ecx
            mov edi, 1
            mov edx, dword ptr [esp + ecx*4 + 0x30]
            cmp eax, 2
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x20], 2
            jl L00420c5b
            lea edi, [esp + 0x34]
            lea ebx, [esp + 0x38]
    L00420bae:
            mov eax, dword ptr [ebx]
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [edi - 4]
            lea eax, [eax + eax*2]
            lea ebp, [ebp + ebp*2]
            lea edx, [ecx + eax*4]
            mov eax, dword ptr [edi]
            lea eax, [eax + eax*2]
            fld dword ptr [ecx + eax*4]
            fsub dword ptr [ecx + ebp*4]
            lea eax, [ecx + eax*4]
            lea ecx, [ecx + ebp*4]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 4]
            fsub dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 8]
            fsub dword ptr [ecx + 8]
            lea ecx, [esp + 0x14]
            fstp dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x20
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edx + 4]
            fsub dword ptr [eax + 4]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [edx + 8]
            fsub dword ptr [eax + 8]
            lea edx, [esp + 0x24]
            fstp dword ptr [esp + 0x2c]
            call SignedTwiceAreaOf3DTriangle
            _emit 0xd8
        _emit 0x1d
        _emit 0x58
        _emit 0x99
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L00420c3d
            mov ecx, dword ptr [ebx]
            mov ebp, dword ptr [esp + 0x10]
            add edi, 4
            inc ebp
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [edi], ecx
            mov ecx, dword ptr [esp + 0x20]
            inc ecx
            add ebx, 4
            mov dword ptr [esp + 0x20], ecx
            jmp L00420c49
    L00420c3d:
            mov ecx, dword ptr [esp + 0x10]
            dec ecx
            sub edi, 4
            mov dword ptr [esp + 0x10], ecx
    L00420c49:
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esi]
            cmp edx, eax
            jle L00420bae
            mov edi, dword ptr [esp + 0x10]
    L00420c5b:
            test edi, edi
            mov dword ptr [esi], edi
            mov dword ptr [esi + 4], edi
            mov dword ptr [esi + 8], 1
            jle L00420ca0
            mov ebx, dword ptr [esi + 0xc]
            lea edx, [esp + 0x30]
            lea eax, [esp + 0x4e8]
    L00420c79:
            mov ecx, dword ptr [edx]
            add edx, 4
            add eax, 0xc
            dec edi
            lea ecx, [ecx + ecx*2]
            mov ebp, dword ptr [ebx + ecx*4]
            lea ecx, [ebx + ecx*4]
            mov dword ptr [eax - 0x10], ebp
            mov ebp, dword ptr [ecx + 4]
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax - 0xc], ebp
            mov dword ptr [eax - 8], ecx
            jne L00420c79
            mov edi, dword ptr [esp + 0x10]
    L00420ca0:
            xor eax, eax
            test edi, edi
            jle L00420cec
            xor ecx, ecx
    L00420ca8:
            mov edx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esp + ecx + 0x4e4]
            mov dword ptr [ecx + edx], edi
            mov edx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esp + ecx + 0x4e8]
            mov dword ptr [ecx + edx + 4], edi
            mov edx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esp + ecx + 0x4ec]
            mov dword ptr [ecx + edx + 8], edi
            mov edx, dword ptr [esi + 0x10]
            add ecx, 0xc
            mov byte ptr [edx + eax*2], al
            mov edi, dword ptr [esi + 0x10]
            mov dl, al
            inc dl
            mov byte ptr [edi + eax*2 + 1], dl
            mov edx, dword ptr [esi]
            inc eax
            cmp eax, edx
            jl L00420ca8
    L00420cec:
            mov ecx, dword ptr [esi + 0x10]
            xor eax, eax
            mov byte ptr [ecx + 1], al
            mov edx, dword ptr [esi + 0x14]
            mov ecx, dword ptr [gPhysics_reference_normal_comparison]
            mov dword ptr [edx], ecx
            mov edx, dword ptr [esi + 0x14]
            mov ecx, dword ptr [gPhysics_reference_normal_comparison+0x4]
            mov dword ptr [edx + 4], ecx
            mov edx, dword ptr [esi + 0x14]
            mov ecx, dword ptr [gPhysics_reference_normal_comparison+0x8]
            mov dword ptr [edx + 8], ecx
            mov ecx, dword ptr [esi + 0x14]
            mov esi, dword ptr [esi + 0xc]
            fld dword ptr [ecx + 4]
            fld dword ptr [esi + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x0e
            faddp st(1), st(0)
            fstp dword ptr [ecx + 0xc]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12e4
            ret
    L00420d45:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 0x12e4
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
    }
}
