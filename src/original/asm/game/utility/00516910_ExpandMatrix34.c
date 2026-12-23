/* Original assembly of ExpandMatrix34. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516910
void C2_NAKED C2_HOOK_FASTCALL ExpandMatrix34(br_matrix34* pMatrix, const tCompressed_matrix3* pCompressed, int pInactive) {
    __asm {
            sub esp, 8
            xor eax, eax
            push ebx
            mov ax, word ptr [edx]
            push esi
            mov dword ptr [esp + 0xc], eax
            xor eax, eax
            fild dword ptr [esp + 0xc]
            xor esi, esi
            push edi
            mov edi, 0x3f800000
            fmul dword ptr [gMatchFloat_0058b2f4]
            fsub dword ptr [gMatchFloat_0058b2e0]
            _emit 0xd9
        _emit 0x19
            mov ax, word ptr [edx + 2]
            _emit 0xd9
        _emit 0x01
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b2f4]
            fld st(1)
            fxch st(1)
            fsub dword ptr [gMatchFloat_0058b2e0]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [ecx + 4]
            mov si, word ptr [edx + 4]
            fld dword ptr [ecx + 4]
            mov dword ptr [esp + 0x10], esi
            xor esi, esi
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b2f4]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fsub dword ptr [gMatchFloat_0058b2e0]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b2f8]
            fnstsw ax
            test ah, 0x41
            jne L005169e2
            fdivr qword ptr [gMatchDouble_0058b288]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x09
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
            jmp L005169ec
    L005169e2:
            fstp st(0)
            mov dword ptr [ecx], edi
            mov dword ptr [ecx + 4], esi
            mov dword ptr [ecx + 8], esi
    L005169ec:
            xor eax, eax
            xor ebx, ebx
            mov ax, word ptr [edx + 6]
            mov dword ptr [esp + 0x10], eax
            xor eax, eax
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b2f4]
            fsub dword ptr [gMatchFloat_0058b2e0]
            fstp dword ptr [ecx + 0xc]
            mov ax, word ptr [edx + 8]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b2f4]
            fsub dword ptr [gMatchFloat_0058b2e0]
            fstp dword ptr [ecx + 0x10]
            mov bx, word ptr [edx + 0xa]
            mov dword ptr [esp + 0x10], ebx
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b2f4]
            fsub dword ptr [gMatchFloat_0058b2e0]
            fstp dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b2f8]
            fnstsw ax
            test ah, 0x41
            jne L00516ab3
            fdivr qword ptr [gMatchDouble_0058b288]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0x14]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [ecx + 0xc]
            fxch st(1)
            fstp dword ptr [ecx + 0x10]
            fstp dword ptr [ecx + 0x14]
            fstp st(0)
            jmp L00516abe
    L00516ab3:
            fstp st(0)
            mov dword ptr [ecx + 0xc], edi
            mov dword ptr [ecx + 0x10], esi
            mov dword ptr [ecx + 0x14], esi
    L00516abe:
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0xc]
            fxch st(3)
            fmulp st(4), st(0)
            fld dword ptr [ecx + 0x14]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            fmul dword ptr [ecx + 8]
            fxch st(2)
            fstp dword ptr [ecx + 0x18]
            fld dword ptr [ecx + 0x18]
            fld st(0)
            fmulp st(1), st(0)
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0xc]
            fxch st(3)
            _emit 0xd8
        _emit 0x09
            fsubp st(4), st(0)
            _emit 0xd8
        _emit 0x09
            fxch st(3)
            fstp dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 0x1c]
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [ecx + 4]
            fmulp st(3), st(0)
            faddp st(1), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [ecx + 0x20]
            fsqrt
            fcom dword ptr [gMatchFloat_0058b2f8]
            fnstsw ax
            test ah, 0x41
            jne L00516b69
            fdivr qword ptr [gMatchDouble_0058b288]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 0x18]
            fld st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [ecx + 0x18]
            fxch st(1)
            fstp dword ptr [ecx + 0x1c]
            fstp dword ptr [ecx + 0x20]
            fstp st(0)
            jmp L00516b74
    L00516b69:
            fstp st(0)
            mov dword ptr [ecx + 0x18], edi
            mov dword ptr [ecx + 0x1c], esi
            mov dword ptr [ecx + 0x20], esi
    L00516b74:
            lea eax, [edx + 0xc]
            xor edx, edx
            mov ebx, dword ptr [esp + 0x18]
            xor edi, edi
            mov dx, word ptr [eax]
            mov dword ptr [esp + 0x10], edx
            xor edx, edx
            fild dword ptr [esp + 0x10]
            cmp ebx, esi
            fmul dword ptr [gMatchFloat_0058b2fc]
            fsub dword ptr [gMatchFloat_0058b2ec]
            fstp dword ptr [ecx + 0x24]
            mov dx, word ptr [eax + 2]
            mov dword ptr [esp + 0x18], edx
            fild dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_0058b2fc]
            fsub dword ptr [gMatchFloat_0058b2ec]
            fstp dword ptr [ecx + 0x28]
            mov di, word ptr [eax + 4]
            mov dword ptr [esp + 0x18], edi
            fild dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_0058b2fc]
            fsub dword ptr [gMatchFloat_0058b2ec]
            fstp dword ptr [ecx + 0x2c]
            je L00516bfd
            fld dword ptr [ecx + 0x24]
            fsub dword ptr [gMatchFloat_0058b300]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x28]
            fsub dword ptr [gMatchFloat_0058b300]
            fxch st(1)
            fsub dword ptr [gMatchFloat_0058b300]
            fxch st(2)
            fstp dword ptr [ecx + 0x24]
            fstp dword ptr [ecx + 0x28]
            fstp dword ptr [ecx + 0x2c]
    L00516bfd:
            pop edi
            pop esi
            pop ebx
            add esp, 8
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
    }
}
