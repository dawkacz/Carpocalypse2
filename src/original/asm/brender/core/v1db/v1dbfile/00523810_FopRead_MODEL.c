/* Original assembly of FopRead_MODEL. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00523810
int C2_NAKED C2_HOOK_STDCALL FopRead_MODEL(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    __asm {
            push esi
            push edi
            push 0
            push 0
            push 0
            call BrModelAllocate
            mov edi, dword ptr [esp + 0x18]
            add esp, 0xc
            mov esi, eax
            mov eax, dword ptr [edi + 4]
            push esi
            push offset br_model_F
            push edi
            mov dword ptr [edi + 0xc], esi
            call dword ptr [eax + 0x20]
            push 1
            push esi
            mov dword ptr [edi + 0xc], 0
            and word ptr [esi + 0x20], 0x17
            push 8
            call DfPush
            pop edi
            xor eax, eax
            pop esi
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
    }
}
