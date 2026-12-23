/* Original assembly of GetOpponentsSectionStartNodePoint. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004aeb90
C2_NAKED const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionStartNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection) {
    __asm {
            push ebx
            push esi
            cmp dx, 0x4e20
            push edi
            jl L004aebdf
            mov edi, dword ptr [ecx + 0x7c]
            movsx eax, dx
            lea esi, [eax - 0x4e20]
            cmp edi, esi
            jle L004aebdf
            mov bl, byte ptr [ecx + eax*4 - 0x137fe]
            xor edx, edx
            movsx eax, word ptr [ecx + eax*4 - 0x13800]
            test bl, bl
            sete dl
            lea eax, [eax + eax*4]
            lea ecx, [edx + eax*2]
            mov edx, dword ptr [gProgram_state+0x5ec4]
            movsx eax, word ptr [edx + ecx*2]
            mov ecx, dword ptr [gProgram_state+0x5ec0]
            shl eax, 5
            add eax, ecx
            pop edi
            pop esi
            pop ebx
            ret
    L004aebdf:
            cmp dx, 0x3a98
            jl L004aebfe
            mov ecx, dword ptr [ecx + 0x114]
            movsx eax, dx
            sub eax, 0x38ee
            lea eax, [eax + eax*2]
            lea eax, [ecx + eax*4]
            pop edi
            pop esi
            pop ebx
            ret
    L004aebfe:
            cmp dx, 0x2710
            jne L004aec0f
            lea eax, [ecx + 0x12c]
            pop edi
            pop esi
            pop ebx
            ret
    L004aec0f:
            mov edx, dword ptr [ecx + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065a46c
            call DoNotDprintf_opponent
            add esp, 8
            mov ecx, offset gMatchFloat_0065a43c
            call PDEnterDebugger
            xor eax, eax
            pop edi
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
    }
}
