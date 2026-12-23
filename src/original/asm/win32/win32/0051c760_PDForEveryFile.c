/* Original assembly of PDForEveryFile. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051c760
void C2_NAKED C2_HOOK_FASTCALL PDForEveryFile(const char *pThe_path, tPDForEveryFile_cbfn pAction_routine) {
    __asm {
            sub esp, 0x444
            lea eax, [esp + 0x340]
            push ebx
            push esi
            push eax
            mov ebx, edx
            mov esi, ecx
            push 0x104
            _emit 0xff
        _emit 0x15
        _emit 0x68
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push esi
            _emit 0xff
        _emit 0x15
        _emit 0x84
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L0051c833
            mov ecx, dword ptr [gMatchString_006572c0]
            mov dx, word ptr [gMatchData_006572c4]
            mov dword ptr [esp + 0x248], ecx
            lea eax, [esp + 8]
            push edi
            lea ecx, [esp + 0x24c]
            push eax
            push ecx
            mov word ptr [esp + 0x258], dx
            _emit 0xff
        _emit 0x15
        _emit 0x88
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov edi, eax
            cmp edi, -1
            je L0051c824
            lea edx, [esp + 0x38]
            push ebp
            push edx
            mov edx, esi
            lea ecx, [esp + 0x154]
            call PathCat
            lea ecx, [esp + 0x150]
            call ebx
            _emit 0x8b
        _emit 0x2d
        _emit 0x8c
        _emit 0x90
        _emit 0x58
        _emit 0x00
            lea eax, [esp + 0x10]
            push eax
            push edi
            call ebp
            test eax, eax
            je L0051c81c
    L0051c7f4:
            lea ecx, [esp + 0x3c]
            mov edx, esi
            push ecx
            lea ecx, [esp + 0x154]
            call PathCat
            lea ecx, [esp + 0x150]
            call ebx
            lea edx, [esp + 0x10]
            push edx
            push edi
            call ebp
            test eax, eax
            jne L0051c7f4
    L0051c81c:
            push edi
            _emit 0xff
        _emit 0x15
        _emit 0x90
        _emit 0x90
        _emit 0x58
        _emit 0x00
            pop ebp
    L0051c824:
            lea eax, [esp + 0x34c]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x84
        _emit 0x90
        _emit 0x58
        _emit 0x00
            pop edi
    L0051c833:
            pop esi
            pop ebx
            add esp, 0x444
            ret
            nop
            nop
            nop
            nop
    }
}
