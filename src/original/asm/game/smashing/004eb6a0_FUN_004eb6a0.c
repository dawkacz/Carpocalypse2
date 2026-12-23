/* Original assembly of FUN_004eb6a0. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eb6a0
void C2_NAKED C2_HOOK_FASTCALL FUN_004eb6a0(br_matrix34* pMat) {
    __asm {
            sub esp, 0x10
            push esi
            push edi
            mov esi, ecx
            xor edi, edi
            push 0x3f800000
            mov dword ptr [esi + 0x24], edi
            mov dword ptr [esi + 0x28], edi
            mov dword ptr [esi + 0x2c], edi
            call FRandomPosNeg
            fstp dword ptr [esi + 0xc]
            push 0x3f800000
            call FRandomPosNeg
            fstp dword ptr [esi + 0x10]
            push 0x3f800000
            call FRandomPosNeg
            fstp dword ptr [esi + 0x14]
            push 0x3f800000
            call FRandomPosNeg
            fstp dword ptr [esi + 0x18]
            push 0x3f800000
            call FRandomPosNeg
            fstp dword ptr [esi + 0x1c]
            push 0x3f800000
            call FRandomPosNeg
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 8]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [esi + 0x20]
            fsqrt
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004eb77a
            fdivr qword ptr [gDouble_0058aec8]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esp + 8]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fxch st(1)
            fstp dword ptr [esi + 0x1c]
            fstp dword ptr [esi + 0x20]
            fstp st(0)
            jmp L004eb789
    L004eb77a:
            fstp st(0)
            mov dword ptr [esi + 0x18], 0x3f800000
            mov dword ptr [esi + 0x1c], edi
            mov dword ptr [esi + 0x20], edi
    L004eb789:
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fmul dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x1c]
            fmul dword ptr [esi + 0x14]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 8]
            fld dword ptr [esi + 0x1c]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x10]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [esp + 8]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0xc]
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            fstp dword ptr [esi + 8]
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004eb846
            fdivr qword ptr [gDouble_0058aec8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            jmp L004eb854
    L004eb846:
            fstp st(0)
            mov dword ptr [esi], 0x3f800000
            mov dword ptr [esi + 4], edi
            mov dword ptr [esi + 8], edi
    L004eb854:
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 8]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(3)
            fstp dword ptr [esi + 0xc]
            fld dword ptr [esi + 0xc]
            fld st(0)
            fmul st(0), st(1)
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 0x18]
            fxch st(4)
            fmulp st(5), st(0)
            fxch st(4)
            fsubp st(5), st(0)
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(3)
            fstp dword ptr [esi + 0x10]
            fld dword ptr [esi + 0x10]
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            fsubp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [esi + 0x14]
            fcomp qword ptr [gDouble_0058aed8]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004eb8e3
            push esi
            call BrMatrix34Identity
            add esp, 4
    L004eb8e3:
            pop edi
            pop esi
            add esp, 0x10
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
