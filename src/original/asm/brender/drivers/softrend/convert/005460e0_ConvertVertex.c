/* Original assembly of ConvertVertex. convert.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005460e0
void C2_NAKED C2_HOOK_STDCALL ConvertVertex(brp_vertex* dest, brp_vertex* src) {
    __asm {
            mov eax, dword ptr [rend+0x4c]
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0xc]
            mov ecx, dword ptr [eax + 0x20]
            push esi
            test ecx, ecx
            push edi
            je L0054610d
            mov edx, dword ptr [esp + 0x18]
            mov eax, ebp
            sub edx, ebp
    L005460fc:
            test cl, 1
            je L00546106
            fld dword ptr [edx + eax]
            _emit 0xd9
        _emit 0x18
    L00546106:
            add eax, 4
            shr ecx, 1
            jne L005460fc
    L0054610d:
            mov ecx, dword ptr [rend+0x4c]
            mov ebx, dword ptr [ecx + 0x24]
            test ebx, ebx
            je L0054613e
            mov edi, dword ptr [esp + 0x18]
            mov esi, ebp
            sub edi, ebp
    L00546122:
            test bl, 1
            je L00546137
            fld dword ptr [esi + edi]
            _emit 0xd8
        _emit 0x0d
        _emit 0x20
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            call _ftol
            mov dword ptr [esi], eax
    L00546137:
            add esi, 4
            shr ebx, 1
            jne L00546122
    L0054613e:
            mov edx, dword ptr [rend+0x4c]
            mov ebx, dword ptr [edx + 0x28]
            test ebx, ebx
            je L00546169
            mov edi, dword ptr [esp + 0x18]
            mov esi, ebp
            sub edi, ebp
    L00546153:
            test bl, 1
            je L00546162
            fld dword ptr [esi + edi]
            call _ftol
            mov dword ptr [esi], eax
    L00546162:
            add esi, 4
            shr ebx, 1
            jne L00546153
    L00546169:
            mov eax, dword ptr [rend+0x4c]
            mov ecx, dword ptr [eax + 0x28]
            mov esi, dword ptr [eax + 0x20]
            mov edx, dword ptr [eax + 0x24]
            or ecx, esi
            or ecx, edx
            xor ecx, 0xffff
            je L0054619c
            mov edx, dword ptr [esp + 0x18]
            mov eax, ebp
            sub edx, ebp
    L0054618b:
            test cl, 1
            je L00546195
            mov esi, dword ptr [eax + edx]
            mov dword ptr [eax], esi
    L00546195:
            add eax, 4
            shr ecx, 1
            jne L0054618b
    L0054619c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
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
