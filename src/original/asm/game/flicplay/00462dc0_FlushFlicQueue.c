/* Original assembly of FlushFlicQueue. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00462dc0
void C2_NAKED C2_HOOK_FASTCALL FlushFlicQueue(void) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            xor ebx, ebx
    L00462dc6:
            mov esi, dword ptr [gFirst_flic]
            cmp esi, ebx
            mov eax, esi
            je L00462ef1
    L00462dd6:
            cmp dword ptr [eax + 0x5c], ebx
            jne L00462de8
            mov eax, dword ptr [eax + 0x6c]
            cmp eax, ebx
            je L00462eb4
            jmp L00462dd6
    L00462de8:
            mov esi, 1
            mov ecx, esi
            call RemoveTransientBitmaps
            mov dword ptr [gPalette_fuck_prevention], esi
            mov dword ptr [gTransparency_on], esi
            mov esi, dword ptr [gFirst_flic]
            call PDGetTotalTime
            xor edi, edi
            cmp esi, ebx
            mov ebp, eax
            je L00462e97
    L00462e17:
            mov edx, dword ptr [esi + 0x34]
            mov ecx, dword ptr [esi + 0x30]
            mov eax, ebp
            sub eax, edx
            cmp eax, ecx
            jb L00462e31
            mov ecx, esi
            mov dword ptr [esi + 0x34], ebp
            call PlayNextFlicFrame
            jmp L00462e33
    L00462e31:
            xor eax, eax
    L00462e33:
            cmp eax, ebx
            je L00462e8e
            cmp dword ptr [esi + 0x68], ebx
            je L00462e56
            mov ecx, dword ptr [esi + 4]
            push ecx
            call BrMemFree
            mov ecx, dword ptr [esi + 0x68]
            add esp, 4
            mov dword ptr [esi + 4], ebx
            call PFfclose
            mov dword ptr [esi + 0x68], ebx
    L00462e56:
            cmp dword ptr [esi], ebx
            je L00462e5c
            mov dword ptr [esi], ebx
    L00462e5c:
            cmp edi, ebx
            je L00462e76
            mov edx, dword ptr [esi + 0x6c]
            mov eax, esi
            mov dword ptr [edi + 0x6c], edx
            mov esi, dword ptr [esi + 0x6c]
            push eax
            call BrMemFree
            add esp, 4
            jmp L00462e93
    L00462e76:
            mov eax, dword ptr [esi + 0x6c]
            mov dword ptr [gFirst_flic], eax
            mov eax, esi
            mov esi, dword ptr [esi + 0x6c]
            push eax
            call BrMemFree
            add esp, 4
            jmp L00462e93
    L00462e8e:
            mov edi, esi
            mov esi, dword ptr [esi + 0x6c]
    L00462e93:
            cmp esi, ebx
            jne L00462e17
    L00462e97:
            mov dword ptr [gTransparency_on], ebx
            mov dword ptr [gPalette_fuck_prevention], ebx
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            jmp L00462dc6
    L00462eb4:
            cmp esi, ebx
            je L00462ef1
    L00462eb8:
            mov eax, dword ptr [esi + 0x68]
            mov edi, esi
            cmp eax, ebx
            je L00462edb
            mov ecx, dword ptr [esi + 4]
            push ecx
            call BrMemFree
            mov ecx, dword ptr [esi + 0x68]
            add esp, 4
            mov dword ptr [esi + 4], ebx
            call PFfclose
            mov dword ptr [esi + 0x68], ebx
    L00462edb:
            cmp dword ptr [esi], ebx
            je L00462ee1
            mov dword ptr [esi], ebx
    L00462ee1:
            mov esi, dword ptr [esi + 0x6c]
            push edi
            call BrMemFree
            add esp, 4
            cmp esi, ebx
            jne L00462eb8
    L00462ef1:
            pop edi
            pop esi
            mov dword ptr [gFirst_flic], ebx
            pop ebp
            pop ebx
            ret
            nop
            nop
            nop
            nop
    }
}
