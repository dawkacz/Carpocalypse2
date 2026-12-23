/* Original assembly of GetThisFuckingPixelmap. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00464a70
C2_NAKED br_pixelmap* C2_HOOK_FASTCALL GetThisFuckingPixelmap(const char* path, const char* glyph_name, int loadFromDisk) {
    __asm {
            sub esp, 0x100
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            push offset gMatchString_0059b0a4
            mov edx, esi
            lea ecx, [esp + 0xc]
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 8]
            call PFfopen
            test eax, eax
            je L00464b55
            mov ecx, eax
            call PFfclose
            mov eax, dword ptr [esp + 0x10c]
            test eax, eax
            je L00464ad0
            push 0x3e8
            lea eax, [esp + 0xc]
            push offset gPixelmapBuffer
            push eax
            call BrPixelmapLoadMany
            add esp, 0xc
            mov dword ptr [gPixelmapBufferSize], eax
    L00464ad0:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 8]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push 0x2e
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0xc]
            push ecx
            call strchr
            mov byte ptr [eax], 0
            mov eax, dword ptr [gPixelmapBufferSize]
            add esp, 8
            xor esi, esi
            test eax, eax
            jbe L00464b36
            mov edi, offset gPixelmapBuffer
    L00464b13:
            mov eax, dword ptr [edi]
            test eax, eax
            je L00464b29
            mov ecx, dword ptr [eax + 4]
            lea edx, [esp + 8]
            call DRStricmp
            test eax, eax
            je L00464b43
    L00464b29:
            mov eax, dword ptr [gPixelmapBufferSize]
            inc esi
            add edi, 4
            cmp esi, eax
            jb L00464b13
    L00464b36:
            xor eax, eax
            pop edi
            pop esi
            add esp, 0x100
            ret 4
    L00464b43:
            mov eax, dword ptr [esi*4 + gPixelmapBuffer]
            pop edi
            pop esi
            add esp, 0x100
            ret 4
    L00464b55:
            push edi
            mov edx, esi
            lea ecx, [esp + 0xc]
            call PathCat
            lea ecx, [esp + 8]
            call DRImageLoad
            pop edi
            pop esi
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
    }
}
