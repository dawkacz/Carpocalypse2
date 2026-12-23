/* Original assembly of LoadCarCrush. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042a280
int C2_NAKED C2_HOOK_FASTCALL LoadCarCrush(tCar_crush_buffer* pCar_crush_buffer, const char* pPath, tBrender_storage* pBrender_storage, tCar_crush_spec** pCar_crush_spec) {
    __asm {
            sub esp, 0x11c
            push ebx
            push esi
            push edi
            mov edi, dword ptr [esp + 0x130]
            mov esi, edx
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [edi], 0
            mov dword ptr [ecx], 0
            mov edx, 0x58f9e0
            mov ecx, esi
            call DRfopen
            mov ebx, eax
            test ebx, ebx
            jne L0042a2c5
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret 8
    L0042a2c5:
            push ebp
            lea edx, [esp + 0x2c]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea eax, [esp + 0x24]
            lea ecx, [esp + 0x2c]
            push eax
            push offset gMatchString_0058f9d4
            push ecx
            call sscanf
            add esp, 0xc
            cmp eax, 1
            je L0042a2ff
            push 4
            push 0
            push esi
            push 0xab
            call FatalError
            add esp, 0x10
    L0042a2ff:
            mov eax, dword ptr [esp + 0x24]
            cmp eax, 0x64
            jle L0042a319
            sub eax, 0x64
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], eax
            jmp L0042a321
    L0042a319:
            mov dword ptr [esp + 0x20], 1
    L0042a321:
            cmp eax, 4
            je L0042a337
            push 4
            push eax
            push esi
            push 0xab
            call FatalError
            add esp, 0x10
    L0042a337:
            push 0x8a
            push 0x57c
            call BrMemAllocate
            mov ebp, eax
            add esp, 8
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [edi], ebp
            lea eax, [ebp + 0x44]
            lea esi, [ebp + 0x2c]
            mov dword ptr [esp + 0x10], 3
    L0042a35f:
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], 2
    L0042a36b:
            mov ecx, ebx
            call GetAnInt
            test eax, eax
            mov dword ptr [esi], eax
            je L0042a3ab
            cmp eax, 2
            jle L0042a387
            push 0x7a
            call FatalError
            add esp, 4
    L0042a387:
            mov eax, dword ptr [esi]
            xor edi, edi
            test eax, eax
            jle L0042a3ab
            mov ebp, dword ptr [esp + 0x18]
    L0042a393:
            mov ecx, ebx
            call GetAScalar
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            mov eax, dword ptr [esi]
            inc edi
            add ebp, 4
            cmp edi, eax
            jl L0042a393
            mov ebp, dword ptr [esp + 0x1c]
    L0042a3ab:
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            add edx, 0x10
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x14], eax
            jne L0042a36b
            mov ecx, dword ptr [esp + 0x10]
            mov eax, edx
            dec ecx
            mov dword ptr [esp + 0x10], ecx
            jne L0042a35f
            mov ecx, ebx
            mov byte ptr [ebp + 0x134], 0
            mov byte ptr [ebp + 0x144], 0
            call GetAScalar
            fstp dword ptr [ebp + 0x148]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp + 0x14c]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp + 0x150]
            xor esi, esi
            mov ecx, ebx
            mov dword ptr [ebp + 0x270], esi
            mov dword ptr [ebp + 0x2b0], esi
            mov byte ptr [ebp + 0x4b8], 0
            call GetAScalar
            fstp dword ptr [ebp + 0x4bc]
            mov ecx, ebx
            call GetAScalar
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x10]
            push edx
            push eax
            fstp dword ptr [ebp + 0x4c0]
            lea edx, [esp + 0x24]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            push esi
            push 1
            mov dword ptr [ebp + 0x558], ecx
            mov dword ptr [ebp + 0x55c], edx
            mov dword ptr [ebp + 0x560], eax
            call BrActorAllocate
            add esp, 8
            mov dword ptr [ebp + 0x4d0], eax
            push esi
            push esi
            call BrActorAllocate
            mov ecx, dword ptr [ebp + 0x4d0]
            add esp, 8
            mov dword ptr [ebp + 0x4cc], eax
            push ecx
            push eax
            call BrActorAdd
            mov edx, dword ptr [ebp + 0x4cc]
            add esp, 8
            push offset gMatchString_0058f9cc
            push edx
            call BrResStrDup
            mov ecx, dword ptr [ebp + 0x4cc]
            mov esi, dword ptr [esp + 0x13c]
            add esp, 8
            mov dword ptr [ecx + 0x14], eax
            mov edx, dword ptr [esi]
            mov eax, dword ptr [esp + 0x20]
            mov ecx, ebx
            mov dword ptr [edx + 0x1c], eax
            call GetAnInt
            mov edi, dword ptr [esp + 0x28]
            mov dword ptr [edi], eax
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x578], eax
            mov eax, dword ptr [edi]
            test eax, eax
            je L0042a530
            cmp eax, 0x40
            jle L0042a4f0
            push 0x7c
            call FatalError
            add esp, 4
    L0042a4f0:
            mov byte ptr [gCrush_data_entry_counter], 1
            mov eax, dword ptr [edi]
            xor esi, esi
            test eax, eax
            jle L0042a530
            mov ebp, dword ptr [esp + 0x130]
            add edi, 4
    L0042a509:
            push 0x8a
            push 0x40
            call BrMemAllocate
            add esp, 8
            mov edx, eax
            mov ecx, ebx
            mov dword ptr [edi], eax
            push ebp
            call LoadCarCrushDataEntry
            inc esi
            add edi, 4
            mov edx, dword ptr [esp + 0x28]
            cmp esi, dword ptr [edx]
            jl L0042a509
    L0042a530:
            mov ecx, ebx
            call PFfclose
            xor eax, eax
            pop ebp
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret 8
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
