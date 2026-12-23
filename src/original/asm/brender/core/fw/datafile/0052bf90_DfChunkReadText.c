/* Original assembly of DfChunkReadText. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052bf90
int C2_NAKED C2_HOOK_STDCALL DfChunkReadText(br_datafile* df, br_uint_32* plength) {
    __asm {
            push ecx
            mov edx, dword ptr [esp + 8]
            lea eax, [esp]
            lea ecx, [esp + 8]
            push eax
            push ecx
            push edx
            call TextReadLine
            test eax, eax
            jne L0052bfb0
            or eax, 0xffffffff
            pop ecx
            ret 8
    L0052bfb0:
            mov eax, dword ptr [esp + 8]
            push edi
            push esi
            cmp byte ptr [eax], 0x2a
            je L0052bfcc
            push offset gMatchFloat_00667c80
            call BrFailure
            mov eax, dword ptr [esp + 0x14]
            add esp, 4
    L0052bfcc:
            inc eax
            mov dword ptr [esp + 0x10], eax
            cmp byte ptr [eax], 0x30
            jne L0052bfe7
            push 0
            push 0
            push eax
            call BrStrToUL
            add esp, 0xc
            mov edi, eax
            jmp L0052c027
    L0052bfe7:
            xor edi, edi
            mov esi, offset ChunkNames
            jmp L0052bff4
    L0052bff0:
            mov eax, dword ptr [esp + 0x10]
    L0052bff4:
            push eax
            mov eax, dword ptr [esi]
            push eax
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052c010
            add esi, 4
            inc edi
            cmp esi, offset gMatchData_006673c4
            jb L0052bff0
    L0052c010:
            cmp edi, 0x3d
            jb L0052c027
            mov ecx, dword ptr [esp + 0x10]
            push ecx
            push offset gMatchFloat_00667c94
            call BrFailure
            add esp, 8
    L0052c027:
            mov esi, dword ptr [esp + 0x14]
            test esi, esi
            je L0052c042
            mov edx, dword ptr [esp + 8]
            push 0
            push 0
            push edx
            call BrStrToUL
            add esp, 0xc
            mov dword ptr [esi], eax
    L0052c042:
            mov eax, edi
            pop esi
            pop edi
            pop ecx
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
