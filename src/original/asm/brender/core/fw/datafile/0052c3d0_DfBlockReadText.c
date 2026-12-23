/* Original assembly of DfBlockReadText. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c3d0
C2_NAKED void* C2_HOOK_STDCALL DfBlockReadText(br_datafile* df, void* base, int* count, int size, int mtype) {
    __asm {
            sub esp, 0xc
            lea eax, [esp]
            lea ecx, [esp + 4]
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x18]
            push esi
            push edi
            push eax
            push ecx
            push ebp
            call TextReadLine
            push offset gMatchString_00667d0c
            mov edx, dword ptr [esp + 0x18]
            push edx
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052c40e
            push offset gMatchString_00667d14
            call BrFailure
            add esp, 4
    L0052c40e:
            mov eax, dword ptr [esp + 0x10]
            push 0
            push 0
            push eax
            call BrStrToUL
            add esp, 0xc
            lea ecx, [esp + 0x10]
            lea edx, [esp + 0x14]
            mov ebx, eax
            push ecx
            push edx
            push ebp
            mov dword ptr [esp + 0x24], ebx
            call TextReadLine
            push offset gMatchString_00667d20
            mov eax, dword ptr [esp + 0x18]
            push eax
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052c458
            push offset gMatchString_00667d28
            call BrFailure
            add esp, 4
    L0052c458:
            mov ecx, dword ptr [esp + 0x10]
            push 0
            push 0
            push ecx
            call BrStrToUL
            mov ecx, dword ptr [esp + 0x38]
            add esp, 0xc
            cmp eax, ecx
            je L0052c47e
            push offset gMatchFloat_00667d30
            call BrFailure
            add esp, 4
    L0052c47e:
            mov edi, dword ptr [esp + 0x24]
            mov esi, dword ptr [esp + 0x28]
            test edi, edi
            jne L0052c4b0
            mov eax, dword ptr [ebp + 0xc]
            test eax, eax
            jne L0052c496
            mov eax, dword ptr [fw+0x438]
    L0052c496:
            mov ecx, ebx
            mov edx, dword ptr [esp + 0x30]
            imul ecx, dword ptr [esp + 0x2c]
            push edx
            push ecx
            push eax
            call BrResAllocate
            add esp, 0xc
            mov edi, eax
            jmp L0052c4c2
    L0052c4b0:
            cmp dword ptr [esi], ebx
            jge L0052c4c2
            push ebx
            push offset gMatchFloat_00667d44
            call BrFailure
            add esp, 8
    L0052c4c2:
            mov dword ptr [esi], ebx
            imul ebx, dword ptr [esp + 0x2c]
            xor esi, esi
            mov byte ptr [esp + 0x22], 0
            test ebx, ebx
            jle L0052c54c
    L0052c4d4:
            lea edx, [esp + 0x10]
            lea eax, [esp + 0x14]
            push edx
            push eax
            push ebp
            call TextReadLine
            push 0x10
            push 0
            mov ecx, dword ptr [esp + 0x1c]
            push ecx
            call BrStrToL
            add esp, 0xc
            cmp esi, eax
            je L0052c506
            push offset gMatchFloat_00667d68
            call BrFailure
            add esp, 4
    L0052c506:
            mov eax, dword ptr [esp + 0x10]
            mov cl, byte ptr [eax]
            test cl, cl
            je L0052c548
    L0052c510:
            mov dl, byte ptr [eax + 1]
            test dl, dl
            je L0052c548
            mov byte ptr [esp + 0x20], cl
            mov dl, byte ptr [eax + 1]
            push 0x10
            lea eax, [esp + 0x24]
            push 0
            push eax
            mov byte ptr [esp + 0x2d], dl
            call BrStrToUL
            mov byte ptr [esi + edi], al
            mov eax, dword ptr [esp + 0x1c]
            add eax, 2
            add esp, 0xc
            mov dword ptr [esp + 0x10], eax
            inc esi
            mov cl, byte ptr [eax]
            test cl, cl
            jne L0052c510
    L0052c548:
            cmp esi, ebx
            jl L0052c4d4
    L0052c54c:
            mov ecx, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x18]
            push ecx
            push edx
            push edi
            call BrSwapBlock
            add esp, 0xc
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x14
            nop
            nop
            nop
            nop
            nop
    }
}
