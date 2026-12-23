/* Original assembly of AddToFlicQueue. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00462f00
void C2_NAKED C2_HOOK_FASTCALL AddToFlicQueue(int pIndex, int pX, int pY, int pMust_finish) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [gFirst_flic]
            push edi
            xor ebp, ebp
            xor edi, edi
            cmp esi, ebp
            mov dword ptr [esp + 0x10], edx
            mov ebx, ecx
            je L00462f76
    L00462f19:
            cmp dword ptr [esi + 0x3c], edx
            jne L00462f29
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esi + 0x40]
            cmp ecx, eax
            je L00462f34
    L00462f29:
            mov edi, esi
            mov esi, dword ptr [esi + 0x6c]
            cmp esi, ebp
            jne L00462f19
            jmp L00462f76
    L00462f34:
            cmp dword ptr [esi + 0x68], ebp
            je L00462f53
            mov ecx, dword ptr [esi + 4]
            push ecx
            call BrMemFree
            mov ecx, dword ptr [esi + 0x68]
            add esp, 4
            mov dword ptr [esi + 4], ebp
            call PFfclose
            mov dword ptr [esi + 0x68], ebp
    L00462f53:
            cmp dword ptr [esi], ebp
            je L00462f59
            mov dword ptr [esi], ebp
    L00462f59:
            cmp edi, ebp
            je L00462f65
            mov edx, dword ptr [esi + 0x6c]
            mov dword ptr [edi + 0x6c], edx
            jmp L00462f6d
    L00462f65:
            mov eax, dword ptr [esi + 0x6c]
            mov dword ptr [gFirst_flic], eax
    L00462f6d:
            push esi
            call BrMemFree
            add esp, 4
    L00462f76:
            mov ecx, ebx
            call LoadFlic
            push 0xfd
            push 0x70
            call BrMemAllocate
            mov dword ptr [eax + 0x6c], ebp
            mov edx, dword ptr [gFirst_flic]
            add esp, 8
            cmp edx, ebp
            jne L00462fa0
            mov dword ptr [gFirst_flic], eax
            jmp L00462fb3
    L00462fa0:
            mov ecx, dword ptr [edx + 0x6c]
            cmp ecx, ebp
            je L00462fb0
    L00462fa7:
            mov edx, ecx
            mov ecx, dword ptr [edx + 0x6c]
            cmp ecx, ebp
            jne L00462fa7
    L00462fb0:
            mov dword ptr [edx + 0x6c], eax
    L00462fb3:
            mov esi, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
            cmp esi, ebp
            mov dword ptr [eax + 0x34], ebp
            mov dword ptr [eax + 0x54], ebx
            mov dword ptr [eax + 0x5c], ecx
            mov dword ptr [eax + 4], ebp
            jge L00462fd5
            lea edx, [ebx + ebx*8]
            mov esi, dword ptr [edx*4 + gMain_flic_list+0x18]
    L00462fd5:
            mov edx, dword ptr [esp + 0x10]
            cmp edx, ebp
            jge L00462fe7
            lea ecx, [ebx + ebx*8]
            mov edx, dword ptr [ecx*4 + gMain_flic_list+0x14]
    L00462fe7:
            push 0x14
            lea ecx, [ebx + ebx*8]
            push esi
            push edx
            mov edx, dword ptr [gBack_screen]
            shl ecx, 2
            push edx
            mov edx, dword ptr [ecx + gMain_flic_list+0x1c]
            push edx
            mov edx, dword ptr [ecx + gMain_flic_list+0x20]
            mov ecx, dword ptr [ecx + gMain_flic_list]
            push edx
            push eax
            mov edx, ebx
            call StartFlic
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 8
            nop
            nop
            nop
            nop
    }
}
