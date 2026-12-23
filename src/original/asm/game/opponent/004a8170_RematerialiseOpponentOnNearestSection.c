/* Original assembly of RematerialiseOpponentOnNearestSection. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a8170
int C2_NAKED C2_HOOK_FASTCALL RematerialiseOpponentOnNearestSection(tOpponent_spec* pOpponent_spec, br_scalar pSpeed) {
    __asm {
            sub esp, 0x28
            push esi
            mov esi, ecx
            test byte ptr [esi + 0xb0], 8
            je L004a81a1
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065a4d8
            call DoNotDprintf_opponent
            add esp, 8
            mov eax, 1
            pop esi
            add esp, 0x28
            ret 4
    L004a81a1:
            lea ecx, [esp + 4]
            push edi
            push ecx
            mov ecx, dword ptr [esi + 8]
            lea edx, [esp + 0x1c]
            lea eax, [esp + 0x28]
            push edx
            mov edx, dword ptr [ecx + 0x10]
            push eax
            add edx, 0x50
            xor ecx, ecx
            call FindNearestGeneralSection
            movsx eax, ax
            mov ecx, dword ptr [esi + 8]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [gProgram_state+0x5ec4]
            movsx edi, word ptr [eax + edx*4 + 2]
            mov eax, dword ptr [gProgram_state+0x5ec0]
            mov edx, dword ptr [ecx + 0x10]
            shl edi, 5
            add edi, eax
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [edx + 0x50], eax
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [edx + 0x54], eax
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [edx + 0x58], eax
            mov ecx, dword ptr [esi + 8]
            lea edx, [esp + 0x24]
            mov ecx, dword ptr [ecx + 0x10]
            call PointActorAlongThisBloodyVector
            mov edx, dword ptr [esi + 8]
            mov ecx, esi
            _emit 0xd9
        _emit 0x07
            mov eax, dword ptr [edx + 0x10]
            fsub dword ptr [eax + 0x50]
            fstp dword ptr [esp + 0xc]
            fld dword ptr [edi + 4]
            fsub dword ptr [eax + 0x54]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [edi + 8]
            fsub dword ptr [eax + 0x58]
            mov eax, dword ptr [esp + 0x34]
            push eax
            fstp dword ptr [esp + 0x18]
            call RematerialiseOpponent
            test eax, eax
            je L004a82bc
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            mov ecx, dword ptr [esi + 8]
            xor eax, eax
            faddp st(1), st(0)
            mov dword ptr [ecx + 0x12c0], eax
            mov edx, dword ptr [esi + 8]
            fsqrt
            mov dword ptr [edx + 0x12b8], eax
            mov esi, dword ptr [esi + 8]
            fcomp dword ptr [gMatchFloat_0058a484]
            fnstsw ax
            test ah, 1
            je L004a82aa
            mov eax, dword ptr [esi + 8]
            pop edi
            fld dword ptr [eax + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            xor eax, eax
            fstp dword ptr [esi + 0x12c0]
            pop esi
            add esp, 0x28
            ret 4
    L004a82aa:
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 4]
            fmul dword ptr [gOppo_pursuit_velocity_scale]
            fstp dword ptr [esi + 0x12b8]
    L004a82bc:
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x28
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
