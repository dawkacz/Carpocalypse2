/* Original assembly of MungeMetaCharactersChar. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00519040
void C2_NAKED C2_HOOK_FASTCALL MungeMetaCharactersChar(char* pText, char pMeta, char pChar) {
    __asm {
            sub esp, 0xc
            mov al, byte ptr [esp + 0x10]
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            mov byte ptr [esp + 0x20], al
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            mov byte ptr [esp + 0x13], dl
            dec ecx
            mov edx, ecx
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            mov byte ptr [esp + 0x21], 0
            repne scasb
            not ecx
            dec ecx
            xor ebp, ebp
            mov esi, ecx
            mov dword ptr [esp + 0x14], edx
            test edx, edx
            mov dword ptr [esp + 0x18], esi
            jle L005190e0
    L00519084:
            mov al, byte ptr [ebp + ebx]
            lea edi, [ebp + ebx]
            cmp al, 0x40
            jne L005190db
            mov cl, byte ptr [esp + 0x13]
            mov al, byte ptr [ebp + ebx + 1]
            cmp al, cl
            jne L005190db
            sub edx, ebp
            lea eax, [esi + ebp]
            dec edx
            add eax, ebx
            push edx
            lea edx, [ebp + ebx + 2]
            push edx
            push eax
            call memmove
            mov ecx, esi
            lea esi, [esp + 0x2c]
            mov edx, ecx
            mov eax, dword ptr [esp + 0x24]
            shr ecx, 2
            rep movsd
            mov ecx, edx
            add esp, 0xc
            and ecx, 3
            add ebp, eax
            rep movsb
            mov ecx, dword ptr [esp + 0x14]
            mov esi, eax
            lea edx, [ecx + eax - 2]
            mov dword ptr [esp + 0x14], edx
    L005190db:
            inc ebp
            cmp ebp, edx
            jl L00519084
    L005190e0:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
