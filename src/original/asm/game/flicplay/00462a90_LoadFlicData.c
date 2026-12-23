/* Original assembly of LoadFlicData. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00462a90
int C2_NAKED C2_HOOK_FASTCALL LoadFlicData(char* pName, tU8** pData, tU32* pData_length) {
    __asm {
            sub esp, 0x100
            push ebx
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            cmp dword ptr [edi], 0
            jne L00462b5a
            mov eax, dword ptr [gPlay_from_disk]
            test eax, eax
            jne L00462b61
            call PossibleService
            mov edx, offset gApplication_path
            lea ecx, [esp + 0xc]
            push offset gMatchString_0059ac9c
            call PathCat
            lea edx, [esp + 0xc]
            lea ecx, [esp + 0xc]
            push esi
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0xc]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L00462af9
            pop edi
            pop esi
            pop ebx
            add esp, 0x100
            ret 4
    L00462af9:
            mov ecx, esi
            call GetFileLength
            mov ebx, dword ptr [esp + 0x110]
            push 0xfd
            push eax
            mov dword ptr [ebx], eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [edi], eax
            test eax, eax
            jne L00462b32
            mov ecx, esi
            call PFfclose
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x100
            ret 4
    L00462b32:
            mov ecx, dword ptr [ebx]
            push esi
            push ecx
            mov edx, 1
            mov ecx, eax
            call PFfread
            mov ecx, esi
            call PFfclose
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            add esp, 0x100
            ret 4
    L00462b5a:
            mov ecx, edi
            call MAMSLock
    L00462b61:
            pop edi
            pop esi
            mov eax, 1
            pop ebx
            add esp, 0x100
            ret 4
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
