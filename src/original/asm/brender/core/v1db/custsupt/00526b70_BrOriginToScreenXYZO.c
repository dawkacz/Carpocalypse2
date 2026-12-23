/* Original assembly of BrOriginToScreenXYZO. custsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00526b70
br_uint_32 C2_NAKED C2_HOOK_CDECL BrOriginToScreenXYZO(br_vector3* screen) {
    __asm {
            mov eax, dword ptr [v1db+0x90]
            sub esp, 0x74
            test eax, eax
            push esi
            mov esi, 0xfff0000
            jne L00526bef
            mov eax, dword ptr [v1db+0xc]
            push 0xee
            lea edx, [esp + 0x3c]
            push 0x40
            mov ecx, dword ptr [eax]
            push edx
            lea edx, [esp + 0x10]
            push edx
            push 0
            push 0x76
            push eax
            call dword ptr [ecx + 0x8c]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x1c
            lea edx, [esp + 8]
            mov ecx, dword ptr [eax]
            push 0xea
            push 0x30
            push edx
            lea edx, [esp + 0x10]
            push edx
            push 0
            push 0x76
            push eax
            call dword ptr [ecx + 0x8c]
            add esp, 0x1c
            lea eax, [esp + 0x38]
            lea ecx, [esp + 8]
            push eax
            push ecx
            push offset v1db+0x20
            call BrMatrix4Mul34
            add esp, 0xc
            mov dword ptr [v1db+0x90], 1
    L00526bef:
            fld dword ptr [v1db+0x50]
            fcomp dword ptr [v1db+0x5c]
            fnstsw ax
            test ah, 1
            jne L00526c07
            mov esi, 0xffd0002
    L00526c07:
            fld dword ptr [v1db+0x50]
            fld dword ptr [v1db+0x5c]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00526c26
            xor esi, 0x10001
    L00526c26:
            fld dword ptr [v1db+0x54]
            fcomp dword ptr [v1db+0x5c]
            fnstsw ax
            test ah, 1
            jne L00526c3f
            xor esi, 0x40004
    L00526c3f:
            fld dword ptr [v1db+0x54]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00526c54
            xor esi, 0x80008
    L00526c54:
            fld dword ptr [v1db+0x58]
            fcomp dword ptr [v1db+0x5c]
            fnstsw ax
            test ah, 1
            jne L00526c6d
            xor esi, 0x100010
    L00526c6d:
            fld dword ptr [v1db+0x58]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00526c84
            xor esi, 0x200020
    L00526c84:
            test esi, 0xfff
            jne L00526ce6
            fld dword ptr [v1db+0x4f4]
            fmul dword ptr [v1db+0x50]
            mov eax, dword ptr [esp + 0x7c]
            fdiv dword ptr [v1db+0x5c]
            fadd dword ptr [v1db+0x4ec]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [v1db+0x4f8]
            fmul dword ptr [v1db+0x54]
            fdiv dword ptr [v1db+0x5c]
            fadd dword ptr [v1db+0x4f0]
            fstp dword ptr [eax + 4]
            fld dword ptr [v1db+0x58]
            fmul qword ptr [gMatchDouble_0058b808]
            fld dword ptr [gScreenZOffset]
            fld dword ptr [v1db+0x5c]
            fdivp st(2), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [eax + 8]
    L00526ce6:
            mov eax, esi
            pop esi
            add esp, 0x74
            ret
            nop
            nop
            nop
    }
}
