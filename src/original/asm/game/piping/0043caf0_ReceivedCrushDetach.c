/* Original assembly of ReceivedCrushDetach. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043caf0
void C2_NAKED C2_HOOK_FASTCALL ReceivedCrushDetach(tU8* pContents) {
    __asm {
            mov eax, dword ptr [gCount_net_crush_detach_list]
            sub esp, 8
            cmp eax, 8
            push ebx
            push esi
            push edi
            mov edi, ecx
            je L0043cbc1
            mov ecx, dword ptr [edi + 4]
            call NetCarFromPlayerID
            mov ebx, eax
            test ebx, ebx
            je L0043cbc1
            mov al, byte ptr [edi + 8]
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
            je L0043cbc1
            mov ecx, dword ptr [gCount_net_crush_detach_list]
            xor edx, edx
            test ecx, ecx
            jle L0043cb67
            mov esi, offset gNet_crush_detach_list
    L0043cb5b:
            cmp dword ptr [esi], eax
            je L0043cbc1
            inc edx
            add esi, 0x24
            cmp edx, ecx
            jl L0043cb5b
    L0043cb67:
            lea ecx, [ecx + ecx*8]
            push 0x41200000
            shl ecx, 2
            push 0xc1200000
            mov dword ptr [ecx + gNet_crush_detach_list+0x4], ebx
            mov dword ptr [ecx + gNet_crush_detach_list], eax
            mov edx, dword ptr [edi + 0xc]
            mov dword ptr [ecx + gNet_crush_detach_list+0x8], edx
            lea edx, [edi + 0x10]
            lea ecx, [ecx + gNet_crush_detach_list+0xc]
            call ExpandVector3
            mov eax, dword ptr [gCount_net_crush_detach_list]
            lea edx, [edi + 0x16]
            push 0x41200000
            push 0xc1200000
            lea eax, [eax + eax*8]
            lea ecx, [eax*4 + gNet_crush_detach_list+0x18]
            call ExpandVector3
            inc dword ptr [gCount_net_crush_detach_list]
    L0043cbc1:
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
    }
}
