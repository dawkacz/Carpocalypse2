/* Original assembly of FUN_00430150. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00430150
void C2_NAKED C2_HOOK_FASTCALL FUN_00430150(tU16 pVertex_a, tU16 pVertex_b, tU16* pOutput_a, tU16* pOutput_b, float* pDistances) {
    __asm {
            sub esp, 0x20
            cmp word ptr [gSplit_polyhedron_edge_map+0x4], 0
            push ebx
            push ebp
            mov eax, offset gSplit_polyhedron_edge_map
            push esi
            push edi
            mov word ptr [esp + 0x14], dx
            mov word ptr [esp + 0x18], cx
            mov dword ptr [esp + 0x10], eax
            je L004303b2
    L00430178:
            cmp word ptr [eax], cx
            jne L00430183
            cmp word ptr [eax + 2], dx
            je L0043019b
    L00430183:
            add eax, 0xa
            cmp word ptr [eax + 4], 0
            jne L00430178
            mov dword ptr [esp + 0x10], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0xc
    L0043019b:
            mov esi, dword ptr [esp + 0x34]
            mov cx, word ptr [eax + 4]
            mov ebx, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x10], eax
            mov word ptr [esi], cx
            mov dx, word ptr [eax + 6]
            mov word ptr [ebx], dx
            mov cl, byte ptr [eax + 8]
            test cl, cl
            je L004303b2
            mov ecx, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x14]
            xor eax, eax
            and ecx, 0xffff
            mov ax, word ptr [esi]
            mov dword ptr [esp + 0x34], ecx
            mov ecx, dword ptr [gSplit_polyhedron_positive_vertices]
            push 0x3ced7304
            lea eax, [eax + eax*4]
            push 0xbced7304
            and ebp, 0xffff
            lea edi, [ecx + eax*8]
            call SRandomBetween
            mov eax, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esp + 0x34]
            fld dword ptr [eax + ebp*4]
            fld dword ptr [eax + ecx*4]
            fxch st(1)
            faddp st(2), st(0)
            fsub dword ptr [eax + ebp*4]
            fdivp st(1), st(0)
            fabs
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            je L00430228
            fstp st(0)
            fld dword ptr [gFLOAT_00589a98]
            jmp L0043023d
    L00430228:
            fcom dword ptr [gFLOAT_00589a54]
            fnstsw ax
            test ah, 1
            jne L0043023d
            fstp st(0)
            fld dword ptr [gFLOAT_00589a9c]
    L0043023d:
            fld dword ptr [gFLOAT_00589a54]
            mov edx, dword ptr [gSplit_polyhedron_source_vertices]
            lea eax, [ebp + ebp*4]
            shl eax, 3
            fsub st(0), st(1)
            fld dword ptr [edx + eax + 4]
            fld dword ptr [edx + eax + 8]
            lea ecx, [ecx + ecx*4]
            shl ecx, 3
            fld dword ptr [edx + ecx + 4]
            fld dword ptr [edx + ecx + 8]
            fld dword ptr [edx + ecx]
            fld dword ptr [edx + eax]
            fxch st(3)
            fmul st(0), st(7)
            fstp dword ptr [esp + 0x28]
            fxch st(4)
            fmul st(0), st(5)
            fxch st(3)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(6)
            fxch st(4)
            fmul st(0), st(6)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(2)
            fstp dword ptr [edi + 4]
            fstp dword ptr [edi + 8]
            fstp dword ptr [edi]
            mov edx, dword ptr [gSplit_polyhedron_source_vertices]
            fld dword ptr [edx + eax + 0x10]
            fld dword ptr [edx + ecx + 0x10]
            fld dword ptr [edx + eax + 0xc]
            fld dword ptr [edx + ecx + 0xc]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp st(5)
            fstp dword ptr [esp + 0x1c]
            fxch st(3)
            fadd dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            fstp dword ptr [edi + 0x10]
            fxch st(1)
            fstp dword ptr [edi + 0xc]
            xor eax, eax
            xor ecx, ecx
            mov ax, word ptr [esi]
            mov cx, word ptr [ebx]
            fstp st(0)
            lea edx, [eax + eax*4]
            lea eax, [ecx + ecx*4]
            mov ecx, dword ptr [gSplit_polyhedron_positive_vertices]
            mov edx, dword ptr [ecx + edx*8]
            mov ecx, dword ptr [gSplit_polyhedron_negative_vertices]
            mov dword ptr [ecx + eax*8], edx
            mov ecx, dword ptr [gSplit_polyhedron_positive_vertices]
            xor eax, eax
            mov ax, word ptr [esi]
            lea edx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [ebx]
            mov edx, dword ptr [ecx + edx*8 + 4]
            mov ecx, dword ptr [gSplit_polyhedron_negative_vertices]
            lea eax, [eax + eax*4]
            mov dword ptr [ecx + eax*8 + 4], edx
            mov ecx, dword ptr [gSplit_polyhedron_positive_vertices]
            xor eax, eax
            mov ax, word ptr [esi]
            lea edx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [ebx]
            mov edx, dword ptr [ecx + edx*8 + 8]
            mov ecx, dword ptr [gSplit_polyhedron_negative_vertices]
            lea eax, [eax + eax*4]
            mov dword ptr [ecx + eax*8 + 8], edx
            mov ecx, dword ptr [gSplit_polyhedron_positive_vertices]
            xor eax, eax
            mov ax, word ptr [esi]
            lea edx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [ebx]
            mov edx, dword ptr [ecx + edx*8 + 0xc]
            mov ecx, dword ptr [gSplit_polyhedron_negative_vertices]
            lea eax, [eax + eax*4]
            mov dword ptr [ecx + eax*8 + 0xc], edx
            mov ecx, dword ptr [gSplit_polyhedron_positive_vertices]
            xor eax, eax
            mov ax, word ptr [esi]
            lea edx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [ebx]
            mov edx, dword ptr [ecx + edx*8 + 0x10]
            mov ecx, dword ptr [gSplit_polyhedron_negative_vertices]
            lea eax, [eax + eax*4]
            mov dword ptr [ecx + eax*8 + 0x10], edx
            mov edx, dword ptr [esp + 0x10]
            mov byte ptr [edx + 8], 0
    L004303b2:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0xc
            nop
            nop
            nop
            nop
    }
}
