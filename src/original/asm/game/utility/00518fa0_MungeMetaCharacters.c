/* Original assembly of MungeMetaCharacters. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00518fa0
void C2_NAKED C2_HOOK_FASTCALL MungeMetaCharacters(char* pText, char pMeta, const char* pRepl) {
    __asm {
            sub esp, 0xc
            push ebx
            mov byte ptr [esp + 7], dl
            push ebp
            push esi
            mov edx, ecx
            push edi
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            xor ebp, ebp
            repne scasb
            mov edi, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x18], edx
            not ecx
            dec ecx
            mov esi, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov dword ptr [esp + 0x14], esi
            test esi, esi
            mov ebx, ecx
            jle L00519033
    L00518fd7:
            mov al, byte ptr [ebp + edx]
            lea edi, [ebp + edx]
            cmp al, 0x40
            jne L0051902e
            mov al, byte ptr [esp + 0x13]
            mov cl, byte ptr [ebp + edx + 1]
            cmp cl, al
            jne L0051902e
            sub esi, ebp
            lea eax, [ebx + ebp]
            dec esi
            lea ecx, [ebp + edx + 2]
            push esi
            add eax, edx
            push ecx
            push eax
            call memmove
            mov esi, dword ptr [esp + 0x2c]
            mov ecx, ebx
            mov edx, ecx
            mov eax, dword ptr [esp + 0x20]
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov edx, dword ptr [esp + 0x24]
            and ecx, 3
            add esp, 0xc
            rep movsb
            lea ecx, [eax + ebx - 2]
            add ebp, ebx
            mov dword ptr [esp + 0x14], ecx
            mov esi, ecx
    L0051902e:
            inc ebp
            cmp ebp, esi
            jl L00518fd7
    L00519033:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
            nop
            nop
            nop
    }
}
