/* Original assembly of BrResSizeTotal. resource.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00527a30
br_uint_32 C2_NAKED C2_HOOK_CDECL BrResSizeTotal(void* vres) {
    __asm {
            push ecx
            push ebx
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            mov dword ptr [esp + 0xc], 0
            mov eax, esi
            mov dl, byte ptr [esi - 1]
            lea ecx, [esi - 1]
            test dl, dl
            jne L00527a58
    L00527a4c:
            mov eax, ecx
            mov bl, byte ptr [eax - 1]
            lea ecx, [eax - 1]
            test bl, bl
            je L00527a4c
    L00527a58:
            xor ecx, ecx
            xor ebx, ebx
            mov cl, byte ptr [eax - 0xb]
            mov bl, byte ptr [eax - 0xc]
            mov ch, byte ptr [eax - 0xa]
            mov eax, esi
            shl ecx, 8
            or ecx, ebx
            sub ecx, 6
            shl ecx, 4
            test dl, dl
            lea edi, [esp + ecx + 0xc]
            jne L00527a82
    L00527a7a:
            mov cl, byte ptr [eax - 2]
            dec eax
            test cl, cl
            je L00527a7a
    L00527a82:
            mov esi, dword ptr [eax - 0x10]
            test esi, esi
            je L00527abe
    L00527a89:
            xor edx, edx
            mov dl, byte ptr [esi + 0xf]
            mov eax, dword ptr [edx*4 + fw+0x18]
            mov eax, dword ptr [eax + 0x10]
            test eax, eax
            jg L00527aa1
            mov eax, 4
    L00527aa1:
            lea ecx, [eax + esi + 0x17]
            dec eax
            not eax
            and ecx, eax
            push edi
            push ecx
            call ResSizeTotal
            add esp, 8
            test eax, eax
            jne L00527abe
            mov esi, dword ptr [esi]
            test esi, esi
            jne L00527a89
    L00527abe:
            mov eax, dword ptr [esp + 0xc]
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret
    }
}
