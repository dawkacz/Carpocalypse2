/* Original assembly of ActiveLightsUpdate. setup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00544060
void C2_NAKED C2_HOOK_STDCALL ActiveLightsUpdate(br_soft_renderer* self) {
    __asm {
            push ecx
            mov eax, dword ptr [scache+0x498]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov esi, offset scache+0x118
            mov dword ptr [esp + 0x10], ebx
            jle L005442ca
            mov ebp, dword ptr [esp + 0x18]
    L00544081:
            mov eax, dword ptr [esi]
            add eax, 0xffffff30
            cmp eax, 0xe2
            ja L005442b0
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x5443b8]
            jmp dword ptr [ecx*4 + 0x5443a4]
            mov edx, dword ptr [esi + 0x34]
            lea eax, [ebp + 0x4ac]
            add edx, 0x14
            lea edi, [esi + 0x10]
            push eax
            push edx
            push edi
            call BrMatrix34TApplyV
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            add esp, 0xc
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058c8f0]
            fnstsw ax
            test ah, 0x41
            jne L00544129
            fdivr qword ptr [gMatchDouble_0058c8f8]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fxch st(1)
            fstp dword ptr [esi + 0x14]
            fstp dword ptr [esi + 0x18]
            fstp st(0)
            jmp L00544137
    L00544129:
            fstp st(0)
            mov dword ptr [edi], 0x3f800000
            mov dword ptr [esi + 0x14], ebx
            mov dword ptr [esi + 0x18], ebx
    L00544137:
            fld dword ptr [scache+0x104]
            _emit 0xd8
        _emit 0x07
            fstp dword ptr [esi + 0x1c]
            fld dword ptr [scache+0x108]
            fadd dword ptr [esi + 0x14]
            fstp dword ptr [esi + 0x20]
            fld dword ptr [scache+0x10c]
            fadd dword ptr [esi + 0x18]
            fstp dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058c8f0]
            fnstsw ax
            test ah, 0x41
            jne L005441ca
            fdivr qword ptr [gMatchDouble_0058c8f8]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x24]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x1c]
            fxch st(1)
            fstp dword ptr [esi + 0x20]
            fstp dword ptr [esi + 0x24]
            fstp st(0)
            jmp L005441d9
    L005441ca:
            fstp st(0)
            mov dword ptr [esi + 0x1c], 0x3f800000
            mov dword ptr [esi + 0x20], ebx
            mov dword ptr [esi + 0x24], ebx
    L005441d9:
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x28]
            fxch st(5)
            fmulp st(2), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fxch st(2)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fstp dword ptr [esi + 0x14]
            fstp dword ptr [esi + 0x18]
            jmp L005442b0
            mov ecx, dword ptr [esi + 0x34]
            lea edx, [ebp + 0x4ac]
            add ecx, 0x14
            lea edi, [esi + 0x10]
            push edx
            push ecx
            push edi
            call BrMatrix34TApplyV
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            add esp, 0xc
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058c8f0]
            fnstsw ax
            test ah, 0x41
            jne L0054428a
            fdivr qword ptr [gMatchDouble_0058c8f8]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fxch st(1)
            fstp dword ptr [esi + 0x14]
            fstp dword ptr [esi + 0x18]
            fstp st(0)
            jmp L00544298
    L0054428a:
            fstp st(0)
            mov dword ptr [edi], 0x3f800000
            mov dword ptr [esi + 0x14], ebx
            mov dword ptr [esi + 0x18], ebx
    L00544298:
            mov eax, dword ptr [esi + 0x34]
            push offset scache+0x40
            add eax, 8
            lea ecx, [esi + 4]
            push eax
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
    L005442b0:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [scache+0x498]
            inc eax
            add esi, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L00544081
    L005442ca:
            mov eax, dword ptr [scache+0x49c]
            xor edx, edx
            cmp eax, ebx
            jle L0054439b
            lea ecx, [esi + 0x1c]
    L005442dc:
            cmp dword ptr [esi], 0xd0
            jne L00544387
            mov eax, dword ptr [ecx + 0x18]
            mov edi, ecx
            add eax, 0x14
            mov ebp, dword ptr [eax]
            mov dword ptr [edi], ebp
            mov ebp, dword ptr [eax + 4]
            mov dword ptr [edi + 4], ebp
            mov eax, dword ptr [eax + 8]
            mov dword ptr [edi + 8], eax
            fld dword ptr [ecx + 8]
            fsub dword ptr [gMatchFloat_0058c900]
            fstp dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058c8f0]
            fnstsw ax
            test ah, 0x41
            jne L00544379
            fdivr qword ptr [gMatchDouble_0058c8f8]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            jmp L00544387
    L00544379:
            fstp st(0)
            mov dword ptr [ecx], 0x3f800000
            mov dword ptr [ecx + 4], ebx
            mov dword ptr [ecx + 8], ebx
    L00544387:
            mov eax, dword ptr [scache+0x49c]
            inc edx
            add esi, 0x38
            add ecx, 0x38
            cmp edx, eax
            jl L005442dc
    L0054439b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
            nop
            _emit 0xa2
            _emit 0x40
            _emit 0x54
            _emit 0x00
            _emit 0x98
            _emit 0x42
            _emit 0x54
            _emit 0x00
            _emit 0x03
            _emit 0x42
            _emit 0x54
            _emit 0x00
            _emit 0x98
            _emit 0x42
            _emit 0x54
            _emit 0x00
            _emit 0xb0
            _emit 0x42
            _emit 0x54
            _emit 0x00
            _emit 0x00
            _emit 0x01
            _emit 0x02
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x03
            _emit 0x03
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
