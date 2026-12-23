/* Original assembly of StretchMark. skidmark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ea2c0
void C2_NAKED C2_HOOK_FASTCALL StretchMark(tSkid* pMark, br_vector3* pFrom, br_vector3* pTo, br_scalar pTexture_start, br_scalar pTexture_step) {
    __asm {
            sub esp, 0xc
            push esi
            push edi
            mov edi, dword ptr [esp + 0x18]
            mov eax, dword ptr [ecx]
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x22
            fld dword ptr [edi + 4]
            fsub dword ptr [edx + 4]
            fld dword ptr [edi + 8]
            fsub dword ptr [edx + 8]
            fxch st(2)
            fst dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            lea esi, [eax + 0x2c]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058aea8]
            fnstsw ax
            test ah, 1
            je L004ea339
            push 0x3a83126f
            push 0x3f800000
            push 0x3a83126f
            push esi
            fstp st(0)
            call BrMatrix34Scale
            add esp, 0x10
            pop edi
            pop esi
            add esp, 0xc
            ret 0xc
    L004ea339:
            fld st(0)
            fld dword ptr [esp + 0x20]
            mov eax, dword ptr [ecx + 4]
            fdiv st(0), st(2)
            mov dword ptr [esi + 0xc], eax
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [esi + 0x10], eax
            mov eax, dword ptr [ecx + 0xc]
            mov dword ptr [esi + 0x14], eax
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 8]
            fxch st(3)
            fdiv st(0), st(4)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esi + 0x18]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 4]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fld dword ptr [esi + 0x18]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(4)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esi + 0x1c]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esi + 0x1c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fxch st(4)
            fstp dword ptr [esi + 0x1c]
            fxch st(3)
            fstp dword ptr [esi + 0x20]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esi + 8]
            add esi, 0x24
            push 4
            fstp st(0)
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fadd dword ptr [edi + 4]
            fxch st(1)
            fadd dword ptr [edi + 8]
            fstp dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x07
            fmul dword ptr [gMatchFloat_0058ae9c]
            fstp dword ptr [ecx + 0x10]
            fmul dword ptr [gMatchFloat_0058ae9c]
            fstp dword ptr [ecx + 0x14]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_0058ae9c]
            fstp dword ptr [ecx + 0x18]
            fld dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x24]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [esi], edx
            mov eax, dword ptr [ecx + 0x14]
            mov dword ptr [esi + 4], eax
            mov edx, dword ptr [ecx + 0x18]
            mov dword ptr [esi + 8], edx
            mov eax, dword ptr [ecx]
            mov eax, dword ptr [eax + 0x18]
            push eax
            mov ecx, dword ptr [eax + 8]
            fstp dword ptr [ecx + 0x34]
            mov ecx, dword ptr [eax + 8]
            fadd dword ptr [esp + 0x24]
            mov edx, dword ptr [ecx + 0x34]
            mov dword ptr [ecx + 0xc], edx
            mov ecx, dword ptr [eax + 8]
            fdiv dword ptr [esp + 0x28]
            fstp dword ptr [ecx + 0x84]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x84]
            mov dword ptr [ecx + 0x5c], edx
            call BrModelUpdate
            add esp, 8
            pop edi
            pop esi
            add esp, 0xc
            ret 0xc
            nop
    }
}
