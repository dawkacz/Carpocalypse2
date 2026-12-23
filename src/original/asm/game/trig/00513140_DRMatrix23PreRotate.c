/* Original assembly of DRMatrix23PreRotate. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00513140
void C2_NAKED C2_HOOK_FASTCALL DRMatrix23PreRotate(br_matrix23* mat, br_angle rz) {
    __asm {
            push ecx
            mov word ptr [esp], dx
            push esi
            mov eax, dword ptr [esp + 4]
            mov esi, ecx
            and eax, 0xffff
            push edi
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            _emit 0xdc
        _emit 0x0d
        _emit 0x18
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            call _ftol
            mov ecx, eax
            test ecx, ecx
            jge L0051317c
            neg eax
            cdq
            mov edi, 0x168
            idiv edi
            mov eax, edi
            sub eax, edx
            jmp L00513186
    L0051317c:
            cdq
            mov edi, 0x168
            idiv edi
            mov eax, edx
    L00513186:
            cmp eax, 0x10e
            jle L005131a1
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L005131d1
    L005131a1:
            cmp eax, 0xb4
            jle L005131b3
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L005131d1
    L005131b3:
            cmp eax, 0x5a
            jle L005131ca
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L005131d1
    L005131ca:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L005131d1:
            test ecx, ecx
            mov eax, ecx
            jge L005131e7
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L005131f1
    L005131e7:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L005131f1:
            cmp eax, 0x10e
            jle L00513201
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L0051323c
    L00513201:
            cmp eax, 0xb4
            jle L0051321c
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L0051323c
    L0051321c:
            cmp eax, 0x5a
            jle L0051322c
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L0051323c
    L0051322c:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L0051323c:
            fst dword ptr [mat23tmp2]
            fld st(1)
            push esi
            push offset mat23tmp2
            fstp dword ptr [mat23tmp2+0x4]
            fxch st(1)
            fchs
            fstp dword ptr [mat23tmp2+0x8]
            push offset mat23tmp1
            mov dword ptr [mat23tmp2+0x10], 0
            fstp dword ptr [mat23tmp2+0xc]
            mov dword ptr [mat23tmp2+0x14], 0
            call BrMatrix23Mul
            add esp, 0xc
            push offset mat23tmp1
            push esi
            call BrMatrix23Copy
            add esp, 8
            pop edi
            pop esi
            pop ecx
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
    }
}
