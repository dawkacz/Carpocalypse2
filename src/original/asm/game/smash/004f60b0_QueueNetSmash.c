/* Original assembly of QueueNetSmash. smash.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f60b0
void C2_NAKED C2_HOOK_FASTCALL QueueNetSmash(tQueued_net_smash* pSmash) {
    __asm {
            mov eax, dword ptr [gPHIL_last_physics_tick]
            push esi
            test eax, eax
            push edi
            mov edx, ecx
            je L004f611d
            cmp eax, dword ptr [edx + 4]
            jae L004f611d
            xor eax, eax
            mov edi, offset gQueued_net_smashes
    L004f60c9:
            mov ecx, dword ptr [edi + 4]
            test ecx, ecx
            je L004f60dc
            inc eax
            add edi, 0x38
            cmp eax, 0x32
            jl L004f60c9
            pop edi
            pop esi
            ret
    L004f60dc:
            mov eax, dword ptr [gNet_mode]
            mov ecx, 0xe
            mov esi, edx
            cmp eax, 2
            rep movsd
            jne L004f6124
            mov eax, dword ptr [gCount_host_smashes]
            cmp eax, 0x3e8
            jge L004f6124
            mov esi, dword ptr [gNet_host_smashes]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            inc eax
            mov dword ptr [gCount_host_smashes], eax
            lea edi, [esi + ecx*8]
            mov ecx, 0xe
            mov esi, edx
            rep movsd
            pop edi
            pop esi
            ret
    L004f611d:
            mov ecx, edx
            call DoNetSmash
    L004f6124:
            pop edi
            pop esi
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
    }
}
