/* Original assembly of DistSq. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042c8b0
float C2_NAKED C2_HOOK_FASTCALL DistSq(const br_vector3* pP, int pCount, const br_vector3* pVertices) {
    __asm {
            sub esp, 0x14
            push ebx
            push ebp
            push esi
            cmp edx, 4
            push edi
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x1c], ecx
            ja L0042c978
            jmp dword ptr [edx*4 + 0x42ca1c]
            fld dword ptr [gCrushZero]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
            mov eax, dword ptr [esp + 0x28]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fsubp st(3), st(0)
            fsub dword ptr [eax + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x20
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fstp st(1)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
            mov edx, dword ptr [esp + 0x28]
            lea eax, [edx + 0xc]
            push eax
            call PointEdgeDistSq
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
            mov edx, dword ptr [esp + 0x28]
            lea eax, [edx + 0x18]
            push eax
            lea eax, [edx + 0xc]
            push eax
            call PointTriangleDistSq
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
            mov edx, dword ptr [esp + 0x28]
            lea eax, [edx + 0x18]
            push eax
            lea eax, [edx + 0xc]
            push eax
            call PointRectDistSq
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
    L0042c978:
            test edx, edx
            mov dword ptr [esp + 0x10], 0x7f7fffff
            jle L0042ca0e
            mov ebx, dword ptr [esp + 0x28]
            mov eax, 1
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x28], ebx
    L0042c999:
            cmp eax, edx
            jge L0042c9f7
            mov ecx, edx
            add ebx, 0xc
            sub ecx, eax
            lea ebp, [eax + 1]
            mov dword ptr [esp + 0x14], ecx
    L0042c9ab:
            cmp ebp, edx
            jge L0042c9e8
            mov edi, edx
            lea esi, [ebx + 0xc]
            sub edi, ebp
    L0042c9b6:
            mov edx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x1c]
            push esi
            push ebx
            call PointTriangleDistSq
            fld st(0)
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042c9d8
            fstp dword ptr [esp + 0x10]
            jmp L0042c9da
    L0042c9d8:
            fstp st(0)
    L0042c9da:
            add esi, 0xc
            dec edi
            jne L0042c9b6
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x20]
    L0042c9e8:
            mov ecx, dword ptr [esp + 0x14]
            inc ebp
            add ebx, 0xc
            dec ecx
            mov dword ptr [esp + 0x14], ecx
            jne L0042c9ab
    L0042c9f7:
            mov ebx, dword ptr [esp + 0x28]
            inc eax
            add ebx, 0xc
            mov dword ptr [esp + 0x18], eax
            lea ecx, [eax - 1]
            mov dword ptr [esp + 0x28], ebx
            cmp ecx, edx
            jl L0042c999
    L0042ca0e:
            fld dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
            _emit 0xcf
            _emit 0xc8
            _emit 0x42
            _emit 0x00
            _emit 0xdf
            _emit 0xc8
            _emit 0x42
            _emit 0x00
            _emit 0x2b
            _emit 0xc9
            _emit 0x42
            _emit 0x00
            _emit 0x42
            _emit 0xc9
            _emit 0x42
            _emit 0x00
            _emit 0x5d
            _emit 0xc9
            _emit 0x42
            _emit 0x00
    }
}
