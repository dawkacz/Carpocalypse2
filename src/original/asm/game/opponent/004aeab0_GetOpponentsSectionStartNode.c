/* Original assembly of GetOpponentsSectionStartNode. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004aeab0
tU16 C2_NAKED C2_HOOK_FASTCALL GetOpponentsSectionStartNode(const tOpponent_spec* pOpponent, tS16 pSection) {
    __asm {
            push ebx
            cmp dx, 0x4e20
            push esi
            jl L004aeaf7
            mov esi, dword ptr [ecx + 0x7c]
            movsx eax, dx
            lea edx, [eax - 0x4e20]
            cmp esi, edx
            jle L004aeaf7
            mov si, word ptr [ecx + eax*4 - 0x13800]
            mov bl, byte ptr [ecx + eax*4 - 0x137fe]
            xor edx, edx
            movsx eax, si
            test bl, bl
            sete dl
            mov ecx, edx
            mov edx, dword ptr [gProgram_state+0x5ec4]
            lea eax, [eax + eax*4]
            lea ecx, [ecx + eax*2]
            mov ax, word ptr [edx + ecx*2]
            pop esi
            pop ebx
            ret
    L004aeaf7:
            mov eax, dword ptr [ecx + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065b6cc
            call DoNotDprintf_opponent
            add esp, 8
            mov ecx, offset gMatchFloat_0065b6a0
            call PDEnterDebugger
            or ax, 0xffff
            pop esi
            pop ebx
            ret
            nop
            nop
            push ebx
            cmp dx, 0x4e20
            push esi
            jl L004aeb5d
            mov esi, dword ptr [ecx + 0x7c]
            movsx eax, dx
            lea edx, [eax - 0x4e20]
            cmp esi, edx
            jle L004aeb5d
            movsx edx, word ptr [ecx + eax*4 - 0x13800]
            mov esi, dword ptr [gProgram_state+0x5ec4]
            xor ebx, ebx
            mov bl, byte ptr [ecx + eax*4 - 0x137fe]
            lea edx, [edx + edx*4]
            lea edx, [esi + edx*4]
            mov ax, word ptr [edx + ebx*2]
            pop esi
            pop ebx
            ret
    L004aeb5d:
            mov eax, dword ptr [ecx + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065b760
            call DoNotDprintf_opponent
            add esp, 8
            mov ecx, offset gMatchFloat_0065b734
            call PDEnterDebugger
            or ax, 0xffff
            pop esi
            pop ebx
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
    }
}
