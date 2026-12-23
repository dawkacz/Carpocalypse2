/* Original assembly of BrModelSave. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00524960
br_uint_32 C2_NAKED C2_HOOK_CDECL BrModelSave(char* filename, br_model* ptr) {
    __asm {
            mov eax, dword ptr [esp + 4]
            push edi
            push 0xc
            push 1
            push eax
            call DfOpen
            mov edi, eax
            test edi, edi
            jne L00524977
            pop edi
            ret
    L00524977:
            push esi
            push 0xface
            push edi
            call FopWrite_FILE_INFO
            lea ecx, [esp + 0x10]
            test ecx, ecx
            je L005249b8
            push ebx
            lea esi, [esp + 0x14]
            mov ebx, 1
    L00524995:
            mov edx, dword ptr [esi]
            push edi
            push edx
            call WriteModel
            add esp, 8
            add esi, 4
            dec ebx
            jne L00524995
            pop ebx
            mov esi, 1
            push edi
            call DfClose
            mov eax, esi
            pop esi
            pop edi
            ret
    L005249b8:
            push edi
            push offset WriteModel
            push 0
            call BrModelEnum
            add esp, 0xc
            push 0
            call BrModelCount
            add esp, 4
            mov esi, eax
            push edi
            call DfClose
            mov eax, esi
            pop esi
            pop edi
            ret
    }
}
