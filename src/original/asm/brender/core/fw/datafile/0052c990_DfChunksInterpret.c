/* Original assembly of DfChunksInterpret. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c990
int C2_NAKED C2_HOOK_STDCALL DfChunksInterpret(br_datafile* df, br_chunks_table* table) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x14]
            lea ecx, [esp + 0x14]
            push ecx
            push edi
            mov eax, dword ptr [edi + 4]
            call dword ptr [eax + 0xc]
            mov ebx, eax
            cmp ebx, -1
            je L0052ca1b
            mov ebp, dword ptr [esp + 0x18]
    L0052c9af:
            mov ecx, dword ptr [ebp]
            xor eax, eax
            test ecx, ecx
            jle L0052c9c7
            mov edx, dword ptr [ebp + 4]
    L0052c9bb:
            cmp ebx, dword ptr [edx]
            je L0052c9c7
            inc eax
            add edx, 0xc
            cmp eax, ecx
            jl L0052c9bb
    L0052c9c7:
            cmp eax, ecx
            jge L0052c9fc
            mov edx, dword ptr [ebp + 4]
            lea esi, [eax + eax*2]
            shl esi, 2
            mov al, byte ptr [edx + esi + 4]
            test al, al
            je L0052c9e5
            mov eax, dword ptr [edi + 4]
            push edi
            call dword ptr [eax + 0x14]
            jmp L0052c9e7
    L0052c9e5:
            xor eax, eax
    L0052c9e7:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebp + 4]
            push eax
            push edx
            push ebx
            push edi
            call dword ptr [ecx + esi + 8]
            test eax, eax
            jne L0052ca1d
            jmp L0052ca08
    L0052c9fc:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [edi + 4]
            push ecx
            push edi
            call dword ptr [eax + 4]
    L0052ca08:
            mov edx, dword ptr [edi + 4]
            lea eax, [esp + 0x14]
            push eax
            push edi
            call dword ptr [edx + 0xc]
            mov ebx, eax
            cmp ebx, -1
            jne L0052c9af
    L0052ca1b:
            xor eax, eax
    L0052ca1d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    }
}
