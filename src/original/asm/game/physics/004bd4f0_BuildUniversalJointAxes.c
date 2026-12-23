/* Original assembly of BuildUniversalJointAxes. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bd4f0
extern void C2_NAKED C2_HOOK_FASTCALL BuildUniversalJointAxes(br_matrix34* pMatA, br_matrix34* pMatB, br_vector3* pChild0, br_vector3* pParent0, br_vector3* pChild1, br_vector3* pParent1, br_vector3* pAxis, br_vector3* pNormal) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            mov ecx, dword ptr [esp + 0x28]
            push edi
            lea eax, [esp + 0x10]
            push ebp
            push ecx
            mov esi, edx
            push eax
            call BrMatrix34ApplyV
            add esp, 0xc
            lea edx, [esp + 0x10]
            lea eax, [esp + 0x1c]
            push esi
            push edx
            push eax
            call BrMatrix34TApplyV
            mov ebx, dword ptr [esp + 0x3c]
            mov edi, dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x03
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            _emit 0xd9
        _emit 0x1f
            add esp, 0xc
            fadd dword ptr [ebx + 4]
            _emit 0xd9
        _emit 0x07
            fxch st(1)
            fstp dword ptr [edi + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            fld dword ptr [edi + 4]
            fstp dword ptr [esp + 0x2c]
            fst dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x40]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [edi + 8]
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_0058a7fc]
            fnstsw ax
            test ah, 0x41
            jne L004bd5b7
            fdivr qword ptr [gDOUBLE_0058a780]
            fld dword ptr [edi + 8]
            fld dword ptr [edi + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fxch st(1)
            fstp dword ptr [edi + 4]
            fstp dword ptr [edi + 8]
            fstp st(0)
            jmp L004bd5c7
    L004bd5b7:
            xor eax, eax
            mov dword ptr [edi], 0x3f800000
            fstp st(0)
            mov dword ptr [edi + 4], eax
            mov dword ptr [edi + 8], eax
    L004bd5c7:
            mov edx, dword ptr [esp + 0x34]
            push ebp
            lea ecx, [esp + 0x14]
            push edx
            push ecx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [esp + 0x10]
            push esi
            mov esi, dword ptr [esp + 0x40]
            push eax
            push esi
            call BrMatrix34TApplyV
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x0e
            fld dword ptr [esi + 4]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [edi + 4]
            fld dword ptr [edi + 4]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [edi + 8]
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            fsub st(0), st(1)
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            _emit 0xd8
        _emit 0x0f
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fxch st(2)
            _emit 0xd8
        _emit 0x2e
            fxch st(3)
            fst dword ptr [esp + 0x3c]
            fxch st(3)
            _emit 0xd9
        _emit 0x1e
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fstp dword ptr [esi + 4]
            fxch st(2)
            fstp dword ptr [esi + 8]
            fld dword ptr [ebx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0b
            fld dword ptr [ebx + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            add esp, 0xc
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(1)
            fadd st(0), st(0)
            pop edi
            fst dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x0b
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            _emit 0xd8
        _emit 0x2e
            fxch st(2)
            fstp st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fsub st(0), st(3)
            fxch st(1)
            fsub st(0), st(2)
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            pop esi
            pop ebp
            fstp st(0)
            fstp st(0)
            pop ebx
            add esp, 0x18
            ret 0x18
            nop
            nop
            nop
    }
}
