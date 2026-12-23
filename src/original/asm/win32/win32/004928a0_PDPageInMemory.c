/* Original assembly of PDPageInMemory. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004928a0
void C2_NAKED C2_HOOK_FASTCALL PDPageInMemory(void *pMemory) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            push edi
            mov esi, ecx
            push 0x74
            push esi
            mov dword ptr [esp + 0x18], esi
            _emit 0xff
        _emit 0x15
        _emit 0x78
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            jne L00492943
            cmp word ptr [esi + 0x72], 0x4948
            jne L00492943
            test esi, esi
            je L00492943
            mov ecx, dword ptr [gPage_size]
    L004928ce:
            mov eax, dword ptr [esp + 0x10]
            lea ebx, [eax + 0x74]
    L004928d5:
            mov eax, dword ptr [ebx]
            mov ebp, eax
            and ebp, 0x5ffffffc
            je L00492934
            test al, 1
            jne L00492930
            test ecx, ecx
            lea edi, [ebp - 4]
            lea esi, [ebx + 0x10]
            jne L00492906
            push offset gSystem_info
            _emit 0xff
        _emit 0x15
        _emit 0x50
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [gSystem_info]
            mov dword ptr [gPage_size], ecx
    L00492906:
            mov eax, ecx
            shl eax, 4
            cmp eax, edi
            jae L00492930
    L0049290f:
            shl ecx, 4
            mov edx, esi
            sub edx, ecx
            lea ecx, [edx + eax]
            mov dl, byte ptr [edx + eax]
            mov byte ptr [ecx], dl
            mov cl, byte ptr [esi + eax]
            mov byte ptr [esi + eax], cl
            mov ecx, dword ptr [gPage_size]
            add eax, ecx
            cmp eax, edi
            jb L0049290f
    L00492930:
            add ebx, ebp
            jmp L004928d5
    L00492934:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 0x48]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jne L004928ce
    L00492943:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
