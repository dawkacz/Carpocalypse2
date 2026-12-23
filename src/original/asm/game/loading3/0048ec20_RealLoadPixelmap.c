/* Original assembly of RealLoadPixelmap. loading3.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0048ec20
C2_NAKED br_pixelmap* C2_HOOK_FASTCALL RealLoadPixelmap(const char* pPath_name) {
    __asm {
            mov eax, 0x11a4
            call _chkstk
            push ebx
            push esi
            push edi
            mov ebx, ecx
            push 0x2e
            push ebx
            call strrchr
            add esp, 8
            test eax, eax
            jne L0048ec4c
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov eax, ecx
            add eax, ebx
    L0048ec4c:
            sub eax, ebx
            cmp eax, 4
            jne L0048ec6c
            mov ecx, eax
            mov edi, offset gMatchString_00657d10
            mov esi, ebx
            xor eax, eax
            repe cmpsb
            jne L0048ec6c
            pop edi
            pop esi
            pop ebx
            add esp, 0x11a4
            ret
    L0048ec6c:
            call PossibleService
            mov eax, dword ptr [gGraf_spec_index]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            lea ecx, [esp + 0x10]
            mov eax, dword ptr [edx*4 + gGraf_specs+0x1c]
            mov edx, offset gApplication_path
            push eax
            call PathCat
            lea edx, [esp + 0x10]
            lea ecx, [esp + 0x10]
            push 0x657a18
            call PathCat
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x110]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x110]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            sub edx, 4
            rep movsb
            lea edi, [esp + 0x110]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov byte ptr [ecx + edx], al
            call AllowOpenToFail
            mov edx, dword ptr [gDisableTiffConversion]
            mov eax, dword ptr [gPixelFlags]
            mov ecx, dword ptr [gRender_palette]
            test edx, edx
            je L0048ed40
            lea eax, [esp + 0x210]
            push 0x3e8
            push eax
            lea edx, [esp + 0x118]
            lea ecx, [esp + 0x18]
            call LoadBunchOfPixies
            test eax, eax
            je L0048ed34
            mov esi, dword ptr [esp + 0x210]
            mov dword ptr [esp + 0xc], 0
            jmp L0048ed5b
    L0048ed34:
            mov dword ptr [esp + 0xc], 1
            xor esi, esi
            jmp L0048ed5b
    L0048ed40:
            lea edx, [esp + 0xc]
            or al, 0x40
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x11c]
            lea ecx, [esp + 0x1c]
            call LoadTiffTexture_Ex
            mov esi, eax
    L0048ed5b:
            call DoNotAllowOpenToFail
            test esi, esi
            jne L0048edec
            mov eax, dword ptr [gPedTexturePath]
            mov edx, offset gApplication_path
            push eax
            lea ecx, [esp + 0x14]
            call PathCat
            mov edx, dword ptr [gDisableTiffConversion]
            mov eax, dword ptr [gPixelFlags]
            mov ecx, dword ptr [gRender_palette]
            test edx, edx
            je L0048edd1
            lea ecx, [esp + 0x210]
            push 0x3e8
            push ecx
            lea edx, [esp + 0x118]
            lea ecx, [esp + 0x18]
            call LoadBunchOfPixies
            test eax, eax
            jne L0048edbe
            mov eax, esi
            pop edi
            pop esi
            pop ebx
            add esp, 0x11a4
            ret
    L0048edbe:
            mov esi, dword ptr [esp + 0x210]
            mov eax, esi
            pop edi
            pop esi
            pop ebx
            add esp, 0x11a4
            ret
    L0048edd1:
            lea edx, [esp + 0xc]
            or al, 0x40
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x11c]
            lea ecx, [esp + 0x1c]
            call LoadTiffTexture_Ex
            mov esi, eax
    L0048edec:
            mov eax, esi
            pop edi
            pop esi
            pop ebx
            add esp, 0x11a4
            ret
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
