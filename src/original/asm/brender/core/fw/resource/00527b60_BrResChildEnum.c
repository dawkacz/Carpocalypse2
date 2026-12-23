/* Original assembly of BrResChildEnum. resource.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00527b60
br_uint_32 C2_NAKED C2_HOOK_CDECL BrResChildEnum(void* vres, br_resenum_cbfn* callback, void* arg) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            push ebx
            push esi
            push edi
            mov dl, byte ptr [ecx - 1]
            lea eax, [ecx - 1]
            test dl, dl
            jne L00527b7d
    L00527b71:
            mov ecx, eax
            mov dl, byte ptr [ecx - 1]
            lea eax, [ecx - 1]
            test dl, dl
            je L00527b71
    L00527b7d:
            mov esi, dword ptr [ecx - 0x10]
            test esi, esi
            je L00527bbe
            mov edi, dword ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0x14]
    L00527b8c:
            xor eax, eax
            mov al, byte ptr [esi + 0xf]
            mov ecx, dword ptr [eax*4 + fw+0x18]
            mov eax, dword ptr [ecx + 0x10]
            test eax, eax
            jg L00527ba4
            mov eax, 4
    L00527ba4:
            lea edx, [eax + esi + 0x17]
            dec eax
            not eax
            and edx, eax
            push edi
            push edx
            call ebx
            add esp, 8
            test eax, eax
            jne L00527bc0
            mov esi, dword ptr [esi]
            test esi, esi
            jne L00527b8c
    L00527bbe:
            xor eax, eax
    L00527bc0:
            pop edi
            pop esi
            pop ebx
            ret
    }
}
