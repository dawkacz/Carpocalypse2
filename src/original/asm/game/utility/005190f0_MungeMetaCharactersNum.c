/* Original assembly of MungeMetaCharactersNum. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005190f0
void C2_NAKED C2_HOOK_FASTCALL MungeMetaCharactersNum(char* pText, char pMeta, int pNum) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [esp + 0x1c]
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            push eax
            lea ecx, [esp + 0x1c]
            push 0x58f418
            mov byte ptr [esp + 0x1b], dl
            push ecx
            call sprintf
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0xc
            repne scasb
            not ecx
            dec ecx
            lea edi, [esp + 0x18]
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            xor ebp, ebp
            mov esi, ecx
            mov dword ptr [esp + 0x2c], edx
            test edx, edx
            mov dword ptr [esp + 0x14], esi
            jle L0051919a
    L0051913e:
            mov al, byte ptr [ebp + ebx]
            lea edi, [ebp + ebx]
            cmp al, 0x40
            jne L00519195
            mov al, byte ptr [esp + 0x13]
            mov cl, byte ptr [ebp + ebx + 1]
            cmp cl, al
            jne L00519195
            sub edx, ebp
            lea ecx, [ebp + ebx + 2]
            dec edx
            push edx
            lea edx, [esi + ebp]
            add edx, ebx
            push ecx
            push edx
            call memmove
            mov ecx, esi
            lea esi, [esp + 0x24]
            mov eax, ecx
            add esp, 0xc
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x14]
            and ecx, 3
            add ebp, eax
            rep movsb
            mov ecx, dword ptr [esp + 0x2c]
            mov esi, eax
            lea edx, [ecx + eax - 2]
            mov dword ptr [esp + 0x2c], edx
    L00519195:
            inc ebp
            cmp ebp, edx
            jl L0051913e
    L0051919a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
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
    }
}
