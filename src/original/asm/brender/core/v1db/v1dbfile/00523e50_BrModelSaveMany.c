/* Original assembly of BrModelSaveMany. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00523e50
br_uint_32 C2_NAKED C2_HOOK_CDECL BrModelSaveMany(char* filename, br_model** models, br_uint_16 num) {
    __asm {
            mov eax, dword ptr [esp + 4]
            push edi
            push 0xc
            push 1
            push eax
            call DfOpen
            mov edi, eax
            test edi, edi
            jne L00523e67
            pop edi
            ret
    L00523e67:
            push esi
            push 0xface
            push edi
            call FopWrite_FILE_INFO
            mov esi, dword ptr [esp + 0x10]
            test esi, esi
            je L00523eac
            push ebp
            mov ebp, dword ptr [esp + 0x18]
            and ebp, 0xffff
            jle L00523e9e
            push ebx
            mov ebx, ebp
    L00523e8b:
            mov ecx, dword ptr [esi]
            push edi
            push ecx
            call WriteModel
            add esp, 8
            add esi, 4
            dec ebx
            jne L00523e8b
            pop ebx
    L00523e9e:
            mov esi, ebp
            pop ebp
            push edi
            call DfClose
            mov eax, esi
            pop esi
            pop edi
            ret
    L00523eac:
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
