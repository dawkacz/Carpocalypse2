/* Original assembly of FopRead_TRANSFORM. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00523c30
int C2_NAKED C2_HOOK_STDCALL FopRead_TRANSFORM(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            push ebx
            push esi
            push edi
            xor esi, esi
            mov eax, offset TransformTypes
    L00523c3e:
            cmp dword ptr [eax], ecx
            je L00523c4d
            add eax, 8
            inc esi
            cmp eax, offset br_bounds3_FM
            jb L00523c3e
    L00523c4d:
            mov eax, dword ptr [v1db+0x4b4]
            push 0x13
            push 0x34
            push eax
            call BrResAllocate
            mov ebx, dword ptr [esp + 0x1c]
            mov edi, eax
            add esp, 0xc
            mov word ptr [edi], si
            mov dword ptr [ebx + 0xc], edi
            mov esi, dword ptr [esi*8 + TransformTypes+0x4]
            test esi, esi
            je L00523c7f
            mov ecx, dword ptr [ebx + 4]
            push edi
            push esi
            push ebx
            call dword ptr [ecx + 0x20]
    L00523c7f:
            push 1
            push edi
            push 0x10
            mov dword ptr [ebx + 0xc], 0
            call DfPush
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            ret 0x10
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
