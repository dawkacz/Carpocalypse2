/* Original assembly of RemoveCarFromCrushLists. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00429d90
void C2_NAKED C2_HOOK_FASTCALL RemoveCarFromCrushLists(tCar_spec* pCar_spec) {
    __asm {
            push ecx
            mov eax, dword ptr [gCount_net_crush_detach_list]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor edx, edx
            xor ebp, ebp
            test eax, eax
            mov dword ptr [esp + 0x10], edi
            jle L00429dd9
            mov ebx, offset gNet_crush_detach_list
            mov eax, ebx
    L00429daf:
            cmp dword ptr [eax + 4], edi
            je L00429dcb
            cmp ebp, edx
            je L00429dc7
            mov ecx, 9
            mov esi, eax
            mov edi, ebx
            rep movsd
            mov edi, dword ptr [esp + 0x10]
    L00429dc7:
            inc ebp
            add ebx, 0x24
    L00429dcb:
            mov ecx, dword ptr [gCount_net_crush_detach_list]
            inc edx
            add eax, 0x24
            cmp edx, ecx
            jl L00429daf
    L00429dd9:
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            xor edx, edx
            xor ebx, ebx
            mov dword ptr [gCount_net_crush_detach_list], ebp
            test eax, eax
            jle L00429e1d
            mov ebp, offset gNet_crush_semi_detach_bit_list
            mov eax, ebp
    L00429df3:
            cmp dword ptr [eax + 4], edi
            je L00429e0f
            cmp ebx, edx
            je L00429e0b
            mov ecx, 0x13
            mov esi, eax
            mov edi, ebp
            rep movsd
            mov edi, dword ptr [esp + 0x10]
    L00429e0b:
            inc ebx
            add ebp, 0x4c
    L00429e0f:
            mov ecx, dword ptr [gCount_net_crush_semi_detach_bit_list]
            inc edx
            add eax, 0x4c
            cmp edx, ecx
            jl L00429df3
    L00429e1d:
            mov ecx, dword ptr [gCount_net_crush_full_detach_bit_list]
            xor eax, eax
            xor edx, edx
            mov dword ptr [gCount_net_crush_semi_detach_bit_list], ebx
            test ecx, ecx
            jle L00429e6a
            mov esi, offset gNet_crush_full_detach_bit_list
            mov ecx, esi
    L00429e38:
            cmp dword ptr [ecx], edi
            je L00429e5c
            cmp edx, eax
            je L00429e58
            mov edi, ecx
            mov ebx, esi
            mov ebp, dword ptr [edi]
            mov dword ptr [ebx], ebp
            mov ebp, dword ptr [edi + 4]
            mov dword ptr [ebx + 4], ebp
            mov edi, dword ptr [edi + 8]
            mov dword ptr [ebx + 8], edi
            mov edi, dword ptr [esp + 0x10]
    L00429e58:
            inc edx
            add esi, 0xc
    L00429e5c:
            mov ebx, dword ptr [gCount_net_crush_full_detach_bit_list]
            inc eax
            add ecx, 0xc
            cmp eax, ebx
            jl L00429e38
    L00429e6a:
            mov ecx, dword ptr [gCount_net_crush_reattach_bit_list]
            mov dword ptr [gCount_net_crush_full_detach_bit_list], edx
            xor eax, eax
            xor edx, edx
            test ecx, ecx
            jle L00429eb8
            mov esi, offset gNet_crush_reattach_bit_list
            mov ecx, esi
    L00429e85:
            cmp dword ptr [ecx + 4], edi
            je L00429eaa
            cmp edx, eax
            je L00429ea6
            mov edi, ecx
            mov ebx, esi
            mov ebp, dword ptr [edi]
            mov dword ptr [ebx], ebp
            mov ebp, dword ptr [edi + 4]
            mov dword ptr [ebx + 4], ebp
            mov edi, dword ptr [edi + 8]
            mov dword ptr [ebx + 8], edi
            mov edi, dword ptr [esp + 0x10]
    L00429ea6:
            inc edx
            add esi, 0xc
    L00429eaa:
            mov ebx, dword ptr [gCount_net_crush_reattach_bit_list]
            inc eax
            add ecx, 0xc
            cmp eax, ebx
            jl L00429e85
    L00429eb8:
            mov eax, dword ptr [gCount_crush_detach_list]
            mov dword ptr [gCount_net_crush_reattach_bit_list], edx
            xor edx, edx
            xor ebp, ebp
            test eax, eax
            jle L00429efc
            mov ebx, offset gCrush_detach_list
            mov eax, ebx
    L00429ed2:
            cmp dword ptr [eax + 4], edi
            je L00429eee
            cmp ebp, edx
            je L00429eea
            mov ecx, 5
            mov esi, eax
            mov edi, ebx
            rep movsd
            mov edi, dword ptr [esp + 0x10]
    L00429eea:
            inc ebp
            add ebx, 0x14
    L00429eee:
            mov ecx, dword ptr [gCount_crush_detach_list]
            inc edx
            add eax, 0x14
            cmp edx, ecx
            jl L00429ed2
    L00429efc:
            mov ecx, dword ptr [gCount_toggled_doors]
            xor eax, eax
            xor edx, edx
            mov dword ptr [gCount_crush_detach_list], ebp
            test ecx, ecx
            jle L00429f50
            mov esi, offset gToggled_doors
            mov ecx, esi
    L00429f17:
            cmp dword ptr [ecx + 4], edi
            je L00429f42
            cmp edx, eax
            je L00429f3e
            mov edi, ecx
            mov ebx, esi
            mov ebp, dword ptr [edi]
            mov dword ptr [ebx], ebp
            mov ebp, dword ptr [edi + 4]
            mov dword ptr [ebx + 4], ebp
            mov ebp, dword ptr [edi + 8]
            mov dword ptr [ebx + 8], ebp
            mov edi, dword ptr [edi + 0xc]
            mov dword ptr [ebx + 0xc], edi
            mov edi, dword ptr [esp + 0x10]
    L00429f3e:
            inc edx
            add esi, 0x10
    L00429f42:
            mov ebx, dword ptr [gCount_toggled_doors]
            inc eax
            add ecx, 0x10
            cmp eax, ebx
            jl L00429f17
    L00429f50:
            mov ebx, dword ptr [gCount_car_damage_crush_list]
            xor ecx, ecx
            xor esi, esi
            mov dword ptr [gCount_toggled_doors], edx
            test ebx, ebx
            jle L00429f89
            mov edx, offset gCar_damage_crush_list
            mov eax, edx
    L00429f6b:
            mov ebp, dword ptr [eax]
            cmp ebp, edi
            je L00429f81
            cmp esi, ecx
            je L00429f7d
            mov dword ptr [edx], ebp
            mov ebp, dword ptr [eax + 4]
            mov dword ptr [edx + 4], ebp
    L00429f7d:
            inc esi
            add edx, 8
    L00429f81:
            inc ecx
            add eax, 8
            cmp ecx, ebx
            jl L00429f6b
    L00429f89:
            mov dword ptr [gCount_car_damage_crush_list], esi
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
            nop
            nop
            nop
            nop
    }
}
