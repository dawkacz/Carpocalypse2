/* Original assembly of GetThisFuckingPixelmapPleaseMrTwatter. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046abf0
C2_NAKED br_pixelmap* C2_HOOK_FASTCALL GetThisFuckingPixelmapPleaseMrTwatter(const char* pFolder, const char* pName) {
    __asm {
            mov eax, 0x10a0
            call _chkstk
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            push offset gMatchString_0059b0a4
            mov edx, esi
            lea ecx, [esp + 0x10]
            xor ebp, ebp
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0xc]
            call PFfopen
            test eax, eax
            je L0046acd2
            push ebx
            mov ecx, eax
            call PFfclose
            lea eax, [esp + 0x110]
            lea ecx, [esp + 0x10]
            push 0x3e8
            push eax
            push ecx
            call BrPixelmapLoadMany
            mov ebx, eax
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0xc
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x10]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push 0x2e
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x14]
            push ecx
            call strchr
            add esp, 8
            mov byte ptr [eax], 0
            test ebx, ebx
            jbe L0046acbc
            lea esi, [esp + 0x110]
    L0046ac8b:
            mov eax, dword ptr [esi]
            test eax, eax
            je L0046acb6
            mov ecx, dword ptr [eax + 4]
            lea edx, [esp + 0x10]
            call DRStricmp
            test eax, eax
            jne L0046aca5
            mov ebp, dword ptr [esi]
            jmp L0046acb6
    L0046aca5:
            mov edx, dword ptr [esi]
            push edx
            call BrPixelmapFree
            add esp, 4
            mov dword ptr [esi], 0
    L0046acb6:
            add esi, 4
            dec ebx
            jne L0046ac8b
    L0046acbc:
            xor edx, edx
            mov ecx, ebp
            call EnsurePixelmapAllowed
            mov eax, ebp
            pop ebx
            pop edi
            pop esi
            pop ebp
            add esp, 0x10a0
            ret
    L0046acd2:
            push edi
            mov edx, esi
            lea ecx, [esp + 0x10]
            call PathCat
            lea ecx, [esp + 0xc]
            call DRImageLoad
            mov esi, eax
            xor edx, edx
            mov ecx, esi
            call EnsurePixelmapAllowed
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            add esp, 0x10a0
            ret
            nop
            nop
    }
}
