/* Original assembly of ReceivedFullDetachBit. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043cbd0
void C2_NAKED C2_HOOK_FASTCALL ReceivedFullDetachBit(tU8* pParam) {
    __asm {
            mov eax, dword ptr [gCount_net_crush_full_detach_bit_list]
            sub esp, 0x48
            cmp eax, 8
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            je L0043cd44
            mov ecx, dword ptr [ebp + 4]
            call NetCarFromPlayerID
            mov ebx, eax
            test ebx, ebx
            je L0043cd44
            mov eax, dword ptr [ebx + 0x18d4]
            test eax, eax
            je L0043cc2d
            mov edi, dword ptr [eax + 0x270]
            xor ecx, ecx
            test edi, edi
            jle L0043cc2d
            mov dl, byte ptr [ebp + 8]
            add eax, 0x27c
    L0043cc17:
            mov esi, dword ptr [eax]
            cmp byte ptr [esi + 0x190], dl
            je L0043cd4c
            inc ecx
            add eax, 0x14
            cmp ecx, edi
            jl L0043cc17
    L0043cc2d:
            xor eax, eax
    L0043cc2f:
            test eax, eax
            jne L0043cd05
            mov al, byte ptr [ebp + 8]
            lea ecx, [esp + 0x14]
            push ecx
            mov ecx, dword ptr [ebx + 0xe0c]
            mov edx, offset FindActorByCrushEntryID
            mov byte ptr [esp + 0x18], al
            mov dword ptr [esp + 0x1c], 0
            call DRActorEnumRecurse
            mov esi, eax
            mov ecx, dword ptr [esp + 0x18]
            neg esi
            sbb esi, esi
            and esi, ecx
            test esi, esi
            je L0043cd44
            push 0x41200000
            push 0xc1200000
            lea edx, [ebp + 0x10]
            lea ecx, [esp + 0x3c]
            call ExpandVector3
            lea edx, [ebp + 0x16]
            lea ecx, [esp + 0x28]
            push 0x41200000
            push 0xc1200000
            call ExpandVector3
            lea edx, [ebp + 0x1c]
            lea ecx, [esp + 0x1c]
            push 0x41200000
            push 0xc1200000
            call ExpandVector3
            lea edx, [ebp + 0x22]
            lea ecx, [esp + 0x40]
            push 0x41200000
            push 0xc1200000
            call ExpandVector3
            lea edx, [ebp + 0x28]
            lea ecx, [esp + 0x4c]
            push 0x41200000
            push 0xc1200000
            call ExpandVector3
            lea edx, [esp + 0x1c]
            lea eax, [esp + 0x28]
            push edx
            lea ecx, [esp + 0x44]
            push eax
            lea edx, [esp + 0x3c]
            push ecx
            lea eax, [esp + 0x1c]
            push edx
            push eax
            push 0
            mov edx, esi
            mov ecx, ebx
            call SemiDetachBit
            test eax, eax
            je L0043cd44
    L0043cd05:
            mov edx, dword ptr [gCount_net_crush_full_detach_bit_list]
            xor ecx, ecx
            test edx, edx
            jle L0043cd22
            mov edi, offset gNet_crush_full_detach_bit_list+0x4
    L0043cd16:
            cmp dword ptr [edi], eax
            je L0043cd44
            inc ecx
            add edi, 0xc
            cmp ecx, edx
            jl L0043cd16
    L0043cd22:
            lea ecx, [edx + edx*2]
            shl ecx, 2
            inc edx
            mov dword ptr [ecx + gNet_crush_full_detach_bit_list], ebx
            mov dword ptr [ecx + gNet_crush_full_detach_bit_list+0x4], eax
            mov eax, dword ptr [ebp + 0xc]
            mov dword ptr [gCount_net_crush_full_detach_bit_list], edx
            mov dword ptr [ecx + gNet_crush_full_detach_bit_list+0x8], eax
    L0043cd44:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret
    L0043cd4c:
            mov eax, esi
            jmp L0043cc2f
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
