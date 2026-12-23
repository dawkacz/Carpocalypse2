/* Original assembly of LineBoxColl. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00460bd0
int C2_NAKED C2_HOOK_FASTCALL LineBoxColl(br_vector3* pStart, br_vector3* pEnd, br_bounds* pBounds, br_vector3* pPoint, br_scalar* pT) {
    __asm {
            sub esp, 0x34
            fld dword ptr [edx]
            fsub dword ptr [ecx]
            push ebx
            push ebp
            mov eax, ecx
            push esi
            lea ebp, [esp + 0x34]
            lea esi, [esp + 0x28]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [edx + 4]
            fsub dword ptr [ecx + 4]
            push edi
            mov edi, 1
            mov ebx, 3
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edx + 8]
            fsub dword ptr [ecx + 8]
            mov edx, dword ptr [esp + 0x48]
            sub eax, edx
            sub ebp, edx
            mov dword ptr [esp + 0x10], eax
            sub esi, edx
            fstp dword ptr [esp + 0x28]
            jmp L00460c1b
    L00460c17:
            mov eax, dword ptr [esp + 0x10]
    L00460c1b:
            fld dword ptr [eax + edx]
            fcomp dword ptr [edx]
            fnstsw ax
            test ah, 1
            je L00460c38
            mov eax, dword ptr [edx]
            mov dword ptr [esi + edx], 1
            mov dword ptr [ebp + edx], eax
            xor edi, edi
            jmp L00460c62
    L00460c38:
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [eax + edx]
            fcomp dword ptr [edx + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L00460c5b
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [esi + edx], 0
            mov dword ptr [ebp + edx], eax
            xor edi, edi
            jmp L00460c62
    L00460c5b:
            mov dword ptr [esi + edx], 2
    L00460c62:
            add edx, 4
            dec ebx
            jne L00460c17
            test edi, edi
            je L00460c8d
            mov eax, dword ptr [esp + 0x4c]
            mov edx, dword ptr [ecx]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], ecx
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret 0xc
    L00460c8d:
            xor edx, edx
            mov esi, 0xbf800000
    L00460c94:
            cmp dword ptr [esp + edx + 0x2c], 2
            je L00460cbd
            fld dword ptr [esp + edx + 0x20]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L00460cbd
            fld dword ptr [esp + edx + 0x38]
            fsub dword ptr [ecx + edx]
            fdiv dword ptr [esp + edx + 0x20]
            fstp dword ptr [esp + edx + 0x14]
            jmp L00460cc1
    L00460cbd:
            mov dword ptr [esp + edx + 0x14], esi
    L00460cc1:
            add edx, 4
            cmp edx, 0xc
            jl L00460c94
            xor ebx, ebx
            mov edx, 1
            xor edi, edi
    L00460cd2:
            lea esi, [edx*4]
            fld dword ptr [esp + esi + 0x14]
            fcomp dword ptr [esp + edi + 0x14]
            fnstsw ax
            test ah, 0x41
            jne L00460cec
            mov ebx, edx
            mov edi, esi
    L00460cec:
            inc edx
            cmp edx, 3
            jl L00460cd2
            fld dword ptr [esp + ebx*4 + 0x14]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L00460d8a
            fld dword ptr [esp + ebx*4 + 0x14]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            je L00460d8a
            mov edx, dword ptr [esp + 0x48]
            lea edi, [esp + 0x20]
            sub edi, ecx
            mov ecx, dword ptr [esp + 0x4c]
            xor esi, esi
            sub ecx, edx
    L00460d2a:
            cmp ebx, esi
            je L00460d5d
            mov eax, dword ptr [esp + 0x10]
            add eax, edx
            fld dword ptr [eax + edi]
            fmul dword ptr [esp + ebx*4 + 0x14]
            fadd dword ptr [eax]
            fld st(0)
            fxch st(1)
            fld st(1)
            fxch st(1)
            fstp dword ptr [ecx + edx]
            fcomp dword ptr [edx]
            fnstsw ax
            test ah, 1
            jne L00460d88
            fcomp dword ptr [edx + 0xc]
            fnstsw ax
            test ah, 0x41
            je L00460d8a
            jmp L00460d63
    L00460d5d:
            mov eax, dword ptr [edx + ebp]
            mov dword ptr [ecx + edx], eax
    L00460d63:
            inc esi
            add edx, 4
            cmp esi, 3
            jl L00460d2a
            mov edx, dword ptr [esp + 0x50]
            mov eax, dword ptr [esp + ebx*4 + 0x2c]
            mov ecx, dword ptr [esp + ebx*4 + 0x14]
            mov dword ptr [edx], ecx
            lea eax, [ebx + eax*4 + 1]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret 0xc
    L00460d88:
            fstp st(0)
    L00460d8a:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x34
            ret 0xc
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
