/* Original assembly of DRPixelmapLoadMany. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00514570
int C2_NAKED C2_HOOK_FASTCALL DRPixelmapLoadMany(const char* texturePathNoExt, br_pixelmap** pixelmaps, size_t capacity) {
    __asm {
            sub esp, 0x304
            xor eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            mov ebx, edx
            sub edi, ecx
            lea edx, [esp + 0x14]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            lea edx, [esp + 0x14]
            rep movsb
            mov edi, 0x65599c
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            xor edx, edx
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x14]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov ebp, ecx
            lea eax, [ebp - 1]
            test eax, eax
            je L005145f9
            mov ecx, dword ptr [gDir_separator]
            mov cl, byte ptr [ecx]
    L005145ec:
            cmp byte ptr [esp + eax + 0x14], cl
            je L005145f7
            dec eax
            jne L005145ec
            jmp L005145f9
    L005145f7:
            mov edx, eax
    L005145f9:
            mov ecx, edx
            lea esi, [esp + 0x14]
            mov eax, ecx
            lea edi, [esp + 0x214]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov byte ptr [esp + edx + 0x214], 0
            mov al, byte ptr [esp + 0x214]
            test al, al
            je L00514628
            inc edx
    L00514628:
            lea ecx, [esp + edx + 0x14]
            xor eax, eax
            cmp byte ptr [ecx], 0x2e
            je L0051465f
            mov esi, edx
            lea edx, [esp + 0x114]
            sub esi, edx
    L0051463e:
            lea edx, [esp + eax + 0x114]
            add edx, esi
            cmp edx, ebp
            je L0051465f
            mov dl, byte ptr [eax + ecx]
            mov byte ptr [esp + eax + 0x114], dl
            mov dl, byte ptr [eax + ecx + 1]
            inc eax
            cmp dl, 0x2e
            jne L0051463e
    L0051465f:
            mov ecx, dword ptr [gPixelFlags]
            mov edx, dword ptr [gRender_palette]
            mov byte ptr [esp + eax + 0x114], 0
            lea eax, [esp + 0x10]
            push eax
            push ecx
            push edx
            lea edx, [esp + 0x120]
            lea ecx, [esp + 0x220]
            call DRLdImg
            test eax, eax
            mov dword ptr [ebx], eax
            je L005146ad
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jne L005146ad
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x304
            ret 4
    L005146ad:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x304
            ret 4
            nop
            nop
            nop
            nop
    }
}
