/* Original assembly of FindNearestPed. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d62e0
void C2_NAKED C2_HOOK_FASTCALL FindNearestPed(void) {
    __asm {
            sub esp, 8
            push esi
            mov esi, dword ptr [gPed_count]
            test esi, esi
            je L004d6385
            xor ecx, ecx
            push edi
            test esi, esi
            mov dword ptr [esp + 0xc], 0x4b189680
            jle L004d6370
            mov eax, dword ptr [gPedestrian_array]
            mov edi, dword ptr [esp + 0xc]
            lea edx, [eax + 0x20]
    L004d630d:
            fld dword ptr [edx]
            fld dword ptr [edx - 4]
            fsub dword ptr [gProgram_state+0xf8]
            fxch st(1)
            fsub dword ptr [gProgram_state+0xfc]
            fld dword ptr [edx + 4]
            fsub dword ptr [gProgram_state+0x100]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fcom dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L004d6364
            fstp dword ptr [esp + 0xc]
            mov edi, ecx
            jmp L004d6366
    L004d6364:
            fstp st(0)
    L004d6366:
            inc ecx
            add edx, 0x54
            cmp ecx, esi
            jl L004d630d
            jmp L004d6374
    L004d6370:
            mov edi, dword ptr [esp + 0xc]
    L004d6374:
            mov dword ptr [gSelected_ped], edi
            mov dword ptr [gPed_nearness], 1
            pop edi
    L004d6385:
            pop esi
            add esp, 8
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
