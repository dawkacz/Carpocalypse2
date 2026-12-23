/* Original assembly of StaticCacheUpdate_PerModel. setup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00543a80
void C2_NAKED C2_HOOK_STDCALL StaticCacheUpdate_PerModel(br_soft_renderer* self) {
    __asm {
            mov eax, dword ptr [scache+0x4a0]
            sub esp, 0x40
            test eax, eax
            push esi
            mov esi, dword ptr [esp + 0x48]
            jne L00543ab1
            lea eax, [esi + 0x4ac]
            push eax
            push offset scache+0x40
            call BrMatrix34Inverse
            fstp st(0)
            add esp, 8
            mov dword ptr [scache+0x4a0], 1
    L00543ab1:
            mov eax, dword ptr [scache+0x4a4]
            test eax, eax
            jne L00543adf
            lea ecx, [esi + 0x4dc]
            lea edx, [esi + 0x4ac]
            push ecx
            push edx
            push offset scache
            call BrMatrix4Mul34
            add esp, 0xc
            mov dword ptr [scache+0x4a4], 1
    L00543adf:
            mov eax, dword ptr [esi + 0x54c]
            cmp eax, 0xed
            mov eax, dword ptr [esi + 0x550]
            jne L00543be8
            cmp eax, 0xf1
            jne L00543bbe
            fld dword ptr [esi + 0x4b0]
            fld dword ptr [esi + 0x4ac]
            fld dword ptr [esi + 0x4d4]
            fld dword ptr [esi + 0x4d0]
            fld dword ptr [esi + 0x4b4]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x4d8]
            fld dword ptr [gMatchFloat_0058c8e8]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fchs
            fstp dword ptr [scache+0xf4]
            fld dword ptr [esi + 0x4bc]
            fld dword ptr [esi + 0x4d4]
            fld dword ptr [esi + 0x4c0]
            fld dword ptr [esi + 0x4d8]
            fld dword ptr [esi + 0x4b8]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x4d0]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [scache+0xf8]
            fld dword ptr [esi + 0x4c4]
            fld dword ptr [esi + 0x4d0]
            fld dword ptr [esi + 0x4cc]
            fld dword ptr [esi + 0x4d8]
            fld dword ptr [esi + 0x4c8]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x4d4]
            fxch st(2)
            fstp dword ptr [scache+0x100]
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [scache+0xfc]
            jmp L00543caa
    L00543bbe:
            cmp eax, 0xf2
            jne L00543c55
            mov eax, dword ptr [esi + 0x4b4]
            mov dword ptr [scache+0xf4], eax
            mov ecx, dword ptr [esi + 0x4c0]
            mov dword ptr [scache+0xf8], ecx
            mov edx, dword ptr [esi + 0x4cc]
            jmp L00543c43
    L00543be8:
            cmp eax, 0xf1
            jne L00543c20
            mov eax, dword ptr [scache+0x64]
            mov ecx, dword ptr [scache+0x68]
            mov edx, dword ptr [scache+0x6c]
            mov dword ptr [scache+0xf4], eax
            mov dword ptr [scache+0xf8], ecx
            mov dword ptr [scache+0xfc], edx
            mov dword ptr [scache+0x100], 0x3f800000
            jmp L00543caa
    L00543c20:
            cmp eax, 0xf2
            jne L00543c55
            mov eax, dword ptr [scache+0x58]
            mov ecx, dword ptr [scache+0x5c]
            mov edx, dword ptr [scache+0x60]
            mov dword ptr [scache+0xf4], eax
            mov dword ptr [scache+0xf8], ecx
    L00543c43:
            mov dword ptr [scache+0xfc], edx
            mov dword ptr [scache+0x100], 0
            jmp L00543caa
    L00543c55:
            lea eax, [esi + 0x4dc]
            lea ecx, [esi + 0x4ac]
            push eax
            push ecx
            push offset scache
            call BrMatrix4Mul34
            add esp, 0xc
            lea edx, [esp + 4]
            push offset scache
            push edx
            call BrMatrix4Inverse
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x34]
            mov dword ptr [scache+0xf4], eax
            mov eax, dword ptr [esp + 0x38]
            add esp, 8
            fstp st(0)
            mov dword ptr [scache+0xf8], ecx
            mov dword ptr [scache+0xfc], edx
            mov dword ptr [scache+0x100], eax
    L00543caa:
            fld dword ptr [scache+0xf8]
            fld dword ptr [scache+0xf4]
            fmul dword ptr [scache+0xf4]
            fld dword ptr [scache+0xfc]
            fxch st(2)
            fmul dword ptr [scache+0xf8]
            fxch st(2)
            fmul dword ptr [scache+0xfc]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058c8f0]
            fnstsw ax
            test ah, 0x41
            jne L00543d23
            fdivr qword ptr [gMatchDouble_0058c8f8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [scache+0xf4]
            fxch st(1)
            fmul dword ptr [scache+0xf8]
            fxch st(2)
            fmul dword ptr [scache+0xfc]
            fxch st(1)
            fstp dword ptr [scache+0x104]
            fxch st(1)
            fstp dword ptr [scache+0x108]
            fstp dword ptr [scache+0x10c]
            jmp L00543d43
    L00543d23:
            fstp st(0)
            mov dword ptr [scache+0x104], 0x3f800000
            mov dword ptr [scache+0x108], 0
            mov dword ptr [scache+0x10c], 0
    L00543d43:
            cmp dword ptr [esi + 0x554], 0xf6
            je L00543d6a
            lea ecx, [esi + 0x51c]
            lea edx, [esi + 0x4ac]
            push ecx
            push edx
            push offset scache+0x70
            call BrMatrix34Mul
            add esp, 0xc
    L00543d6a:
            push esi
            call ActiveLightsUpdate
            pop esi
            add esp, 0x40
            ret 4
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
