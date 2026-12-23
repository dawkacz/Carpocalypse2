/* Original assembly of BrQuatSlerp. quat.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005357c0
C2_NAKED br_quat* C2_HOOK_CDECL BrQuatSlerp(br_quat* q, const br_quat* l, const br_quat* r, br_scalar a, br_int_16 spins) {
    __asm {
            sub esp, 0x10
            mov ecx, dword ptr [esp + 0x1c]
            push esi
            mov esi, dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 8]
            fld dword ptr [esi + 8]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [esi + 0xc]
            fld dword ptr [ecx + 4]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fmul dword ptr [esi + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058b920]
            fnstsw ax
            test ah, 1
            je L00535834
            _emit 0xd9
        _emit 0x01
            fchs
            fstp dword ptr [esp + 4]
            fld dword ptr [ecx + 4]
            fchs
            fstp dword ptr [esp + 8]
            fld dword ptr [ecx + 8]
            fchs
            fstp dword ptr [esp + 0xc]
            fld dword ptr [ecx + 0xc]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x1c]
            fchs
            fstp dword ptr [esp + 0x1c]
            jmp L0053584f
    L00535834:
            fld dword ptr [ecx + 4]
            fstp dword ptr [esp + 8]
            fld dword ptr [ecx + 8]
            mov eax, dword ptr [ecx]
            fstp dword ptr [esp + 0xc]
            fld dword ptr [ecx + 0xc]
            fstp dword ptr [esp + 0x10]
            mov dword ptr [esp + 4], eax
    L0053584f:
            fld dword ptr [gMatchFloat_0058b91c]
            fsub dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchFloat_0058b924]
            fnstsw ax
            test ah, 0x41
            jne L0053591c
            fld dword ptr [esp + 0x1c]
            call _CIacos
            fmul qword ptr [gMatchDouble_0058b928]
            call _ftol
            and eax, 0xffff
            mov ecx, eax
            mov dword ptr [esp + 0x20], eax
            and ecx, 0xffff
            mov dword ptr [esp + 0x1c], ecx
            fild dword ptr [esp + 0x1c]
            fild dword ptr [esp + 0x20]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b930]
            fxch st(1)
            fxch st(1)
            fsin
            movsx ecx, word ptr [esp + 0x28]
            mov edx, ecx
            shl edx, 0xe
            sub edx, ecx
            lea eax, [eax + edx*2]
            mov dword ptr [esp + 0x28], eax
            fild dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fsub st(0), st(1)
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x28], eax
            fild dword ptr [esp + 0x28]
            fmul qword ptr [gMatchDouble_0058b930]
            fxch st(1)
            fxch st(1)
            fsin
            fst dword ptr [esp + 0x28]
            fdiv st(0), st(2)
            fstp dword ptr [esp + 0x28]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr [gMatchDouble_0058b930]
            fsin
            fdivrp st(1), st(0)
            jmp L00535930
    L0053591c:
            fld dword ptr [gMatchFloat_0058b91c]
            fsub dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
    L00535930:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 4]
            fmul st(0), st(2)
            fld dword ptr [esp + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fld dword ptr [esp + 0xc]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x10]
            fxch st(2)
            mov eax, dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(3)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [eax + 4]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [eax + 8]
            fld dword ptr [esi + 0xc]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            pop esi
            faddp st(1), st(0)
            fstp dword ptr [eax + 0xc]
            fstp st(0)
            add esp, 0x10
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
    }
}
