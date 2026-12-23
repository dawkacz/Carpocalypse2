/* Original assembly of DfBlockReadBinary. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c690
C2_NAKED void* C2_HOOK_STDCALL DfBlockReadBinary(br_datafile* df, void* base, int* count, int size, int mtype) {
    __asm {
            push ecx
            push ebx
            mov ebx, dword ptr [esp + 0xc]
            push ebp
            push esi
            mov eax, dword ptr [ebx]
            push edi
            push eax
            push 1
            lea ecx, [esp + 0x20]
            push 4
            push ecx
            call BrFileRead
            mov edx, dword ptr [esp + 0x28]
            add esp, 0x10
            push edx
            call BrSwap32
            add esp, 4
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [ebx]
            lea ecx, [esp + 0x10]
            push eax
            push 1
            push 4
            push ecx
            call BrFileRead
            mov edx, dword ptr [esp + 0x20]
            add esp, 0x10
            push edx
            call BrSwap32
            mov edi, dword ptr [esp + 0x28]
            add esp, 4
            cmp eax, edi
            mov dword ptr [esp + 0x10], eax
            je L0052c6f8
            push offset gMatchFloat_00667d80
            call BrFailure
            add esp, 4
    L0052c6f8:
            mov esi, dword ptr [esp + 0x1c]
            mov ebp, dword ptr [esp + 0x20]
            test esi, esi
            jne L0052c72a
            mov eax, dword ptr [ebx + 0xc]
            test eax, eax
            jne L0052c710
            mov eax, dword ptr [fw+0x438]
    L0052c710:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x28]
            imul edx, edi
            push ecx
            push edx
            push eax
            call BrResAllocate
            add esp, 0xc
            mov esi, eax
            jmp L0052c743
    L0052c72a:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [ebp]
            cmp ecx, eax
            jge L0052c747
            push eax
            push offset gMatchFloat_00667d94
            call BrFailure
            add esp, 8
    L0052c743:
            mov eax, dword ptr [esp + 0x18]
    L0052c747:
            mov dword ptr [ebp], eax
            mov ecx, dword ptr [ebx]
            push ecx
            push edi
            push eax
            push esi
            call BrFileRead
            mov edx, dword ptr [esp + 0x28]
            add esp, 0x10
            push edi
            push edx
            push esi
            call BrSwapBlock
            add esp, 0xc
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 0x14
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
            nop
            nop
            nop
    }
}
