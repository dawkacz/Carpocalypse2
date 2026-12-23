/* Original assembly of ApplyInitialMovement. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eb180
void C2_NAKED C2_HOOK_FASTCALL ApplyInitialMovement(undefined4* pArg1, br_vector3* pArg2, br_vector3* pArg3, br_vector3* pArg4, float pArg5, br_vector3* pArg6, br_vector3* pArg7, br_vector3* pArg8) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov ebx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x30]
            fld dword ptr [edi + 8]
            _emit 0xd8
        _emit 0x0a
            test ecx, ecx
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [edx + 4]
            fmul dword ptr [edi + 8]
            fstp dword ptr [ebx + 4]
            fld dword ptr [edx + 8]
            fmul dword ptr [edi + 8]
            fstp dword ptr [ebx + 8]
            je L004eb29c
            mov edx, dword ptr [esp + 0x34]
            test edx, edx
            je L004eb29c
            _emit 0xd9
        _emit 0x07
            fst dword ptr [esp + 0x30]
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x40
            jne L004eb29c
            fld dword ptr [edi + 4]
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x40
            jne L004eb29c
            fld dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x22
            fxch st(1)
            fsub dword ptr [edx + 4]
            fld dword ptr [ecx + 8]
            fsub dword ptr [edx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            push eax
            push ecx
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x28]
            call FRandomBetween
            mov edx, dword ptr [edi + 4]
            mov eax, dword ptr [edi]
            fdiv dword ptr [esp + 0x20]
            push edx
            push eax
            fmul dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            call FRandomBetween
            mov ecx, dword ptr [edi + 4]
            mov edx, dword ptr [edi]
            fdiv dword ptr [esp + 0x20]
            push ecx
            push edx
            fmul dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
            call FRandomBetween
            fdiv dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fadd dword ptr [ebx + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x1b
            fstp dword ptr [ebx + 4]
            fstp dword ptr [ebx + 8]
    L004eb29c:
            mov ebp, dword ptr [esp + 0x24]
            mov esi, ebx
            sub ebp, ebx
            mov dword ptr [esp + 0x20], 3
    L004eb2ac:
            mov eax, dword ptr [edi + 0xc]
            push eax
            call FRandomPosNeg
            _emit 0xd8
        _emit 0x06
            push 0x3f800000
            push 0
            fmul dword ptr [esp + 0x30]
            _emit 0xd9
        _emit 0x1e
            call FRandomBetween
            fstp dword ptr [ebp + esi]
            mov eax, dword ptr [esp + 0x20]
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x20], eax
            jne L004eb2ac
            mov ecx, dword ptr [edi + 0x10]
            xor ebp, ebp
            push ecx
            push ebp
            call FRandomBetween
            fadd dword ptr [ebx + 4]
            mov ecx, dword ptr [esp + 0x2c]
            fstp dword ptr [ebx + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004eb35e
            fdivr qword ptr [gDouble_0058aec8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fstp st(0)
            jmp L004eb378
    L004eb35e:
            fstp st(0)
            mov dword ptr [esp + 0x10], 0x3f800000
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x18], 0
    L004eb378:
            mov edx, dword ptr [edi + 0x14]
            push edx
            push ebp
            call FRandomBetween
            mov eax, dword ptr [edi + 0x14]
            fmul dword ptr [esp + 0x10]
            push eax
            push ebp
            fstp dword ptr [esp + 0x18]
            call FRandomBetween
            mov ecx, dword ptr [edi + 0x14]
            fmul dword ptr [esp + 0x14]
            push ecx
            push ebp
            fstp dword ptr [esp + 0x1c]
            call FRandomBetween
            fmul dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fadd dword ptr [ebx + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x1b
            mov esi, dword ptr [esp + 0x24]
            fstp dword ptr [ebx + 4]
            fstp dword ptr [ebx + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004eb43d
            fdivr qword ptr [gDouble_0058aec8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            fstp st(0)
            jmp L004eb44b
    L004eb43d:
            fstp st(0)
            mov dword ptr [esi], 0x3f800000
            mov dword ptr [esi + 4], ebp
            mov dword ptr [esi + 8], ebp
    L004eb44b:
            fld dword ptr [esp + 0x28]
            fmul dword ptr [edi + 0x18]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomPosNeg
            _emit 0xd8
        _emit 0x0e
            fld dword ptr [esp + 0x28]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            push ecx
            fmul dword ptr [edi + 0x18]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomPosNeg
            fmul dword ptr [esi + 4]
            fld dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esi + 4]
            push ecx
            fmul dword ptr [edi + 0x18]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomPosNeg
            fmul dword ptr [esi + 8]
            pop edi
            fstp dword ptr [esi + 8]
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
