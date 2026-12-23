/* Original assembly of UpdateCrushPainList. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043ceb0
void C2_NAKED C2_HOOK_FASTCALL UpdateCrushPainList(void) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            push ebx
            push ebp
            push esi
            xor esi, esi
            xor ebp, ebp
            test eax, eax
            push edi
            mov dword ptr [esp + 0x10], esi
            jle L0043cf43
            mov edi, offset gNet_crush_semi_detach_bit_list
            mov ebx, offset gNet_crush_semi_detach_bit_list+0x24
            mov dword ptr [esp + 0x14], edi
    L0043ced6:
            mov eax, dword ptr [ebx - 0x1c]
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            cmp eax, ecx
            mov dword ptr [esp + 0x18], 1
            ja L0043cf0c
            lea ecx, [ebx - 0xc]
            push ebx
            lea edx, [ebx + 0xc]
            push ecx
            lea eax, [ebx - 0x18]
            push edx
            mov edx, dword ptr [ebx + 0x24]
            lea ecx, [esp + 0x24]
            push eax
            push ecx
            mov ecx, dword ptr [ebx - 0x20]
            push edx
            mov edx, dword ptr [ebx - 0x24]
            call SemiDetachBit
    L0043cf0c:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0043cf36
            cmp esi, ebp
            je L0043cf26
            lea esi, [ebx - 0x24]
            mov ecx, 0x13
            rep movsd
            mov esi, dword ptr [esp + 0x10]
    L0043cf26:
            mov edi, dword ptr [esp + 0x14]
            inc esi
            add edi, 0x4c
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], edi
    L0043cf36:
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            inc ebp
            add ebx, 0x4c
            cmp ebp, eax
            jl L0043ced6
    L0043cf43:
            mov eax, dword ptr [gCount_net_crush_detach_list]
            mov dword ptr [gCount_net_crush_semi_detach_bit_list], esi
            xor esi, esi
            xor ebp, ebp
            test eax, eax
            mov dword ptr [esp + 0x10], esi
            jle L0043cfb1
            mov edi, offset gNet_crush_detach_list
            mov ebx, offset gNet_crush_detach_list+0xc
            mov dword ptr [esp + 0x14], edi
    L0043cf68:
            mov eax, dword ptr [gPHIL_last_physics_tick]
            mov ecx, dword ptr [ebx - 4]
            cmp ecx, eax
            ja L0043cf82
            mov edx, dword ptr [ebx - 0xc]
            mov ecx, dword ptr [ebx - 8]
            push ebx
            call DetachBit
            jmp L0043cfa4
    L0043cf82:
            cmp esi, ebp
            je L0043cf94
            lea esi, [ebx - 0xc]
            mov ecx, 9
            rep movsd
            mov esi, dword ptr [esp + 0x10]
    L0043cf94:
            mov edi, dword ptr [esp + 0x14]
            inc esi
            add edi, 0x24
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], edi
    L0043cfa4:
            mov eax, dword ptr [gCount_net_crush_detach_list]
            inc ebp
            add ebx, 0x24
            cmp ebp, eax
            jl L0043cf68
    L0043cfb1:
            mov eax, dword ptr [gCount_net_crush_full_detach_bit_list]
            xor ebx, ebx
            xor edi, edi
            mov dword ptr [gCount_net_crush_detach_list], esi
            test eax, eax
            jle L0043d01a
            mov ebp, offset gNet_crush_full_detach_bit_list
            mov esi, ebp
    L0043cfcb:
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov eax, dword ptr [esi + 8]
            cmp eax, ecx
            ja L0043cff1
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [esi]
            call FullyDetachBit
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [edx + 0x18d4]
            call MungeDetachLists
            jmp L0043d00d
    L0043cff1:
            cmp ebx, edi
            je L0043d009
            mov eax, esi
            mov ecx, ebp
            mov edx, dword ptr [eax]
            mov dword ptr [ecx], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [ecx + 8], eax
    L0043d009:
            inc ebx
            add ebp, 0xc
    L0043d00d:
            mov eax, dword ptr [gCount_net_crush_full_detach_bit_list]
            inc edi
            add esi, 0xc
            cmp edi, eax
            jl L0043cfcb
    L0043d01a:
            mov eax, dword ptr [gCount_net_crush_reattach_bit_list]
            xor ecx, ecx
            cmp eax, ecx
            mov dword ptr [gCount_net_crush_full_detach_bit_list], ebx
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x20], ecx
            jle L0043d1ba
            mov eax, offset gNet_crush_reattach_bit_list
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x24], eax
    L0043d044:
            mov edx, dword ptr [gPHIL_last_physics_tick]
            mov esi, dword ptr [eax + 8]
            cmp esi, edx
            ja L0043d16a
            mov ebx, dword ptr [eax + 4]
            mov ebp, dword ptr [eax]
            xor eax, eax
            mov esi, dword ptr [ebx + 0x18d4]
            cmp ebp, eax
            jne L0043d0db
            mov ecx, dword ptr [esi + 0x2b0]
            xor ebp, ebp
            cmp ecx, eax
            jle L0043d095
            lea edi, [esi + 0x2b8]
    L0043d078:
            mov eax, dword ptr [edi - 4]
            mov edx, dword ptr [edi]
            push 0
            push eax
            mov ecx, ebx
            call ReAttachBit
            mov eax, dword ptr [esi + 0x2b0]
            inc ebp
            add edi, 0x14
            cmp ebp, eax
            jl L0043d078
    L0043d095:
            mov eax, dword ptr [esi + 0x270]
            xor ebp, ebp
            cmp eax, ebp
            mov dword ptr [esi + 0x2b0], ebp
            jle L0043d0cc
            lea edi, [esi + 0x274]
    L0043d0ad:
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [edi]
            push ecx
            push edx
            mov edx, dword ptr [edi + 4]
            mov ecx, ebx
            call ReAttachBit
            mov eax, dword ptr [esi + 0x270]
            inc ebp
            add edi, 0x14
            cmp ebp, eax
            jl L0043d0ad
    L0043d0cc:
            mov dword ptr [esi + 0x270], 0
            jmp L0043d198
    L0043d0db:
            mov ecx, dword ptr [esi + 0x2b0]
            mov dword ptr [esp + 0x1c], eax
            cmp ecx, eax
            jle L0043d122
            lea edi, [esi + 0x2b8]
    L0043d0ef:
            cmp dword ptr [edi - 4], ebp
            jne L0043d10c
            mov edx, dword ptr [edi]
            push 0
            push ebp
            mov ecx, ebx
            call ReAttachBit
            mov ecx, esi
            call MungeDetachLists
            mov eax, 1
    L0043d10c:
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esi + 0x2b0]
            inc ecx
            add edi, 0x14
            cmp ecx, edx
            mov dword ptr [esp + 0x1c], ecx
            jl L0043d0ef
    L0043d122:
            test eax, eax
            jne L0043d198
            mov edx, dword ptr [esi + 0x270]
            test edx, edx
            jle L0043d198
            lea ecx, [esi + 0x274]
    L0043d136:
            cmp dword ptr [ecx], ebp
            je L0043d144
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L0043d136
            jmp L0043d198
    L0043d144:
            lea eax, [eax + eax*4]
            mov ecx, dword ptr [esi + eax*4 + 0x27c]
            mov edx, dword ptr [esi + eax*4 + 0x278]
            lea eax, [esi + eax*4]
            push ecx
            push ebp
            mov ecx, ebx
            call ReAttachBit
            mov ecx, esi
            call MungeDetachLists
            jmp L0043d198
    L0043d16a:
            cmp dword ptr [esp + 0x10], ecx
            je L0043d184
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax]
            mov dword ptr [edx], ecx
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [edx + 8], eax
    L0043d184:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            inc ecx
            add eax, 0xc
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], eax
    L0043d198:
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x24]
            mov edx, dword ptr [gCount_net_crush_reattach_bit_list]
            inc ecx
            add eax, 0xc
            cmp ecx, edx
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x24], eax
            jl L0043d044
    L0043d1ba:
            mov ecx, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [gCount_net_crush_reattach_bit_list], ecx
            pop ebx
            add esp, 0x18
            ret
            nop
            nop
            nop
            nop
    }
}
