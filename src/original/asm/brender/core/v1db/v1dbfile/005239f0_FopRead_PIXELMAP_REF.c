/* Original assembly of FopRead_PIXELMAP_REF. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005239f0
int C2_NAKED C2_HOOK_STDCALL FopRead_PIXELMAP_REF(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            sub esp, 0x100
            mov eax, offset MaterialMaps
            push esi
            push edi
            xor esi, esi
    L00523a03:
            cmp ecx, dword ptr [eax]
            je L00523a12
            add eax, 0xc
            inc esi
            cmp eax, offset gMatchData_0066394c
            jb L00523a03
    L00523a12:
            push 0
            push 3
            call DfTop
            lea esi, [esi + esi*2]
            mov edi, eax
            shl esi, 2
            lea edx, [esp + 8]
            mov eax, dword ptr [esi + MaterialMaps+0x8]
            push edx
            test eax, eax
            mov eax, dword ptr [esp + 0x110]
            push eax
            mov ecx, dword ptr [eax + 4]
            je L00523a48
            call dword ptr [ecx + 0x38]
            push eax
            call BrTableFind
            jmp L00523a51
    L00523a48:
            call dword ptr [ecx + 0x38]
            push eax
            call BrMapFind
    L00523a51:
            mov ecx, dword ptr [esi + MaterialMaps+0x4]
            add esp, 4
            mov dword ptr [ecx + edi], eax
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x100
            ret 0x10
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
