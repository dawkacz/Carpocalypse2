/* Original assembly of RematerialiseOpponentOnThisSection. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a7f20
int C2_NAKED C2_HOOK_FASTCALL RematerialiseOpponentOnThisSection(tOpponent_spec* pOpponent_spec, tS16 pSection_no, float pSpeed) {
    __asm {
            sub esp, 0x1c
            push edi
            mov edi, ecx
            mov word ptr [esp + 4], dx
            test byte ptr [edi + 0xb0], 8
            je L004a7f56
            mov eax, dword ptr [edi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065a4d8
            call DoNotDprintf_opponent
            add esp, 8
            mov eax, 1
            pop edi
            add esp, 0x1c
            ret 4
    L004a7f56:
            cmp dx, 0x4e20
            push esi
            jl L004a7fa0
            mov esi, dword ptr [edi + 0x7c]
            movsx eax, dx
            lea ecx, [eax - 0x4e20]
            cmp esi, ecx
            jle L004a7fa0
            mov cl, byte ptr [edi + eax*4 - 0x137fe]
            xor edx, edx
            movsx eax, word ptr [edi + eax*4 - 0x13800]
            test cl, cl
            sete dl
            lea eax, [eax + eax*4]
            lea ecx, [edx + eax*2]
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov eax, dword ptr [gProgram_state+0x5ec0]
            movsx esi, word ptr [edx + ecx*2]
            shl esi, 5
            add esi, eax
            jmp L004a7fef
    L004a7fa0:
            cmp dx, 0x3a98
            jl L004a7fbd
            mov ecx, dword ptr [edi + 0x114]
            movsx eax, dx
            sub eax, 0x38ee
            lea eax, [eax + eax*2]
            lea esi, [ecx + eax*4]
            jmp L004a7fef
    L004a7fbd:
            cmp dx, 0x2710
            jne L004a7fcc
            lea esi, [edi + 0x12c]
            jmp L004a7fef
    L004a7fcc:
            mov edx, dword ptr [edi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065a46c
            call DoNotDprintf_opponent
            add esp, 8
            mov ecx, offset gMatchFloat_0065a43c
            call PDEnterDebugger
            xor esi, esi
    L004a7fef:
            mov edx, dword ptr [esp + 8]
            mov ecx, edi
            call GetOpponentsSectionFinishNodePoint
            mov ecx, eax
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x26
            fld dword ptr [ecx + 4]
            fsub dword ptr [esi + 4]
            fld dword ptr [ecx + 8]
            fsub dword ptr [esi + 8]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fld st(0)
            fsqrt
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 0x40
            jne L004a8142
            mov eax, dword ptr [edi + 8]
            mov edx, dword ptr [eax + 0x10]
            fld dword ptr [edx + 0x54]
            fld dword ptr [edx + 0x58]
            fsub dword ptr [esi + 8]
            fxch st(1)
            fsub dword ptr [esi + 4]
            fld dword ptr [edx + 0x50]
            _emit 0xd8
        _emit 0x26
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fdiv st(0), st(1)
            fstp dword ptr [esp + 8]
            fstp st(0)
            fld dword ptr [esp + 8]
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            je L004a80a1
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            jmp L004a80e8
    L004a80a1:
            fld dword ptr [esp + 8]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            jne L004a80bc
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            jmp L004a80e8
    L004a80bc:
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            _emit 0xd8
        _emit 0x06
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
    L004a80e8:
            fxch st(2)
            fstp dword ptr [edx + 0x50]
            mov eax, dword ptr [edi + 8]
            lea edx, [esp + 0x18]
            fxch st(1)
            fxch st(1)
            mov eax, dword ptr [eax + 0x10]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [edi + 8]
            mov eax, dword ptr [eax + 0x10]
            fstp dword ptr [eax + 0x58]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x26
            mov eax, dword ptr [edi + 8]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 4]
            fsub dword ptr [esi + 4]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 8]
            fsub dword ptr [esi + 8]
            fstp dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax + 0x10]
            call PointActorAlongThisBloodyVector
            mov ecx, dword ptr [esp + 0x28]
            push ecx
            mov ecx, edi
            call RematerialiseOpponent
            pop esi
            pop edi
            add esp, 0x1c
            ret 4
    L004a8142:
            mov ecx, dword ptr [esp + 0x28]
            push ecx
            mov ecx, edi
            fstp st(0)
            call RematerialiseOpponent
            pop esi
            pop edi
            add esp, 0x1c
            ret 4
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
