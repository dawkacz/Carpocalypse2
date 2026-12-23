/* Original assembly of UpdateHeadupPositions. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044a740
void C2_NAKED C2_HOOK_FASTCALL UpdateHeadupPositions(void) {
    __asm {
            push ecx
            push ebx
            mov ebx, dword ptr [gProgram_state+0x4c]
            push ebp
            mov ebp, dword ptr [gProgram_state+0x50]
            push esi
            push edi
            mov eax, offset gHeadups+0x18
            mov dword ptr [esp + 0x10], 0x25
    L0044a75e:
            mov ecx, dword ptr [eax - 0x18]
            test ecx, ecx
            je L0044a83f
            test ebx, ebx
            je L0044a778
            test ebp, ebp
            jl L0044a778
            mov esi, 1
            jmp L0044a77a
    L0044a778:
            xor esi, esi
    L0044a77a:
            test ebx, ebx
            je L0044a786
            test ebp, ebp
            jl L0044a786
            xor ecx, ecx
            jmp L0044a78b
    L0044a786:
            mov ecx, 1
    L0044a78b:
            mov edx, dword ptr [eax]
            lea ecx, [ecx + ecx*4]
            lea ecx, [edx + ecx*4]
            lea edi, [ecx + ecx*4]
            lea edi, [ecx + edi*2]
            lea ecx, [esi + esi*4]
            lea ecx, [edx + ecx*4]
            mov esi, dword ptr [edi*4 + gProgram_state+0x7d4]
            lea edx, [ecx + ecx*4]
            lea ecx, [ecx + edx*2]
            mov ecx, dword ptr [ecx*4 + gProgram_state+0x7d4]
            sub ecx, esi
            test ebx, ebx
            je L0044a7c4
            test ebp, ebp
            jl L0044a7c4
            mov edi, 1
            jmp L0044a7c6
    L0044a7c4:
            xor edi, edi
    L0044a7c6:
            test ebx, ebx
            je L0044a7d2
            test ebp, ebp
            jl L0044a7d2
            xor edx, edx
            jmp L0044a7d7
    L0044a7d2:
            mov edx, 1
    L0044a7d7:
            mov esi, dword ptr [eax]
            lea edx, [edx + edx*4]
            lea edx, [esi + edx*4]
            lea ebp, [edx + edx*4]
            lea ebp, [edx + ebp*2]
            lea edx, [edi + edi*4]
            mov edi, dword ptr [eax - 0xc]
            lea edx, [esi + edx*4]
            add edi, ecx
            mov dword ptr [eax - 0xc], edi
            mov edi, dword ptr [eax + 0xc]
            lea esi, [edx + edx*4]
            lea edx, [edx + esi*2]
            mov esi, dword ptr [ebp*4 + gProgram_state+0x7d8]
            mov ebp, dword ptr [eax - 0x14]
            mov edx, dword ptr [edx*4 + gProgram_state+0x7d8]
            add ebp, ecx
            sub edx, esi
            mov esi, dword ptr [eax - 0x10]
            add esi, edx
            mov dword ptr [eax - 0x14], ebp
            mov ebp, dword ptr [eax + 8]
            mov dword ptr [eax - 0x10], esi
            mov esi, dword ptr [eax + 0x10]
            add ebp, ecx
            add esi, ecx
            mov ecx, dword ptr [eax + 0x14]
            add edi, edx
            add ecx, edx
            mov dword ptr [eax + 8], ebp
            mov ebp, dword ptr [gProgram_state+0x50]
            mov dword ptr [eax + 0xc], edi
            mov dword ptr [eax + 0x10], esi
            mov dword ptr [eax + 0x14], ecx
    L0044a83f:
            mov ecx, dword ptr [esp + 0x10]
            add eax, 0x164
            dec ecx
            mov dword ptr [esp + 0x10], ecx
            jne L0044a75e
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
