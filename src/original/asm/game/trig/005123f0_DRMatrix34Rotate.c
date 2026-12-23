/* Original assembly of DRMatrix34Rotate. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005123f0
void C2_NAKED C2_HOOK_FASTCALL DRMatrix34Rotate(br_matrix34* mat, br_angle r, br_vector3* a) {
    __asm {
            sub esp, 0x14
            mov word ptr [esp + 0x10], dx
            push ebx
            mov eax, dword ptr [esp + 0x14]
            push esi
            and eax, 0xffff
            mov esi, ecx
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            _emit 0xdc
        _emit 0x0d
        _emit 0x18
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            call _ftol
            mov ecx, eax
            test ecx, ecx
            jge L0051242e
            neg eax
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, ebx
            sub eax, edx
            jmp L00512438
    L0051242e:
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, edx
    L00512438:
            cmp eax, 0x10e
            jle L00512453
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L00512483
    L00512453:
            cmp eax, 0xb4
            jle L00512465
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L00512483
    L00512465:
            cmp eax, 0x5a
            jle L0051247c
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L00512483
    L0051247c:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L00512483:
            fstp dword ptr [esp + 0x10]
            test ecx, ecx
            mov eax, ecx
            jge L0051249d
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L005124a7
    L0051249d:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L005124a7:
            cmp eax, 0x10e
            jle L005124b7
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L005124f2
    L005124b7:
            cmp eax, 0xb4
            jle L005124d2
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L005124f2
    L005124d2:
            cmp eax, 0x5a
            jle L005124e2
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L005124f2
    L005124e2:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L005124f2:
            _emit 0xd9
        _emit 0x05
        _emit 0x2c
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 8]
            _emit 0xd8
        _emit 0x08
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [eax + 4]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x20]
            fxch st(2)
            fsub dword ptr [esp + 0x14]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fxch st(2)
            fsub dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fxch st(3)
            fadd dword ptr [esp + 0xc]
            fld dword ptr [eax + 8]
            fmul dword ptr [eax + 4]
            fmul dword ptr [esp + 8]
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fxch st(3)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi + 0xc]
            fld dword ptr [eax + 4]
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esi + 0x14]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fstp dword ptr [esi + 0x10]
            fld dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [esi + 0x1c]
            fld dword ptr [eax + 8]
            fld st(0)
            fmul st(0), st(1)
            mov dword ptr [esi + 0x2c], 0
            mov dword ptr [esi + 0x28], 0
            mov dword ptr [esi + 0x24], 0
            fmul dword ptr [esp + 8]
            fadd dword ptr [esp + 0xc]
            fstp dword ptr [esi + 0x20]
            pop esi
            pop ebx
            fstp st(0)
            add esp, 0x14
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
            nop
            nop
            nop
            nop
    }
}
