/* Original assembly of DfBlockWriteText. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c250
int C2_NAKED C2_HOOK_STDCALL DfBlockWriteText(br_datafile* df, void* base, int block_size, int block_stride, int block_count, int size) {
    __asm {
            sub esp, 8
            mov ecx, dword ptr [esp + 0x14]
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x24]
            mov eax, ebp
            mov edx, dword ptr [esp + 0x20]
            imul eax, ecx
            push esi
            cmp edx, ecx
            push edi
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x2c], ecx
            jne L0052c27d
            mov dword ptr [esp + 0x2c], eax
            mov ebp, 1
    L0052c27d:
            mov ebx, dword ptr [esp + 0x30]
            cmp ebx, 1
            jne L0052c290
            cmp ebp, ebx
            jne L0052c290
            mov ebp, dword ptr [esp + 0x20]
            jmp L0052c2f7
    L0052c290:
            mov esi, ebp
            imul esi, dword ptr [esp + 0x2c]
            imul ebx, esi
            push ebx
            mov dword ptr [esp + 0x18], esi
            call BrScratchAllocate
            mov edi, dword ptr [esp + 0x24]
            add esp, 4
            test ebp, ebp
            mov dword ptr [esp + 0x24], eax
            mov ebx, eax
            jle L0052c2dc
            mov esi, dword ptr [esp + 0x2c]
            imul esi, dword ptr [esp + 0x30]
    L0052c2be:
            push esi
            push edi
            push ebx
            call BrMemCpy
            mov edx, dword ptr [esp + 0x34]
            add esp, 0xc
            add edi, edx
            add ebx, esi
            dec ebp
            jne L0052c2be
            mov eax, dword ptr [esp + 0x24]
            mov esi, dword ptr [esp + 0x14]
    L0052c2dc:
            mov ecx, dword ptr [esp + 0x30]
            push ecx
            push esi
            push eax
            call BrSwapBlock
            mov ebp, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x1c]
            mov ebx, dword ptr [esp + 0x3c]
            add esp, 0xc
    L0052c2f7:
            mov edi, dword ptr [esp + 0x1c]
            push eax
            push offset gMatchFloat_00667cdc
            mov edx, dword ptr [edi]
            push edx
            call BrFilePrintf
            mov eax, dword ptr [edi]
            add esp, 0xc
            push ebx
            push offset gMatchFloat_00667ce8
            push eax
            call BrFilePrintf
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            imul eax, dword ptr [esp + 0x30]
            xor esi, esi
            mov dword ptr [esp + 0x30], eax
            test eax, eax
            jle L0052c38e
    L0052c330:
            mov eax, esi
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 0x1f
            xor eax, edx
            mov ebx, eax
            sub ebx, edx
            jne L0052c35c
            mov edx, dword ptr [edi]
            xor ecx, ecx
            mov cl, byte ptr [ebp + esi]
            push ecx
            push esi
            push offset gMatchString_00667cf4
            push edx
            call BrFilePrintf
            add esp, 0x10
            jmp L0052c373
    L0052c35c:
            mov ecx, dword ptr [edi]
            xor eax, eax
            mov al, byte ptr [ebp + esi]
            push eax
            push offset gMatchString_00667d04
            push ecx
            call BrFilePrintf
            add esp, 0xc
    L0052c373:
            cmp ebx, 0x1f
            jne L0052c385
            mov edx, dword ptr [edi]
            push edx
            push 0xa
            call BrFilePutChar
            add esp, 8
    L0052c385:
            mov eax, dword ptr [esp + 0x30]
            inc esi
            cmp esi, eax
            jl L0052c330
    L0052c38e:
            mov eax, esi
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 0x1f
            xor eax, edx
            sub eax, edx
            je L0052c3ab
            mov eax, dword ptr [edi]
            push eax
            push 0xa
            call BrFilePutChar
            add esp, 8
    L0052c3ab:
            cmp ebp, dword ptr [esp + 0x20]
            je L0052c3ba
            push ebp
            call BrScratchFree
            add esp, 4
    L0052c3ba:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 8
            ret 0x18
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
