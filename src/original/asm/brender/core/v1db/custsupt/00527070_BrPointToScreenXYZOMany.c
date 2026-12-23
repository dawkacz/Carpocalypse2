/* Original assembly of BrPointToScreenXYZOMany. custsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00527070
void C2_NAKED C2_HOOK_CDECL BrPointToScreenXYZOMany(br_vector3* screens, br_uint_32* outcodes, br_vector3* points, br_uint_32 npoints) {
    __asm {
            mov eax, dword ptr [v1db+0x90]
            sub esp, 0x84
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov esi, 0xfff0000
            jne L005270f5
            mov eax, dword ptr [v1db+0xc]
            push 0xee
            lea edx, [esp + 0x58]
            push 0x40
            mov ecx, dword ptr [eax]
            push edx
            lea edx, [esp + 0x1c]
            push edx
            push 0
            push 0x76
            push eax
            call dword ptr [ecx + 0x8c]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x1c
            lea edx, [esp + 0x24]
            mov ecx, dword ptr [eax]
            push 0xea
            push 0x30
            push edx
            lea edx, [esp + 0x1c]
            push edx
            push 0
            push 0x76
            push eax
            call dword ptr [ecx + 0x8c]
            add esp, 0x1c
            lea eax, [esp + 0x54]
            lea ecx, [esp + 0x24]
            push eax
            push ecx
            push offset v1db+0x20
            call BrMatrix4Mul34
            add esp, 0xc
            mov dword ptr [v1db+0x90], 1
    L005270f5:
            mov eax, dword ptr [esp + 0xa4]
            test eax, eax
            jbe L00527226
            mov ebp, dword ptr [esp + 0xa0]
            mov edi, dword ptr [esp + 0x9c]
            mov ebx, dword ptr [esp + 0x98]
            mov dword ptr [esp + 0x10], eax
    L0052711d:
            push offset v1db+0x20
            lea edx, [esp + 0x18]
            push ebp
            push edx
            call BrMatrix4ApplyP
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x2c]
            add esp, 0xc
            fnstsw ax
            test ah, 1
            jne L00527145
            xor esi, 0x20002
    L00527145:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x20]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00527160
            xor esi, 0x10001
    L00527160:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 1
            jne L00527175
            xor esi, 0x40004
    L00527175:
            fld dword ptr [esp + 0x18]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00527188
            xor esi, 0x80008
    L00527188:
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 1
            jne L0052719d
            xor esi, 0x100010
    L0052719d:
            fld dword ptr [esp + 0x1c]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L005271b2
            xor esi, 0x200020
    L005271b2:
            test esi, 0xfff
            mov dword ptr [edi], esi
            jne L0052720e
            fld dword ptr [esp + 0x14]
            fmul dword ptr [v1db+0x4f4]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fdiv dword ptr [esp + 0x20]
            fadd dword ptr [v1db+0x4ec]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058b808]
            fxch st(2)
            _emit 0xd9
        _emit 0x1b
            fmul dword ptr [v1db+0x4f8]
            fxch st(1)
            fdiv dword ptr [esp + 0x20]
            fxch st(1)
            fdiv dword ptr [esp + 0x20]
            fadd dword ptr [v1db+0x4f0]
            fstp dword ptr [ebx + 4]
            fld dword ptr [gScreenZOffset]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ebx + 8]
    L0052720e:
            mov eax, dword ptr [esp + 0x10]
            add ebx, 0xc
            add ebp, 0xc
            add edi, 4
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L0052711d
    L00527226:
            pop edi
            pop esi
            pop ebp
            pop ebx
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
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
