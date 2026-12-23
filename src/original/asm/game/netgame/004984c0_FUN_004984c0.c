/* Original assembly of FUN_004984c0. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004984c0
void C2_NAKED C2_HOOK_FASTCALL FUN_004984c0(tNet_message_chunk_car_reposition* pContents) {
    __asm {
            push ecx
            mov edx, dword ptr [gNumber_of_net_players]
            push ebx
            push esi
            xor esi, esi
            xor eax, eax
            test edx, edx
            push edi
            mov ebx, ecx
            jle L004984fe
            mov edi, dword ptr [ebx + 4]
            mov ecx, offset gNet_players+0x24
    L004984dc:
            cmp dword ptr [ecx], edi
            je L004984ed
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004984dc
            jmp L004984fe
    L004984ed:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov esi, dword ptr [ecx*4 + gNet_players+0xc8]
    L004984fe:
            test esi, esi
            je L004985de
            mov edi, dword ptr [esi + 0x10]
            mov dword ptr [esi + 0x1d0], 0
            mov dx, word ptr [ebx + 2]
            add edi, 0x2c
            push edx
            push edi
            call BrMatrix34RotateY
            add esp, 8
            lea edx, [ebx + 8]
            lea ecx, [edi + 0x24]
            push 0x43fa0000
            push 0xc3fa0000
            call ExpandVector3
            mov eax, dword ptr [esi + 8]
            add eax, 0x8c
            push edi
            push eax
            call BrMatrix34Copy
            mov eax, dword ptr [esi + 8]
            add esp, 8
            mov ecx, dword ptr [eax + 0xb0]
            mov dword ptr [esi + 0x4c], ecx
            mov edx, dword ptr [eax + 0xb4]
            mov dword ptr [esi + 0x50], edx
            mov eax, dword ptr [eax + 0xb8]
            mov dword ptr [esi + 0x54], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0xb0]
            mov dword ptr [eax + 0x80], ecx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0xb4]
            mov dword ptr [eax + 0x84], edx
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0xb8]
            mov dword ptr [eax + 0x88], ecx
            mov eax, dword ptr [esi + 0xc]
            cmp eax, 7
            jl L004985de
            mov edx, dword ptr [ebx + 0x10]
            mov eax, dword ptr [esi + 0x18a4]
            cmp edx, eax
            jbe L004985de
            sub edx, eax
            cmp edx, 0x186a0
            jb L004985d0
            mov ecx, esi
            call TotallyRepairACar
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 0x27c]
            mov dword ptr [esi + 0x18a4], eax
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret
    L004985d0:
            lea ecx, [esp + 0xc]
            push ecx
            mov ecx, esi
            call ComputeCarImpact
            fstp st(0)
    L004985de:
            pop edi
            pop esi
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
            nop
            nop
    }
}
