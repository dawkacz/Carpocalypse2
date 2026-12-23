/* Original assembly of BrZsPrimitiveBucketSelect. otable.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005263f0
br_uint_16 C2_NAKED C2_HOOK_CDECL BrZsPrimitiveBucketSelect(br_scalar* z, br_uint_16 type, br_scalar min_z, br_scalar max_z, br_uint_16 size, br_uint_16 sort_type) {
    __asm {
            mov eax, dword ptr [esp + 8]
            push esi
            and eax, 0xffff
            sub eax, 0xd1
            je L005264d9
            sub eax, 0x39
            je L00526490
            dec eax
            jne L005264e1
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 8]
            and eax, 0xffff
            _emit 0xd9
        _emit 0x01
            dec eax
            je L00526480
            dec eax
            je L0052645c
            dec eax
            jne L005264e5
            fld dword ptr [ecx + 4]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L00526442
            fstp st(0)
            fld dword ptr [ecx + 4]
    L00526442:
            fld dword ptr [ecx + 8]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L005264e5
            fstp st(0)
            fld dword ptr [ecx + 8]
            jmp L005264e5
    L0052645c:
            fld dword ptr [ecx + 4]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0052646d
            fstp st(0)
            fld dword ptr [ecx + 4]
    L0052646d:
            fld dword ptr [ecx + 8]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L005264e5
            fstp st(0)
            fld dword ptr [ecx + 8]
            jmp L005264e5
    L00526480:
            fld dword ptr [ecx + 8]
            fadd dword ptr [ecx + 4]
            faddp st(1), st(0)
            fmul dword ptr [gMatchFloat_0058b7e8]
            jmp L005264e5
    L00526490:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 8]
            and eax, 0xffff
            _emit 0xd9
        _emit 0x01
            dec eax
            je L005264ce
            dec eax
            je L005264bb
            dec eax
            jne L005264e5
            fld dword ptr [ecx + 4]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L005264e5
            fstp st(0)
            fld dword ptr [ecx + 4]
            jmp L005264e5
    L005264bb:
            fld dword ptr [ecx + 4]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L005264e5
            fstp st(0)
            fld dword ptr [ecx + 4]
            jmp L005264e5
    L005264ce:
            fadd dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x0d
        _emit 0xec
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            jmp L005264e5
    L005264d9:
            mov eax, dword ptr [esp + 8]
            _emit 0xd9
        _emit 0x00
            jmp L005264e5
    L005264e1:
            fld dword ptr [esp + 8]
    L005264e5:
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x15
        _emit 0xf0
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L00526518
            mov ecx, esi
            and ecx, 0xffff
            mov dword ptr [esp + 8], ecx
            fild dword ptr [esp + 8]
            fdiv st(0), st(1)
            fstp dword ptr [esp + 8]
            fstp st(0)
            jmp L00526522
    L00526518:
            fstp st(0)
            mov dword ptr [esp + 8], 0x447a0000
    L00526522:
            fsub dword ptr [esp + 0x10]
            fcom dword ptr [gMatchData_0058b7f8]
            fnstsw ax
            test ah, 1
            je L0052653b
            fstp st(0)
            fld dword ptr [gMatchData_0058b7f8]
    L0052653b:
            fld dword ptr [esp + 8]
            fmul st(0), st(1)
            call _ftol
            cmp ax, si
            fstp st(0)
            jb L00526550
            lea eax, [esi - 1]
    L00526550:
            pop esi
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
    }
}
