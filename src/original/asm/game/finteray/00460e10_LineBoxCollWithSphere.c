/* Original assembly of LineBoxCollWithSphere. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x00460e10
int C2_NAKED C2_HOOK_FASTCALL LineBoxCollWithSphere(br_vector3* pStart, br_vector3* pEnd, br_bounds* pBounds, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x18]
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            mov edi, dword ptr [esp + 0x18]
            push ebp
            push edi
            mov ebx, edx
            push esi
            call LineBoxColl
            xor edx, edx
            cmp eax, edx
            je L00460e66
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [ecx], edx
            mov dword ptr [ecx + 4], edx
            mov dword ptr [ecx + 8], edx
            lea edx, [eax - 1]
            and edx, 3
            test al, 4
            je L00460e56
            fld dword ptr [gUNK_00589fb0]
            fstp dword ptr [ecx + edx*4]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L00460e56:
            fld dword ptr [gUNK_00589fb8]
            fstp dword ptr [ecx + edx*4]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L00460e66:
            push edi
            push 0x37d1b717
            mov edx, ebx
            mov ecx, esi
            call SphereBoxIntersection
            test eax, eax
            je L00460f57
            mov edx, dword ptr [esp + 0x1c]
            mov ebx, edi
            mov dword ptr [ebp], 0x3f800000
            mov edi, edx
            xor ebp, ebp
            sub ebx, esi
            mov ecx, esi
            sub edi, esi
            mov dword ptr [edx], ebp
            mov dword ptr [edx + 4], ebp
            mov dword ptr [edx + 8], ebp
            mov esi, 3
    L00460ea1:
            fld dword ptr [ebx + ecx]
            fcomp dword ptr [ecx + 0xc]
            fnstsw ax
            test ah, 0x40
            je L00460eb7
            mov dword ptr [edi + ecx], 0xbf800000
            jmp L00460eca
    L00460eb7:
            fld dword ptr [ebx + ecx]
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 0x40
            je L00460eca
            mov dword ptr [edi + ecx], 0x3f800000
    L00460eca:
            add ecx, 4
            dec esi
            jne L00460ea1
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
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
            jne L00460f3d
            fdivr qword ptr [gDouble_00589fe8]
            mov eax, 0x40
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1a
            fxch st(1)
            fstp dword ptr [edx + 4]
            fstp dword ptr [edx + 8]
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L00460f3d:
            fstp st(0)
            mov dword ptr [edx], 0x3f800000
            mov dword ptr [edx + 4], ebp
            mov dword ptr [edx + 8], ebp
            mov eax, 0x40
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L00460f57:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 0x10
    }
}
