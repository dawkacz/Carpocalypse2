/* Original assembly of FUN_0043cd60. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043cd60
void C2_NAKED C2_HOOK_FASTCALL FUN_0043cd60(void* pParam) {
    __asm {
            push ecx
            mov eax, dword ptr [gCount_net_crush_reattach_bit_list]
            push ebx
            push ebp
            push esi
            cmp eax, 8
            push edi
            mov ebx, ecx
            je L0043ce46
            mov ecx, dword ptr [ebx + 4]
            call NetCarFromPlayerID
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            je L0043ce46
            mov ebp, dword ptr [eax + 0x18d4]
            test ebp, ebp
            je L0043cdbe
            mov esi, dword ptr [ebp + 0x2b0]
            xor ecx, ecx
            test esi, esi
            jle L0043cdbe
            mov al, byte ptr [ebx + 8]
            lea edx, [ebp + 0x2bc]
    L0043cda8:
            mov edi, dword ptr [edx]
            cmp byte ptr [edi + 0x190], al
            je L0043ce4c
            inc ecx
            add edx, 0x14
            cmp ecx, esi
            jl L0043cda8
    L0043cdbe:
            xor edi, edi
    L0043cdc0:
            test edi, edi
            jne L0043ce03
            test ebp, ebp
            je L0043cdfd
            mov esi, dword ptr [ebp + 0x270]
            xor ecx, ecx
            test esi, esi
            jle L0043cdfd
            mov al, byte ptr [ebx + 8]
            lea edx, [ebp + 0x27c]
    L0043cddd:
            mov edi, dword ptr [edx]
            cmp byte ptr [edi + 0x190], al
            je L0043cdf1
            inc ecx
            add edx, 0x14
            cmp ecx, esi
            jl L0043cddd
            jmp L0043cdfd
    L0043cdf1:
            lea ecx, [ecx + ecx*4]
            mov edi, dword ptr [ebp + ecx*4 + 0x274]
            jmp L0043cdff
    L0043cdfd:
            xor edi, edi
    L0043cdff:
            test edi, edi
            je L0043ce46
    L0043ce03:
            mov edx, dword ptr [gCount_net_crush_reattach_bit_list]
            xor ecx, ecx
            test edx, edx
            jle L0043ce20
            mov esi, offset gNet_crush_reattach_bit_list
    L0043ce14:
            cmp dword ptr [esi], edi
            je L0043ce46
            inc ecx
            add esi, 0xc
            cmp ecx, edx
            jl L0043ce14
    L0043ce20:
            mov eax, dword ptr [esp + 0x10]
            lea ecx, [edx + edx*2]
            shl ecx, 2
            inc edx
            mov dword ptr [ecx + gNet_crush_reattach_bit_list+0x4], eax
            mov dword ptr [ecx + gNet_crush_reattach_bit_list], edi
            mov eax, dword ptr [ebx + 0xc]
            mov dword ptr [gCount_net_crush_reattach_bit_list], edx
            mov dword ptr [ecx + gNet_crush_reattach_bit_list+0x8], eax
    L0043ce46:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L0043ce4c:
            lea eax, [ecx + ecx*4]
            mov edi, dword ptr [ebp + eax*4 + 0x2b4]
            jmp L0043cdc0
            nop
            nop
            nop
            nop
            nop
    }
}
