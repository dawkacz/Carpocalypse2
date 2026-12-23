/* Original assembly of ApplySound. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c9370
void C2_NAKED C2_HOOK_FASTCALL ApplySound(tPipe_chunk** pChunk) {
    __asm {
            push ecx
            mov eax, dword ptr [gDisable_sound]
            push esi
            test eax, eax
            push edi
            jne L004c9486
            mov eax, dword ptr [ecx]
            cmp word ptr [eax + 0x16], 0
            jne L004c93c3
            push 0x10000
            mov esi, eax
            call ARGetReplayRate
            fabs
            fmul qword ptr [gMatchDouble_0058a950]
            call _ftol
            mov edi, dword ptr [esi]
            push eax
            push -1
            xor ecx, ecx
            mov cx, word ptr [esi + 0x14]
            push -1
            push 1
            call GetOutletFromIndex
            mov ecx, eax
            mov edx, edi
            call DRS3StartSound2
            pop edi
            pop esi
            pop ecx
            ret
    L004c93c3:
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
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
            _emit 0xd8
        _emit 0x1d
        _emit 0x24
        _emit 0xa9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L004c9447
            mov edi, dword ptr [ecx]
            xor esi, esi
            push 0x10000
            mov si, word ptr [edi + 0x16]
            call ARGetReplayRate
            fabs
            fimul dword ptr [edi + 4]
            call _ftol
            push eax
            mov eax, esi
            shr eax, 8
            and esi, 0xff
            push eax
            xor ecx, ecx
            push esi
            mov cx, word ptr [edi + 0x14]
            mov esi, dword ptr [edi]
            push 1
            call GetOutletFromIndex
            mov ecx, eax
            mov edx, esi
            call DRS3StartSound2
            pop edi
            pop esi
            pop ecx
            ret
    L004c9447:
            mov esi, dword ptr [ecx]
            push 0x10000
            call ARGetReplayRate
            fabs
            fimul dword ptr [esi + 4]
            call _ftol
            xor ecx, ecx
            mov edi, dword ptr [esi]
            mov cx, word ptr [esi + 0x16]
            push eax
            push ecx
            push 1
            lea edx, [esi + 8]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x14]
            push offset gZero_vector__smash
            push edx
            call GetOutletFromIndex
            mov ecx, eax
            mov edx, edi
            call DRS3StartSound3D
    L004c9486:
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
    }
}
