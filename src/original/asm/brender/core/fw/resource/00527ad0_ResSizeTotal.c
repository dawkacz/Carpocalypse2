/* Original assembly of ResSizeTotal. resource.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00527ad0
br_uint_32 C2_NAKED C2_HOOK_CDECL ResSizeTotal(void* vres, br_uint_32* ptotal) {
    __asm {
    L00527ad0:
            push ebx
            push esi
            mov esi, dword ptr [esp + 0xc]
            push edi
            mov eax, esi
            mov dl, byte ptr [esi - 1]
            lea ecx, [esi - 1]
            test dl, dl
            jne L00527aef
    L00527ae3:
            mov eax, ecx
            mov bl, byte ptr [eax - 1]
            lea ecx, [eax - 1]
            test bl, bl
            je L00527ae3
    L00527aef:
            xor ecx, ecx
            xor ebx, ebx
            mov cl, byte ptr [eax - 0xb]
            mov bl, byte ptr [eax - 0xc]
            mov ch, byte ptr [eax - 0xa]
            mov edi, dword ptr [esp + 0x14]
            shl ecx, 8
            or ecx, ebx
            mov eax, esi
            sub ecx, 6
            shl ecx, 4
            add edi, ecx
            test dl, dl
            jne L00527b1b
    L00527b13:
            mov cl, byte ptr [eax - 2]
            dec eax
            test cl, cl
            je L00527b13
    L00527b1b:
            mov esi, dword ptr [eax - 0x10]
            test esi, esi
            je L00527b57
    L00527b22:
            xor edx, edx
            mov dl, byte ptr [esi + 0xf]
            mov eax, dword ptr [edx*4 + fw+0x18]
            mov eax, dword ptr [eax + 0x10]
            test eax, eax
            jg L00527b3a
            mov eax, 4
    L00527b3a:
            lea ecx, [eax + esi + 0x17]
            dec eax
            not eax
            and ecx, eax
            push edi
            push ecx
            call L00527ad0
            add esp, 8
            test eax, eax
            jne L00527b57
            mov esi, dword ptr [esi]
            test esi, esi
            jne L00527b22
    L00527b57:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            ret
            nop
            nop
            nop
    }
}
