/* Original assembly of BrModelApplyMap. modsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00521490
void C2_NAKED C2_HOOK_CDECL BrModelApplyMap(br_model* model, int map_type, br_matrix34* xform) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            sub esp, 0x3c
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L005214b4
            lea eax, [esp + 0x1c]
            push eax
            call BrMatrix34Identity
            lea ecx, [esp + 0x20]
            add esp, 4
            mov dword ptr [esp + 0x58], ecx
    L005214b4:
            mov ebp, dword ptr [esp + 0x50]
            xor edi, edi
            cmp word ptr [ebp + 0x10], di
            mov esi, dword ptr [ebp + 8]
            jbe L00521639
            mov ebx, dword ptr [esp + 0x54]
    L005214cb:
            mov edx, dword ptr [esp + 0x58]
            lea eax, [esp + 0x10]
            push edx
            push esi
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            cmp ebx, 4
            ja L00521627
            jmp dword ptr [ebx*4 + 0x521644]
            xor eax, eax
            mov dword ptr [esi + 0xc], eax
            mov dword ptr [esi + 0x10], eax
            jmp L00521627
            fld dword ptr [esp + 0x10]
            fsub dword ptr [gMatchFloat_0058b7a8]
            fmul dword ptr [gMatchFloat_0058b7ac]
            jmp L005215c4
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fchs
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_0058b7b0]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x50], eax
            fild dword ptr [esp + 0x50]
            fmul qword ptr [gMatchDouble_0058b7b8]
            fmul dword ptr [gMatchFloat_0058b7c0]
            fstp dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fsqrt
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_0058b7b0]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x50], eax
            fild dword ptr [esp + 0x50]
            fmul qword ptr [gMatchDouble_0058b7b8]
            fmul dword ptr [gMatchFloat_0058b7c4]
            fsubr dword ptr [gMatchFloat_0058b7c8]
            jmp L00521624
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fchs
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_0058b7b0]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x50], eax
            fild dword ptr [esp + 0x50]
            fmul qword ptr [gMatchDouble_0058b7b8]
            fmul dword ptr [gMatchFloat_0058b7c0]
    L005215c4:
            fstp dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_0058b7a8]
            fmul dword ptr [gMatchFloat_0058b7ac]
            jmp L00521624
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_0058b7b0]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x50], eax
            fild dword ptr [esp + 0x50]
            fmul qword ptr [gMatchDouble_0058b7b8]
            fmul dword ptr [gMatchFloat_0058b7c0]
            fstp dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fsqrt
    L00521624:
            fstp dword ptr [esi + 0x10]
    L00521627:
            xor ecx, ecx
            inc edi
            mov cx, word ptr [ebp + 0x10]
            add esi, 0x28
            cmp edi, ecx
            jl L005214cb
    L00521639:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
            lea ecx, [ecx]
            _emit 0xfb
            _emit 0x14
            _emit 0x52
            _emit 0x00
            _emit 0x10
            _emit 0x15
            _emit 0x52
            _emit 0x00
            _emit 0x92
            _emit 0x15
            _emit 0x52
            _emit 0x00
            _emit 0xd9
            _emit 0x15
            _emit 0x52
            _emit 0x00
            _emit 0xee
            _emit 0x14
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
