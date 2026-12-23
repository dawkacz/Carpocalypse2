/* Original assembly of SplitPolyhedronByPlane. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004303c0
void C2_NAKED C2_HOOK_FASTCALL SplitPolyhedronByPlane(tCollision_shape_polyhedron* pSource, tCollision_shape_polyhedron* pPositive_output, tCollision_shape_polyhedron* pNegative_output, float* pPlane) {
    __asm {
            sub esp, 0x90
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x1c], edi
            cmp eax, 1
            je L004303e3
            mov ecx, offset gMatchFloat_0058fb14
            call PDFatalError
    L004303e3:
            mov eax, dword ptr [esp + 0xa4]
            mov edi, dword ptr [edi + 0x44]
            xor ecx, ecx
            mov ebx, dword ptr [eax + 0x44]
            mov eax, dword ptr [esi + 0x38]
            cmp eax, ecx
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x10], ecx
            jle L004304d0
            mov ebp, dword ptr [esp + 0xa8]
    L00430410:
            cmp ecx, 0xc0
            jge L004304d0
            mov edx, dword ptr [esi + 0x44]
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fld dword ptr [edx + ecx + 4]
            fld dword ptr [edx + ecx + 8]
            fld dword ptr [edx + ecx]
            fxch st(2)
            fmulp st(4), st(0)
            add edx, ecx
            fmulp st(2), st(0)
            mov edx, dword ptr [edx]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsub dword ptr [ebp + 0xc]
            fcom dword ptr [gCrushZero]
            fstp dword ptr [esp + eax*4 + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L0043048b
            mov dword ptr [edi], edx
            mov eax, dword ptr [esi + 0x44]
            add edi, 0xc
            mov edx, dword ptr [ecx + eax + 4]
            mov dword ptr [edi - 8], edx
            mov eax, dword ptr [esi + 0x44]
            mov edx, dword ptr [ecx + eax + 8]
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [edi - 4], edx
            inc eax
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + eax*4 + 0x60], 1
            jmp L004304b9
    L0043048b:
            mov dword ptr [ebx], edx
            mov eax, dword ptr [esi + 0x44]
            add ebx, 0xc
            mov edx, dword ptr [ecx + eax + 4]
            mov dword ptr [ebx - 8], edx
            mov eax, dword ptr [esi + 0x44]
            mov edx, dword ptr [ecx + eax + 8]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [ebx - 4], edx
            inc eax
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + eax*4 + 0x60], 2
    L004304b9:
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esi + 0x38]
            inc eax
            add ecx, 0xc
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L00430410
    L004304d0:
            mov eax, dword ptr [esi + 0x3c]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L0043058b
    L004304e3:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, 0x10
            cmp ecx, eax
            jge L0043058b
            cmp dword ptr [esp + 0x14], eax
            jge L0043058b
            mov ecx, dword ptr [esi + 0x48]
            mov edx, dword ptr [esp + 0x10]
            xor eax, eax
            mov al, byte ptr [ecx + edx*2]
            lea ebp, [ecx + edx*2]
            xor ecx, ecx
            mov cl, byte ptr [ebp + 1]
            mov edx, dword ptr [esp + eax*4 + 0x60]
            cmp edx, dword ptr [esp + ecx*4 + 0x60]
            je L00430577
            cmp edx, 1
            mov edx, dword ptr [esi + 0x44]
            jne L0043053e
            mov ebp, dword ptr [esp + ecx*4 + 0x20]
            lea ecx, [ecx + ecx*2]
            push ebp
            mov ebp, dword ptr [esp + eax*4 + 0x24]
            lea ecx, [edx + ecx*4]
            lea eax, [eax + eax*2]
            push ebp
            push ecx
            lea ecx, [edx + eax*4]
            push ecx
            jmp L00430556
    L0043053e:
            mov ebp, dword ptr [esp + eax*4 + 0x20]
            lea eax, [eax + eax*2]
            push ebp
            mov ebp, dword ptr [esp + ecx*4 + 0x24]
            lea ecx, [ecx + ecx*2]
            lea eax, [edx + eax*4]
            push ebp
            push eax
            lea edx, [edx + ecx*4]
            push edx
    L00430556:
            mov edx, ebx
            mov ecx, edi
            call ComputeSplitEdgeIntersections
            add edi, 0xc
            add ebx, 0xc
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            inc ecx
            inc eax
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x14], eax
    L00430577:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0x3c]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004304e3
    L0043058b:
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x18]
            mov esi, dword ptr [esp + 0xa4]
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [ecx + 0x38], eax
            cmp eax, 4
            mov dword ptr [esi + 0x38], edx
            jl L004305b0
            call FillInShape
            jmp L004305bb
    L004305b0:
            xor eax, eax
            mov dword ptr [ecx + 0x38], eax
            mov dword ptr [ecx + 0x3c], eax
            mov dword ptr [ecx + 0x40], eax
    L004305bb:
            cmp dword ptr [esp + 0x14], 4
            jl L004305db
            mov ecx, dword ptr [esp + 0xa4]
            call FillInShape
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
            ret 8
    L004305db:
            mov eax, dword ptr [esp + 0xa4]
            pop edi
            xor ecx, ecx
            pop esi
            pop ebp
            mov dword ptr [eax + 0x38], ecx
            mov dword ptr [eax + 0x3c], ecx
            mov dword ptr [eax + 0x40], ecx
            pop ebx
            add esp, 0x90
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
