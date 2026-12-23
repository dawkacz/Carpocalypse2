/* Original assembly of SetObjectNetworkStuff. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049c630
int C2_NAKED C2_HOOK_FASTCALL SetObjectNetworkStuff(const tU8* pBuffer, tPhysics_object* pObject, int pMode) {
    __asm {
            sub esp, 0x2c
            push ebp
            push esi
            mov esi, edx
            xor ebp, ebp
            push edi
            cmp esi, ebp
            mov edi, ecx
            jne L0049c695
            mov al, byte ptr [edi]
            and eax, 0xf
            cmp eax, 4
            ja L0049c67b
            jmp dword ptr [eax*4 + 0x49cad4]
            mov eax, 0x28
            pop edi
            pop esi
            pop ebp
            add esp, 0x2c
            ret 4
            mov eax, 0xc
            pop edi
            pop esi
            pop ebp
            add esp, 0x2c
            ret 4
            mov eax, 0x10
            pop edi
            pop esi
            pop ebp
            add esp, 0x2c
            ret 4
    L0049c67b:
            mov edx, 0x659d18
            mov ecx, 9
            call PhysicsError
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x2c
            ret 4
    L0049c695:
            mov eax, dword ptr [esp + 0x3c]
            push ebx
            cmp eax, 1
            jne L0049c6b9
            mov ebx, dword ptr [esi]
            mov eax, dword ptr [esi + 0x228]
            add ebx, 0x2c
            cmp eax, ebp
            je L0049c6d4
            mov eax, dword ptr [eax]
            add eax, 0x2c
            mov dword ptr [esp + 0x10], eax
            jmp L0049c6d8
    L0049c6b9:
            mov eax, dword ptr [esi + 0x228]
            lea ebx, [esi + 0x8c]
            cmp eax, ebp
            je L0049c6d4
            add eax, 0x8c
            mov dword ptr [esp + 0x10], eax
            jmp L0049c6d8
    L0049c6d4:
            mov dword ptr [esp + 0x10], ebp
    L0049c6d8:
            mov al, byte ptr [edi]
            and eax, 0xf
            cmp eax, 4
            ja L0049ca9f
            jmp dword ptr [eax*4 + 0x49cae8]
            lea ecx, [esi + 0x74]
            lea eax, [edi + 2]
            mov edx, 3
    L0049c6f8:
            xor ebp, ebp
            add ecx, 4
            mov bp, word ptr [eax]
            add eax, 2
            mov dword ptr [esp + 0x10], ebp
            dec edx
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gFLOAT_0058a40c]
            fmul dword ptr [gFLOAT_0058a420]
            fsub dword ptr [gFLOAT_0058a414]
            fstp dword ptr [ecx - 4]
            jne L0049c6f8
            mov eax, dword ptr [edi + 8]
            mov dword ptr [esi + 0x68], eax
            mov ecx, dword ptr [edi + 0xc]
            mov dword ptr [esi + 0x6c], ecx
            mov edx, dword ptr [edi + 0x10]
            xor eax, eax
            mov dword ptr [esi + 0x70], edx
            mov ax, word ptr [edi + 0x14]
            xor edx, edx
            mov dx, word ptr [edi + 0x16]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            xor eax, eax
            mov dword ptr [esp + 0x14], edx
            mov ax, word ptr [edi + 0x18]
            xor edx, edx
            fild dword ptr [esp + 0x14]
            mov dx, word ptr [edi + 0x1a]
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x18], edx
            lea ecx, [esp + 0x2c]
            fild dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            lea eax, [esp + 0x2c]
            push ecx
            fstp dword ptr [esp + 0x38]
            push eax
            fstp dword ptr [esp + 0x40]
            call BrQuatNormalise
            add esp, 8
            lea ecx, [esp + 0x2c]
            push ecx
            push ebx
            call BrQuatToMatrix34
            mov edx, dword ptr [edi + 0x1c]
            add esp, 8
            mov dword ptr [ebx + 0x24], edx
            mov eax, dword ptr [edi + 0x20]
            mov dword ptr [ebx + 0x28], eax
            mov ecx, dword ptr [edi + 0x24]
            mov dword ptr [ebx + 0x2c], ecx
            mov edi, 0x28
            jmp L0049cab2
            lea edx, [esp + 0x2c]
            xor ecx, ecx
            mov cx, word ptr [edi + 4]
            push edx
            xor edx, edx
            mov dword ptr [esp + 0x1c], ecx
            mov dx, word ptr [edi + 6]
            xor ecx, ecx
            mov cx, word ptr [edi + 8]
            mov dword ptr [esp + 0x18], edx
            fild dword ptr [esp + 0x1c]
            fild dword ptr [esp + 0x18]
            xor edx, edx
            mov dword ptr [esp + 0x20], ecx
            mov dx, word ptr [edi + 0xa]
            lea eax, [esp + 0x30]
            fild dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x20], edx
            push eax
            fild dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            call BrQuatNormalise
            add esp, 8
            lea eax, [esp + 0x2c]
            push eax
            push ebx
            call BrQuatToMatrix34
            mov ecx, dword ptr [esi + 0x228]
            mov eax, dword ptr [esp + 0x18]
            add esp, 8
            add ecx, 0x74
            lea edx, [esp + 0x20]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea ecx, [esp + 0x20]
            lea ebp, [esi + 0x74]
            push ebx
            push ecx
            push ebp
            call BrMatrix34TApplyV
            mov eax, dword ptr [esi + 0x188]
            xor edx, edx
            mov dx, word ptr [edi + 2]
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x28], edx
            add esp, 0xc
            fild dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [esi + 0x78]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fmul dword ptr [gFLOAT_0058a420]
            push ecx
            mov edx, ebx
            fsub dword ptr [gFLOAT_0058a414]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [eax + 0x38]
            fxch st(4)
            fmulp st(3), st(0)
            fmul dword ptr [eax + 0x40]
            faddp st(2), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fld dword ptr [eax + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            mov ecx, esi
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(1)
            fld dword ptr [esp + 0x24]
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x40]
            fmul st(0), st(2)
            fld dword ptr [esp + 0x28]
            fadd dword ptr [esi + 0x78]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fadd dword ptr [esi + 0x7c]
            fxch st(2)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fstp dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x7c]
            fstp st(0)
            call FUN_0049cb00
            mov edi, 0xc
            jmp L0049cab2
            lea ecx, [esi + 0x74]
            lea eax, [edi + 2]
            mov edx, 3
    L0049c9a1:
            xor ebp, ebp
            add ecx, 4
            mov bp, word ptr [eax]
            add eax, 2
            mov dword ptr [esp + 0x1c], ebp
            dec edx
            fild dword ptr [esp + 0x1c]
            fmul dword ptr [gFLOAT_0058a40c]
            fmul dword ptr [gFLOAT_0058a420]
            fsub dword ptr [gFLOAT_0058a414]
            fstp dword ptr [ecx - 4]
            jne L0049c9a1
            add edi, 8
            lea edx, [esp + 0x2c]
            xor ecx, ecx
            push edx
            mov cx, word ptr [edi]
            xor edx, edx
            mov dx, word ptr [edi + 2]
            mov dword ptr [esp + 0x20], ecx
            fild dword ptr [esp + 0x20]
            xor ecx, ecx
            mov dword ptr [esp + 0x1c], edx
            mov cx, word ptr [edi + 4]
            xor edx, edx
            mov dx, word ptr [edi + 6]
            mov dword ptr [esp + 0x18], ecx
            fild dword ptr [esp + 0x1c]
            fild dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x20], edx
            lea eax, [esp + 0x30]
            fild dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            push eax
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            call BrQuatNormalise
            add esp, 8
            lea eax, [esp + 0x2c]
            push eax
            push ebx
            call BrQuatToMatrix34
            mov eax, dword ptr [esp + 0x18]
            add esp, 8
            mov edx, ebx
            mov ecx, esi
            push eax
            call FUN_0049cb00
            mov edi, 0x10
            jmp L0049cab2
    L0049ca9f:
            mov edx, 0x659d18
            mov ecx, 9
            call PhysicsError
            mov edi, dword ptr [esp + 0x40]
    L0049cab2:
            cmp dword ptr [esp + 0x40], 2
            jne L0049cac8
            mov ecx, dword ptr [esi]
            push ebx
            add ecx, 0x2c
            push ecx
            call BrMatrix34Copy
            add esp, 8
    L0049cac8:
            mov eax, edi
            pop ebx
            pop edi
            pop esi
            pop ebp
            add esp, 0x2c
            ret 4
            _emit 0x51
            _emit 0xc6
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xc6
            _emit 0x49
            _emit 0x00
            _emit 0x6d
            _emit 0xc6
            _emit 0x49
            _emit 0x00
            _emit 0x6d
            _emit 0xc6
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xc6
            _emit 0x49
            _emit 0x00
            _emit 0xed
            _emit 0xc6
            _emit 0x49
            _emit 0x00
            _emit 0x0d
            _emit 0xc8
            _emit 0x49
            _emit 0x00
            _emit 0x96
            _emit 0xc9
            _emit 0x49
            _emit 0x00
            _emit 0x96
            _emit 0xc9
            _emit 0x49
            _emit 0x00
            _emit 0x0d
            _emit 0xc8
            _emit 0x49
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
