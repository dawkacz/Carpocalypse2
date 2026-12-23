/* Original assembly of BrActorSearchMany. actsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051df00
br_uint_32 C2_NAKED C2_HOOK_CDECL BrActorSearchMany(br_actor* root, char* pattern, br_actor** actors, int max) {
    __asm {
    L0051df00:
            mov ecx, dword ptr [esp + 8]
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x18]
            push esi
            push edi
            xor edi, edi
            test ecx, ecx
            je L0051df44
            cmp byte ptr [ecx], 0x2f
            jne L0051df23
    L0051df17:
            mov al, byte ptr [ecx + 1]
            inc ecx
            cmp al, 0x2f
            je L0051df17
            mov dword ptr [esp + 0x18], ecx
    L0051df23:
            mov al, byte ptr [ecx]
            mov edi, ecx
            test al, al
            je L0051df37
    L0051df2b:
            cmp al, 0x2f
            je L0051df37
            mov al, byte ptr [edi + 1]
            inc edi
            test al, al
            jne L0051df2b
    L0051df37:
            cmp byte ptr [edi], 0x2f
            jne L0051df44
    L0051df3c:
            mov al, byte ptr [edi + 1]
            inc edi
            cmp al, 0x2f
            je L0051df3c
    L0051df44:
            mov eax, dword ptr [esp + 0x14]
            mov ebx, dword ptr [eax + 8]
            test ebx, ebx
            je L0051df96
            mov esi, dword ptr [esp + 0x1c]
            jmp L0051df59
    L0051df55:
            mov ecx, dword ptr [esp + 0x18]
    L0051df59:
            test ebp, ebp
            jle L0051df96
            mov edx, dword ptr [ebx + 0x14]
            push edx
            push ecx
            call BrNamePatternMatch
            add esp, 8
            test eax, eax
            je L0051df90
            test edi, edi
            je L0051df8a
            cmp byte ptr [edi], 0
            je L0051df8a
            push ebp
            push esi
            push edi
            push ebx
            call L0051df00
            add esp, 0x10
            lea esi, [esi + eax*4]
            sub ebp, eax
            jmp L0051df90
    L0051df8a:
            mov dword ptr [esi], ebx
            add esi, 4
            dec ebp
    L0051df90:
            mov ebx, dword ptr [ebx]
            test ebx, ebx
            jne L0051df55
    L0051df96:
            mov eax, dword ptr [esp + 0x20]
            pop edi
            sub eax, ebp
            pop esi
            pop ebp
            pop ebx
            ret
    }
}
