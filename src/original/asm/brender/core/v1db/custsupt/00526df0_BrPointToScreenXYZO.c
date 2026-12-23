/* Original assembly of BrPointToScreenXYZO. custsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00526df0
br_uint_32 C2_NAKED C2_HOOK_CDECL BrPointToScreenXYZO(br_vector3* screen, const br_vector3* point) {
    __asm {
            mov eax, dword ptr [v1db+0x90]
            sub esp, 0x84
            test eax, eax
            push esi
            mov esi, 0xfff0000
            jne L00526e72
            mov eax, dword ptr [v1db+0xc]
            push 0xee
            lea edx, [esp + 0x4c]
            push 0x40
            mov ecx, dword ptr [eax]
            push edx
            lea edx, [esp + 0x20]
            push edx
            push 0
            push 0x76
            push eax
            call dword ptr [ecx + 0x8c]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x1c
            lea edx, [esp + 0x18]
            mov ecx, dword ptr [eax]
            push 0xea
            push 0x30
            push edx
            lea edx, [esp + 0x20]
            push edx
            push 0
            push 0x76
            push eax
            call dword ptr [ecx + 0x8c]
            add esp, 0x1c
            lea eax, [esp + 0x48]
            lea ecx, [esp + 0x18]
            push eax
            push ecx
            push offset v1db+0x20
            call BrMatrix4Mul34
            add esp, 0xc
            mov dword ptr [v1db+0x90], 1
    L00526e72:
            mov edx, dword ptr [esp + 0x90]
            push offset v1db+0x20
            lea eax, [esp + 8]
            push edx
            push eax
            call BrMatrix4ApplyP
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x1c]
            add esp, 0xc
            fnstsw ax
            test ah, 1
            jne L00526ea0
            mov esi, 0xffd0002
    L00526ea0:
            fld dword ptr [esp + 4]
            fld dword ptr [esp + 0x10]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00526ebb
            xor esi, 0x10001
    L00526ebb:
            fld dword ptr [esp + 8]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            jne L00526ed0
            xor esi, 0x40004
    L00526ed0:
            fld dword ptr [esp + 8]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00526ee3
            xor esi, 0x80008
    L00526ee3:
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            jne L00526ef8
            xor esi, 0x100010
    L00526ef8:
            fld dword ptr [esp + 0xc]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00526f0d
            xor esi, 0x200020
    L00526f0d:
            test esi, 0xfff
            jne L00526f6e
            fld dword ptr [esp + 4]
            fmul dword ptr [v1db+0x4f4]
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fdiv dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x8c]
            fadd dword ptr [v1db+0x4ec]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058b808]
            fxch st(2)
            _emit 0xd9
        _emit 0x18
            fmul dword ptr [v1db+0x4f8]
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fadd dword ptr [v1db+0x4f0]
            fstp dword ptr [eax + 4]
            fld dword ptr [gScreenZOffset]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [eax + 8]
    L00526f6e:
            mov eax, esi
            pop esi
            add esp, 0x84
            ret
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
