/* Original assembly of SetOrderTableBounds. otable.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00526600
void C2_NAKED C2_HOOK_STDCALL SetOrderTableBounds(br_bounds* bounds, br_order_table* order_table) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0xc]
            push esi
            push edi
            mov eax, dword ptr [ebx + 0x1c]
            test al, 1
            jne L00526619
            test al, 2
            je L0052667b
            cmp word ptr [ebx + 0x22], 1
            jne L0052667b
    L00526619:
            mov edi, dword ptr [esp + 0x10]
            push offset v1db+0x20
            lea esi, [edi + 0xc]
            call BrModelToScreenQuery
            fld dword ptr [v1db+0x5c]
            add esp, 4
            mov ecx, esi
            fld st(0)
            mov edx, offset v1db+0x2c
            sub edi, esi
    L0052663e:
            _emit 0xd9
        _emit 0x02
            fcom dword ptr [gMatchData_0058b7f8]
            fnstsw ax
            test ah, 0x41
            jne L00526654
            fld dword ptr [edi + ecx]
            _emit 0xd9
        _emit 0x01
            jmp L00526659
    L00526654:
            _emit 0xd9
        _emit 0x01
            fld dword ptr [edi + ecx]
    L00526659:
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(4), st(0)
            add edx, 0x10
            add ecx, 4
            faddp st(2), st(0)
            cmp edx, offset v1db+0x5c
            fstp st(0)
            jb L0052663e
            fstp dword ptr [ebx + 0xc]
            fstp dword ptr [ebx + 0x10]
    L0052667b:
            fld dword ptr [ebx + 0x10]
            fsub dword ptr [ebx + 0xc]
            fst dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x1d
        _emit 0xf0
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L005266a9
            xor eax, eax
            mov ax, word ptr [ebx + 4]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x14]
            fstp dword ptr [ebx + 0x18]
            jmp L005266b0
    L005266a9:
            mov dword ptr [ebx + 0x18], 0x447a0000
    L005266b0:
            mov eax, dword ptr [ebx + 0x1c]
            test al, 8
            je L005266c3
            mov ecx, dword ptr [ebx + 0xc]
            mov dword ptr [ebx + 0x14], ecx
            pop edi
            pop esi
            pop ebx
            ret 8
    L005266c3:
            test al, 0x10
            je L005266d3
            mov edx, dword ptr [ebx + 0x10]
            mov dword ptr [ebx + 0x14], edx
            pop edi
            pop esi
            pop ebx
            ret 8
    L005266d3:
            test al, 0x20
            je L005266e7
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x0d
        _emit 0xec
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fadd dword ptr [ebx + 0xc]
            fstp dword ptr [ebx + 0x14]
    L005266e7:
            pop edi
            pop esi
            pop ebx
            ret 8
            nop
            nop
            nop
    }
}
