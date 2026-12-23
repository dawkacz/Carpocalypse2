/* Original assembly of ARDoSingleSession. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00402ab0
void C2_NAKED C2_HOOK_FASTCALL ARDoSingleSession(int pType, uintptr_t pOwner, void* pData, tU32 pSize) {
    __asm {
            mov eax, dword ptr [gPipe_buffer_start]
            push esi
            push edi
            mov edi, edx
            test eax, eax
            mov esi, ecx
            je L00402bbc
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00402bbc
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L00402bbc
            mov eax, dword ptr [gReentrancy_count]
            push ebx
            test eax, eax
            je L00402afd
            mov ecx, dword ptr [gLocal_buffer]
            mov edx, dword ptr [ecx]
            xor ecx, ecx
            mov dword ptr [eax*4 + gReentrancy_array_base_minus_one], edx
            call EndPipingSession2
    L00402afd:
            mov ecx, dword ptr [gReentrancy_count]
            mov eax, dword ptr [gLocal_buffer]
            inc ecx
            mov dword ptr [gReentrancy_count], ecx
            mov dword ptr [eax], esi
            mov ecx, dword ptr [gLocal_buffer]
            mov dword ptr [ecx + 4], 0
            mov ecx, dword ptr [gLocal_buffer]
            mov eax, dword ptr [gPipe_buffer_start]
            mov dword ptr [gLocal_buffer_size], 8
            lea edx, [ecx + 8]
            test eax, eax
            mov dword ptr [gMr_chunky], edx
            je L00402bb1
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00402bb1
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L00402bb1
            mov eax, dword ptr [esp + 0x14]
            lea edx, [eax + 0xc]
            cmp edx, 0x3a98
            jae L00402bb1
            mov ebx, dword ptr [ecx + 4]
            inc ebx
            mov dword ptr [ecx + 4], ebx
            mov ecx, dword ptr [gMr_chunky]
            mov dword ptr [ecx], edi
            mov esi, dword ptr [gMr_chunky]
            add esi, 4
            test eax, eax
            mov dword ptr [gMr_chunky], esi
            je L00402b9d
            mov esi, dword ptr [esp + 0x10]
            mov edi, dword ptr [gMr_chunky]
            mov ecx, eax
            mov ebx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00402b9d:
            mov ecx, dword ptr [gMr_chunky]
            mov dword ptr [gLocal_buffer_size], edx
            add ecx, eax
            mov dword ptr [gMr_chunky], ecx
    L00402bb1:
            mov ecx, 1
            call EndPipingSession2
            pop ebx
    L00402bbc:
            pop edi
            pop esi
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
            nop
            nop
            nop
            nop
            nop
    }
}
