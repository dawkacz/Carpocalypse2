/* Original assembly of DfBlockWriteBinary. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c570
int C2_NAKED C2_HOOK_STDCALL DfBlockWriteBinary(br_datafile* df, void* base, int block_size, int block_stride, int block_count, int size) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x2c]
            push esi
            push edi
            mov edi, dword ptr [esp + 0x2c]
            mov esi, ebp
            imul esi, edi
            push esi
            mov dword ptr [esp + 0x18], esi
            call BrSwap32
            mov ebx, dword ptr [esp + 0x3c]
            add esp, 4
            mov dword ptr [esp + 0x18], eax
            push ebx
            call BrSwap32
            mov dword ptr [esp + 0x20], eax
            mov eax, dword ptr [esp + 0x34]
            add esp, 4
            cmp eax, edi
            mov dword ptr [esp + 0x34], edi
            jne L0052c5bb
            mov dword ptr [esp + 0x34], esi
            mov ebp, 1
    L0052c5bb:
            cmp ebx, 1
            jne L0052c5ca
            cmp ebp, ebx
            jne L0052c5ca
            mov ebp, dword ptr [esp + 0x28]
            jmp L0052c631
    L0052c5ca:
            mov esi, ebp
            imul esi, dword ptr [esp + 0x34]
            imul ebx, esi
            push ebx
            mov dword ptr [esp + 0x14], esi
            call BrScratchAllocate
            mov edi, dword ptr [esp + 0x2c]
            add esp, 4
            test ebp, ebp
            mov dword ptr [esp + 0x2c], eax
            mov ebx, eax
            jle L0052c616
            mov esi, dword ptr [esp + 0x34]
            imul esi, dword ptr [esp + 0x38]
    L0052c5f8:
            push esi
            push edi
            push ebx
            call BrMemCpy
            mov edx, dword ptr [esp + 0x3c]
            add esp, 0xc
            add edi, edx
            add ebx, esi
            dec ebp
            jne L0052c5f8
            mov eax, dword ptr [esp + 0x2c]
            mov esi, dword ptr [esp + 0x10]
    L0052c616:
            mov ecx, dword ptr [esp + 0x38]
            push ecx
            push esi
            push eax
            call BrSwapBlock
            mov ebp, dword ptr [esp + 0x38]
            mov esi, dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x44]
            add esp, 0xc
    L0052c631:
            mov edi, dword ptr [esp + 0x24]
            lea eax, [esp + 0x18]
            mov edx, dword ptr [edi]
            push edx
            push 1
            push 4
            push eax
            call BrFileWrite
            mov ecx, dword ptr [edi]
            add esp, 0x10
            lea edx, [esp + 0x1c]
            push ecx
            push 1
            push 4
            push edx
            call BrFileWrite
            mov eax, dword ptr [edi]
            add esp, 0x10
            push eax
            push ebx
            push esi
            push ebp
            call BrFileWrite
            mov eax, dword ptr [esp + 0x38]
            add esp, 0x10
            cmp ebp, eax
            je L0052c67c
            push ebp
            call BrScratchFree
            add esp, 4
    L0052c67c:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x10
            ret 0x18
    }
}
