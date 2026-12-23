/* Original assembly of BrTransformToMatrix34. transfrm.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00531870
void C2_NAKED C2_HOOK_CDECL BrTransformToMatrix34(br_matrix34* mat, const br_transform* xform) {
    __asm {
            sub esp, 0x24
            xor eax, eax
            push esi
            mov esi, dword ptr [esp + 0x30]
            push edi
            mov ax, word ptr [esi]
            cmp eax, 6
            ja L00531b3c
            jmp dword ptr [eax*4 + 0x531b44]
            mov edi, dword ptr [esp + 0x30]
            add esi, 4
            mov ecx, 0xc
            rep movsd
            pop edi
            pop esi
            add esp, 0x24
            ret
            mov edi, dword ptr [esp + 0x30]
            lea eax, [esi + 4]
            push eax
            push edi
            call BrQuatToMatrix34
            mov ecx, dword ptr [esi + 0x28]
            add esp, 8
            mov dword ptr [edi + 0x24], ecx
            mov edx, dword ptr [esi + 0x2c]
            mov dword ptr [edi + 0x28], edx
            mov eax, dword ptr [esi + 0x30]
            mov dword ptr [edi + 0x2c], eax
            pop edi
            pop esi
            add esp, 0x24
            ret
            mov edi, dword ptr [esp + 0x30]
            lea ecx, [esi + 4]
            push ecx
            push edi
            call BrEulerToMatrix34
            mov edx, dword ptr [esi + 0x28]
            add esp, 8
            mov dword ptr [edi + 0x24], edx
            mov eax, dword ptr [esi + 0x2c]
            mov dword ptr [edi + 0x28], eax
            mov ecx, dword ptr [esi + 0x30]
            mov dword ptr [edi + 0x2c], ecx
            pop edi
            pop esi
            add esp, 0x24
            ret
            mov edx, dword ptr [esi + 0x30]
            mov eax, dword ptr [esi + 0x2c]
            mov ecx, dword ptr [esi + 0x28]
            push edx
            mov edx, dword ptr [esp + 0x34]
            push eax
            push ecx
            push edx
            call BrMatrix34Translate
            add esp, 0x10
            pop edi
            pop esi
            add esp, 0x24
            ret
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b880]
            fnstsw ax
            test ah, 0x41
            jne L0053197c
            fdivr qword ptr [gMatchDouble_0058b888]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            fstp dword ptr [esp + 0x1c]
            jmp L00531992
    L0053197c:
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b890]
            fld dword ptr [gMatchData_0058b894]
            mov dword ptr [esp + 0x1c], 0
    L00531992:
            fld st(0)
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x18]
            fxch st(6)
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x10]
            fxch st(4)
            fchs
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fchs
            fld dword ptr [esi + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fsubp st(3), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(5)
            fsubp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(4)
            fsubp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp dword ptr [esp + 0x34]
            fstp st(0)
            fld dword ptr [esp + 0x34]
            fcom dword ptr [gMatchFloat_0058b880]
            fnstsw ax
            test ah, 0x41
            jne L00531a63
            fdivr qword ptr [gMatchDouble_0058b888]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            jmp L00531a7d
    L00531a63:
            fstp st(0)
            mov dword ptr [esp + 8], 0x3f800000
            mov dword ptr [esp + 0xc], 0
            mov dword ptr [esp + 0x10], 0
    L00531a7d:
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 0x30]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fld st(4)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fsubp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            _emit 0xd9
        _emit 0x18
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 8]
            fxch st(4)
            fstp dword ptr [eax + 0x10]
            fld dword ptr [esp + 0xc]
            fxch st(4)
            fsubp st(2), st(0)
            fxch st(3)
            fstp dword ptr [eax + 4]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [eax + 8]
            fstp dword ptr [eax + 0x14]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            fstp dword ptr [eax + 0xc]
            fxch st(1)
            fstp dword ptr [eax + 0x18]
            fstp dword ptr [eax + 0x1c]
            fxch st(1)
            fstp dword ptr [eax + 0x20]
            mov ecx, dword ptr [esi + 0x28]
            mov dword ptr [eax + 0x24], ecx
            mov edx, dword ptr [esi + 0x2c]
            mov dword ptr [eax + 0x28], edx
            mov ecx, dword ptr [esi + 0x30]
            fstp st(0)
            mov dword ptr [eax + 0x2c], ecx
            pop edi
            pop esi
            add esp, 0x24
            ret
            mov edx, dword ptr [esp + 0x30]
            push edx
            call BrMatrix34Identity
            add esp, 4
    L00531b3c:
            pop edi
            pop esi
            add esp, 0x24
            ret
            mov edi, edi
            _emit 0x8e
            _emit 0x18
            _emit 0x53
            _emit 0x00
            _emit 0x8e
            _emit 0x18
            _emit 0x53
            _emit 0x00
            _emit 0xa2
            _emit 0x18
            _emit 0x53
            _emit 0x00
            _emit 0xcb
            _emit 0x18
            _emit 0x53
            _emit 0x00
            _emit 0x13
            _emit 0x19
            _emit 0x53
            _emit 0x00
            _emit 0xf4
            _emit 0x18
            _emit 0x53
            _emit 0x00
            _emit 0x2f
            _emit 0x1b
            _emit 0x53
            _emit 0x00
    }
}
