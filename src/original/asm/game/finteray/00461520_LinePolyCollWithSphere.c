/* Original assembly of LinePolyCollWithSphere. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x00461520
int C2_NAKED C2_HOOK_FASTCALL LinePolyCollWithSphere(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_polyhedron* pShape, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    __asm {
            mov eax, dword ptr [esp + 0x10]
            sub esp, 0x108
            push ebx
            mov ebx, dword ptr [esp + 0x110]
            push ebp
            push esi
            mov ebp, edx
            push edi
            mov edx, dword ptr [esp + 0x120]
            push eax
            lea esi, [ebx + 0x38]
            push 0
            push edx
            push esi
            mov edx, ebp
            call LinePolyColl
            mov edi, eax
            xor edx, edx
            cmp edi, edx
            je L004615b8
            jge L0046157d
            mov eax, dword ptr [esp + 0x124]
            push edx
            push edx
            push 0x3f800000
            push eax
            call BrVector3SetFloat
            add esp, 0x10
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 0x10
    L0046157d:
            mov ecx, dword ptr [ebx + 0x4c]
            mov eax, edi
            and eax, 0x3f
            dec eax
            shl eax, 4
            mov edx, dword ptr [eax + ecx]
            mov ecx, dword ptr [esp + 0x124]
            mov dword ptr [ecx], edx
            mov edx, dword ptr [ebx + 0x4c]
            mov edx, dword ptr [eax + edx + 4]
            mov dword ptr [ecx + 4], edx
            mov edx, dword ptr [ebx + 0x4c]
            mov eax, dword ptr [eax + edx + 8]
            mov dword ptr [ecx + 8], eax
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 0x10
    L004615b8:
            mov ebx, dword ptr [esi + 8]
            cmp ebx, edx
            jle L00461608
            mov ecx, dword ptr [esi + 0x14]
            lea edi, [esp + 0x18]
    L004615c6:
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 8]
            fld dword ptr [ebp + 8]
            fld dword ptr [ecx + 4]
            fxch st(3)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebp + 4]
            faddp st(1), st(0)
            fadd dword ptr [ecx + 0xc]
            fcom dword ptr [gUNK_0058a038]
            _emit 0xd9
        _emit 0x1f
            fnstsw ax
            test ah, 1
            jne L00461723
            inc edx
            add ecx, 0x10
            add edi, 4
            cmp edx, ebx
            jl L004615c6
            xor edx, edx
    L00461608:
            mov ecx, dword ptr [esp + 0x124]
            xor edi, edi
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [ecx], edx
            mov dword ptr [ecx + 4], edx
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [esi + 8]
            cmp eax, edx
            jle L00461672
            lea ebx, [esp + 0x18]
    L00461628:
            _emit 0xd9
        _emit 0x03
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L00461664
            mov eax, dword ptr [esp + 0x10]
            inc eax
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [esi + 0x14]
            fld dword ptr [edx + eax]
            _emit 0xd8
        _emit 0x01
            _emit 0xd9
        _emit 0x19
            mov eax, dword ptr [esi + 0x14]
            fld dword ptr [edx + eax + 4]
            fadd dword ptr [ecx + 4]
            fstp dword ptr [ecx + 4]
            mov eax, dword ptr [esi + 0x14]
            fld dword ptr [edx + eax + 8]
            fadd dword ptr [ecx + 8]
            fstp dword ptr [ecx + 8]
    L00461664:
            mov eax, dword ptr [esi + 8]
            inc edi
            add ebx, 4
            add edx, 0x10
            cmp edi, eax
            jl L00461628
    L00461672:
            cmp dword ptr [esp + 0x10], 1
            jle L004616ec
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 0x41
            jne L004616dc
            fdivr qword ptr [gDouble_00589fe8]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            jmp L004616ec
    L004616dc:
            xor eax, eax
            mov dword ptr [ecx], 0x3f800000
            fstp st(0)
            mov dword ptr [ecx + 4], eax
            mov dword ptr [ecx + 8], eax
    L004616ec:
            mov eax, dword ptr [esp + 0x120]
            mov ecx, dword ptr [ebp]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [esp + 0x128]
            mov dword ptr [eax + 8], ecx
            mov eax, 0x40
            mov dword ptr [edx], 0x3f800000
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 0x10
    L00461723:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x108
            ret 0x10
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
            nop
            nop
            nop
    }
}
