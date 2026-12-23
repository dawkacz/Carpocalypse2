/* Original assembly of ClipLineToPlane. clip.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054bfc0
br_boolean C2_NAKED C2_HOOK_STDCALL ClipLineToPlane(brp_vertex* in, brp_vertex* out, br_vector4* plane, int cmask) {
    __asm {
            mov edx, dword ptr [esp + 4]
            push ebx
            mov ebx, dword ptr [esp + 0x10]
            push ebp
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0xc]
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            fld dword ptr [edx + 0x10]
            fxch st(2)
            fmulp st(4), st(0)
            mov ebp, dword ptr [esp + 0x10]
            push esi
            push edi
            mov ecx, 0x10
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            mov esi, edx
            mov edi, ebp
            fmul dword ptr [ebx + 0xc]
            fld dword ptr [edx + 4]
            _emit 0xd8
        _emit 0x0b
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [edx + 0x48]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ebx + 4]
            fxch st(1)
            fchs
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058c9cc]
            fld dword ptr [edx + 0x4c]
            fmul dword ptr [ebx + 8]
            fnstsw ax
            faddp st(1), st(0)
            fld dword ptr [edx + 0x50]
            fld dword ptr [edx + 0x44]
            fld dword ptr [ebx + 0xc]
            fmulp st(2), st(0)
            test ah, 0x41
            _emit 0xd8
        _emit 0x0b
            fxch st(1)
            faddp st(2), st(0)
            rep movsd
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gMatchData_0058c9cc]
            lea ebx, [edx + 0x40]
            lea edi, [ebp + 0x40]
            mov ecx, 0x10
            mov esi, ebx
            mov dword ptr [esp + 0x18], edi
            rep movsd
            fnstsw ax
            je L0054c0c2
            test ah, 0x41
            je L0054c07d
            mov edi, dword ptr [esp + 0x18]
            mov ecx, 0x10
            mov esi, ebx
            mov eax, 1
            rep movsd
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L0054c07d:
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x20]
            mov eax, edx
            test ecx, ecx
            fdivr dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            je L0054c114
            sub ebp, edx
    L0054c099:
            test cl, 1
            je L0054c0ad
            fld dword ptr [eax + 0x40]
            _emit 0xd8
        _emit 0x20
            fmul dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x00
            fstp dword ptr [eax + ebp + 0x40]
    L0054c0ad:
            sar ecx, 1
            add eax, 4
            test ecx, ecx
            jne L0054c099
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L0054c0c2:
            test ah, 0x41
            jne L0054c0d0
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L0054c0d0:
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x20]
            mov ecx, ebx
            test eax, eax
            fdivr dword ptr [esp + 0x14]
            mov ebx, eax
            fstp dword ptr [esp + 0x20]
            je L0054c114
            lea eax, [ecx + ebp]
            sub eax, edx
            sub eax, 0x40
            sub edx, ebp
    L0054c0f6:
            test bl, 1
            je L0054c108
            fld dword ptr [edx + eax]
            _emit 0xd8
        _emit 0x21
            fmul dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x01
            _emit 0xd9
        _emit 0x18
    L0054c108:
            sar ebx, 1
            add ecx, 4
            add eax, 4
            test ebx, ebx
            jne L0054c0f6
    L0054c114:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            ret 0x10
    }
}
