/* Original assembly of DrawTranslations. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00462860
void C2_NAKED C2_HOOK_FASTCALL DrawTranslations(tFlic_descriptor* pFlic_info) {
    __asm {
            push ecx
            mov eax, dword ptr [gTranslation_count]
            push ebx
            test eax, eax
            mov ebx, ecx
            mov dword ptr [esp + 4], 0
            jle L00462920
            mov eax, dword ptr [gTranslations]
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            lea edi, [eax + 4]
    L0046288c:
            mov ecx, dword ptr [edi - 4]
            mov eax, dword ptr [ebx + 0x54]
            cmp ecx, eax
            jne L00462903
            mov eax, dword ptr [edi + 8]
            mov edx, dword ptr [edi + 0x10]
            mov ecx, dword ptr [eax*4 + gTrans_fonts]
            call DRTextWidth
            mov ecx, dword ptr [edi + 0xc]
            sub ecx, 0
            je L004628d6
            dec ecx
            je L004628c9
            dec ecx
            jne L004628e0
            mov esi, dword ptr [ebx + 0x3c]
            cdq
            sub eax, edx
            mov edx, dword ptr [edi]
            sar eax, 1
            add esi, edx
            sub esi, eax
            lea ebp, [esi + eax]
            jmp L004628e0
    L004628c9:
            mov esi, dword ptr [ebx + 0x3c]
            sub esi, eax
            mov eax, dword ptr [edi]
            add esi, eax
            mov ebp, esi
            jmp L004628e0
    L004628d6:
            mov esi, dword ptr [ebx + 0x3c]
            mov ecx, dword ptr [edi]
            add esi, ecx
            lea ebp, [eax + esi]
    L004628e0:
            mov edx, dword ptr [edi + 8]
            mov ecx, dword ptr [edi + 0x10]
            push ebp
            push ecx
            mov eax, dword ptr [edx*4 + gTrans_fonts]
            mov ecx, dword ptr [ebx + 0x40]
            mov edx, dword ptr [edi + 4]
            push eax
            add ecx, edx
            mov edx, esi
            push ecx
            mov ecx, dword ptr [ebx + 0x38]
            call DRPixelmapText
    L00462903:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gTranslation_count]
            inc eax
            add edi, 0x18
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L0046288c
            pop ebp
            pop esi
            pop edi
    L00462920:
            pop ebx
            pop ecx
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
