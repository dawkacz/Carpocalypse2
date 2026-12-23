/* Original assembly of PDEnumPath. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00486c30
int C2_NAKED C2_HOOK_FASTCALL PDEnumPath(const char *path, tEnumPathCallback pCallback, void *data) {
    __asm {
            sub esp, 0x348
            lea eax, [esp + 0x244]
            push ebp
            push esi
            push edi
            push eax
            mov ebp, edx
            mov edi, ecx
            push 0x104
            xor esi, esi
            _emit 0xff
        _emit 0x15
        _emit 0x68
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push edi
            _emit 0xff
        _emit 0x15
        _emit 0x84
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L00486d4a
            lea ecx, [esp + 0x10]
            push ecx
            push offset gMatchString_006572c0
            _emit 0xff
        _emit 0x15
        _emit 0x88
        _emit 0x90
        _emit 0x58
        _emit 0x00
            cmp eax, -1
            mov dword ptr [esp + 0xc], eax
            je L00486d3c
            push ebx
            mov ebx, dword ptr [esp + 0x35c]
    L00486c86:
            test byte ptr [esp + 0x14], 0x16
            jne L00486d14
            lea edi, [esp + 0x40]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov edi, offset gMatchString_006572b8
            mov esi, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov edi, ecx
            cmp esi, edi
            jl L00486cf0
            lea ecx, [esp + esi + 0x40]
            mov edx, offset gMatchString_006572b8
            sub ecx, edi
            call DRstrcmpi
            test eax, eax
            jne L00486cf0
            mov edx, esi
            lea eax, [esp + 0x40]
            sub edx, edi
            lea ecx, [esp + 0x154]
            push edx
            push eax
            push ecx
            call memmove
            lea edx, [esp + esi + 0x160]
            add esp, 0xc
            sub edx, edi
            mov byte ptr [edx], 0
            jmp L00486d07
    L00486cf0:
            inc esi
            lea eax, [esp + 0x40]
            push esi
            lea ecx, [esp + 0x158]
            push eax
            push ecx
            call memmove
            add esp, 0xc
    L00486d07:
            mov edx, ebx
            lea ecx, [esp + 0x154]
            call ebp
            mov esi, eax
    L00486d14:
            test esi, esi
            jne L00486d30
            mov eax, dword ptr [esp + 0x10]
            lea edx, [esp + 0x14]
            push edx
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x8c
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            jne L00486c86
    L00486d30:
            mov ecx, dword ptr [esp + 0x10]
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0x90
        _emit 0x90
        _emit 0x58
        _emit 0x00
            pop ebx
    L00486d3c:
            lea edx, [esp + 0x250]
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0x84
        _emit 0x90
        _emit 0x58
        _emit 0x00
    L00486d4a:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            add esp, 0x348
            ret 4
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
