/* Original assembly of CompressMatrix34. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005165e0
void C2_NAKED C2_HOOK_FASTCALL CompressMatrix34(tCompressed_matrix3* pCompressed_matrix3, int* pInactive, const br_matrix34* pMatrix) {
    __asm {
            sub esp, 0xc
            push esi
            mov esi, dword ptr [esp + 0x14]
            push edi
            mov edi, ecx
            fld dword ptr [esi + 0x24]
            fcomp dword ptr [gMatchFloat_0058b2d4]
            fnstsw ax
            test ah, 1
            jne L00516634
            mov dword ptr [edx], 1
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x2c]
            fxch st(2)
            fsub dword ptr [gMatchFloat_0058b2d8]
            fxch st(1)
            fsub dword ptr [gMatchFloat_0058b2d8]
            fxch st(2)
            fsub dword ptr [gMatchFloat_0058b2d8]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            jmp L0051664f
    L00516634:
            mov dword ptr [edx], 0
            mov eax, dword ptr [esi + 0x24]
            mov ecx, dword ptr [esi + 0x28]
            mov edx, dword ptr [esi + 0x2c]
            mov dword ptr [esp + 8], eax
            mov dword ptr [esp + 0xc], ecx
            mov dword ptr [esp + 0x10], edx
    L0051664f:
            _emit 0xd9
        _emit 0x06
            fcom dword ptr [gMatchFloat_0058b2dc]
            fnstsw ax
            test ah, 1
            je L00516668
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2dc]
            jmp L0051667d
    L00516668:
            fcom dword ptr [gMatchFloat_0058b2e0]
            fnstsw ax
            test ah, 0x41
            jne L0051667d
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e0]
    L0051667d:
            fsub dword ptr [gMatchFloat_0058b2dc]
            fmul dword ptr [gMatchFloat_0058b2e4]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [edi], ax
            fld dword ptr [esi + 4]
            fcom dword ptr [gMatchFloat_0058b2dc]
            fnstsw ax
            test ah, 1
            je L005166b1
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2dc]
            jmp L005166c6
    L005166b1:
            fcom dword ptr [gMatchFloat_0058b2e0]
            fnstsw ax
            test ah, 0x41
            jne L005166c6
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e0]
    L005166c6:
            fsub dword ptr [gMatchFloat_0058b2dc]
            fmul dword ptr [gMatchFloat_0058b2e4]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [edi + 2], ax
            fld dword ptr [esi + 8]
            fcom dword ptr [gMatchFloat_0058b2dc]
            fnstsw ax
            test ah, 1
            je L005166fb
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2dc]
            jmp L00516710
    L005166fb:
            fcom dword ptr [gMatchFloat_0058b2e0]
            fnstsw ax
            test ah, 0x41
            jne L00516710
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e0]
    L00516710:
            fsub dword ptr [gMatchFloat_0058b2dc]
            fmul dword ptr [gMatchFloat_0058b2e4]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            add esi, 0xc
            mov word ptr [edi + 4], ax
            _emit 0xd9
        _emit 0x06
            fcom dword ptr [gMatchFloat_0058b2dc]
            fnstsw ax
            test ah, 1
            je L00516747
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2dc]
            jmp L0051675c
    L00516747:
            fcom dword ptr [gMatchFloat_0058b2e0]
            fnstsw ax
            test ah, 0x41
            jne L0051675c
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e0]
    L0051675c:
            fsub dword ptr [gMatchFloat_0058b2dc]
            fmul dword ptr [gMatchFloat_0058b2e4]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [edi + 6], ax
            fld dword ptr [esi + 4]
            fcom dword ptr [gMatchFloat_0058b2dc]
            fnstsw ax
            test ah, 1
            je L00516791
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2dc]
            jmp L005167a6
    L00516791:
            fcom dword ptr [gMatchFloat_0058b2e0]
            fnstsw ax
            test ah, 0x41
            jne L005167a6
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e0]
    L005167a6:
            fsub dword ptr [gMatchFloat_0058b2dc]
            fmul dword ptr [gMatchFloat_0058b2e4]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [edi + 8], ax
            fld dword ptr [esi + 8]
            fcom dword ptr [gMatchFloat_0058b2dc]
            fnstsw ax
            test ah, 1
            je L005167db
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2dc]
            jmp L005167f0
    L005167db:
            fcom dword ptr [gMatchFloat_0058b2e0]
            fnstsw ax
            test ah, 0x41
            jne L005167f0
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e0]
    L005167f0:
            fsub dword ptr [gMatchFloat_0058b2dc]
            fmul dword ptr [gMatchFloat_0058b2e4]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            fld dword ptr [esp + 8]
            fcomp dword ptr [gMatchFloat_0058b2e8]
            fld dword ptr [esp + 8]
            mov word ptr [edi + 0xa], ax
            lea esi, [edi + 0xc]
            fnstsw ax
            test ah, 1
            je L0051682d
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e8]
            jmp L00516846
    L0051682d:
            fld dword ptr [esp + 8]
            fcomp dword ptr [gMatchFloat_0058b2ec]
            fnstsw ax
            test ah, 0x41
            jne L00516846
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2ec]
    L00516846:
            fsub dword ptr [gMatchFloat_0058b2e8]
            fmul dword ptr [gMatchFloat_0058b2f0]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [gMatchFloat_0058b2e8]
            fld dword ptr [esp + 0xc]
            mov word ptr [esi], ax
            fnstsw ax
            test ah, 1
            je L0051687f
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e8]
            jmp L00516898
    L0051687f:
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [gMatchFloat_0058b2ec]
            fnstsw ax
            test ah, 0x41
            jne L00516898
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2ec]
    L00516898:
            fsub dword ptr [gMatchFloat_0058b2e8]
            fmul dword ptr [gMatchFloat_0058b2f0]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_0058b2e8]
            fld dword ptr [esp + 0x10]
            mov word ptr [esi + 2], ax
            fnstsw ax
            test ah, 1
            je L005168d2
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2e8]
            jmp L005168eb
    L005168d2:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_0058b2ec]
            fnstsw ax
            test ah, 0x41
            jne L005168eb
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b2ec]
    L005168eb:
            fsub dword ptr [gMatchFloat_0058b2e8]
            fmul dword ptr [gMatchFloat_0058b2f0]
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [esi + 4], ax
            pop edi
            pop esi
            add esp, 0xc
            ret 4
            nop
            nop
    }
}
