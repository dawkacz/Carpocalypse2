/* Original assembly of FopRead_MATERIAL_INDEX. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00523400
int C2_NAKED C2_HOOK_STDCALL FopRead_MATERIAL_INDEX(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    __asm {
            sub esp, 0x104
            mov eax, dword ptr [esp + 0x114]
            mov edx, dword ptr [v1db+0x4b4]
            push ebp
            push 9
            lea ebp, [eax + 1]
            lea ecx, [ebp*4]
            push ecx
            push edx
            call BrResAllocate
            add esp, 0xc
            cmp ebp, 1
            mov dword ptr [esp + 4], eax
            mov dword ptr [eax], 0
            jbe L0052346d
            push edi
            mov edi, dword ptr [esp + 0x110]
            push esi
            push ebx
            lea esi, [eax + 4]
            lea ebx, [ebp - 1]
    L00523449:
            mov eax, dword ptr [edi + 4]
            lea ecx, [esp + 0x14]
            push ecx
            push edi
            call dword ptr [eax + 0x38]
            push eax
            call BrMaterialFind
            mov dword ptr [esi], eax
            add esp, 4
            add esi, 4
            dec ebx
            jne L00523449
            mov eax, dword ptr [esp + 0x10]
            pop ebx
            pop esi
            pop edi
    L0052346d:
            push ebp
            push eax
            push 5
            call DfPush
            xor eax, eax
            pop ebp
            add esp, 0x104
            ret 0x10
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
            nop
    }
}
