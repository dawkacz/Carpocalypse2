/* Original assembly of FUN_0043c940. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043c940
void C2_NAKED C2_HOOK_FASTCALL FUN_0043c940(void* pParam) {
    __asm {
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            sub esp, 8
            cmp eax, 8
            push ebx
            push esi
            push edi
            mov esi, ecx
            je L0043caad
            mov ecx, dword ptr [esi + 4]
            call NetCarFromPlayerID
            mov ebx, eax
            test ebx, ebx
            je L0043caad
            mov al, byte ptr [esi + 8]
            lea ecx, [esp + 0xc]
            push ecx
            mov ecx, dword ptr [ebx + 0xe0c]
            mov edx, offset FindActorByCrushEntryID
            mov byte ptr [esp + 0x10], al
            mov dword ptr [esp + 0x14], 0
            call DRActorEnumRecurse
            neg eax
            mov edx, dword ptr [esp + 0x10]
            sbb eax, eax
            and eax, edx
            test eax, eax
            je L0043caad
            mov ecx, dword ptr [gCount_net_crush_semi_detach_bit_list]
            xor edx, edx
            test ecx, ecx
            jle L0043c9bf
            mov edi, offset gNet_crush_semi_detach_bit_list
    L0043c9af:
            cmp dword ptr [edi], eax
            je L0043caad
            inc edx
            add edi, 0x4c
            cmp edx, ecx
            jl L0043c9af
    L0043c9bf:
            lea edx, [ecx + ecx*8]
            push 0x41200000
            push 0xc1200000
            lea ecx, [ecx + edx*2]
            lea edx, [esi + 0x10]
            shl ecx, 2
            mov dword ptr [ecx + gNet_crush_semi_detach_bit_list+0x4], ebx
            mov dword ptr [ecx + gNet_crush_semi_detach_bit_list], eax
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [ecx + gNet_crush_semi_detach_bit_list+0x8], eax
            lea ecx, [ecx + gNet_crush_semi_detach_bit_list+0xc]
            call ExpandVector3
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            lea edx, [esi + 0x22]
            push 0x41200000
            push 0xc1200000
            lea ecx, [eax + eax*8]
            lea eax, [eax + ecx*2]
            lea ecx, [eax*4 + gNet_crush_semi_detach_bit_list+0x30]
            call ExpandVector3
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            lea edx, [esi + 0x28]
            push 0x41200000
            push 0xc1200000
            lea ecx, [eax + eax*8]
            lea eax, [eax + ecx*2]
            lea ecx, [eax*4 + gNet_crush_semi_detach_bit_list+0x3c]
            call ExpandVector3
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            lea edx, [esi + 0x16]
            push 0x41200000
            push 0xc1200000
            lea ecx, [eax + eax*8]
            lea eax, [eax + ecx*2]
            lea ecx, [eax*4 + gNet_crush_semi_detach_bit_list+0x18]
            call ExpandVector3
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            lea edx, [esi + 0x1c]
            push 0x41200000
            push 0xc1200000
            lea ecx, [eax + eax*8]
            lea eax, [eax + ecx*2]
            lea ecx, [eax*4 + gNet_crush_semi_detach_bit_list+0x24]
            call ExpandVector3
            mov cx, word ptr [esi + 0x2e]
            push 0x42200000
            push 0
            call DRU16ToScalar
            mov eax, dword ptr [gCount_net_crush_semi_detach_bit_list]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            inc eax
            mov dword ptr [gCount_net_crush_semi_detach_bit_list], eax
            fstp dword ptr [edx*4 + gNet_crush_semi_detach_bit_list+0x48]
    L0043caad:
            pop edi
            pop esi
            pop ebx
            add esp, 8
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
            nop
    }
}
