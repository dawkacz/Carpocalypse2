/* Original assembly of LoadMiscStrings. loading2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0048cfc0
void C2_NAKED C2_HOOK_FASTCALL LoadMiscStrings(void) {
    __asm {
            mov eax, dword ptr [gPedTextTxtPath]
            sub esp, 0x200
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L0048cfdd
            mov eax, 0x657da0
            mov dword ptr [gPedTextTxtPath], eax
    L0048cfdd:
            push eax
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x114]
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x110]
            call DRfopen
            mov ebp, eax
            test ebp, ebp
            jne L0048d010
            push 0x63
            call FatalError
            add esp, 4
    L0048d010:
            mov ebx, offset gMisc_strings
    L0048d015:
            mov ecx, ebp
            call PFfeof
            test eax, eax
            jne L0048d076
            lea edx, [esp + 0x10]
            mov ecx, ebp
            call GetALineAndDontArgue
            lea edi, [esp + 0x10]
            or ecx, 0xffffffff
            xor eax, eax
            push 0xab
            repne scasb
            not ecx
            push ecx
            call BrMemAllocate
            mov edx, eax
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            mov dword ptr [ebx], edx
            repne scasb
            not ecx
            sub edi, ecx
            add ebx, 4
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            cmp ebx, offset gPalette_source
            rep movsb
            jl L0048d015
    L0048d076:
            mov ecx, dword ptr [gMisc_strings+0x498]
            mov byte ptr [ecx + 1], 0
            mov ecx, dword ptr [gMisc_strings+0x498]
            mov al, byte ptr [ecx]
            cmp al, 0x43
            jne L0048d0a1
            mov byte ptr [ecx], 0x2c
            mov ecx, ebp
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x200
            ret
    L0048d0a1:
            cmp al, 0x50
            jne L0048d0ba
            mov byte ptr [ecx], 0x2e
            mov ecx, ebp
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x200
            ret
    L0048d0ba:
            cmp al, 0x53
            jne L0048d0c1
            mov byte ptr [ecx], 0x20
    L0048d0c1:
            mov ecx, ebp
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x200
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
            nop
            nop
            nop
            nop
    }
}
