/* Original assembly of PDCheckDriveExists2. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051d500
int C2_NAKED C2_HOOK_FASTCALL PDCheckDriveExists2(const char *pThe_path, const char *pFile_name, tU32 pMin_size) {
    __asm {
            sub esp, 0x100
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            test edx, edx
            push edi
            mov ebx, ecx
            je L0051d520
            push edx
            mov edx, ebx
            lea ecx, [esp + 0x14]
            call PathCat
            jmp L0051d543
    L0051d520:
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x10]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
    L0051d543:
            mov al, byte ptr [esp + 0x10]
            test al, al
            je L0051d589
            cmp byte ptr [esp + 0x11], 0x3a
            jne L0051d589
            mov al, byte ptr [esp + 0x12]
            test al, al
            jne L0051d589
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x10]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L0051d589:
            push ebx
            _emit 0xff
        _emit 0x15
        _emit 0x80
        _emit 0x90
        _emit 0x58
        _emit 0x00
            cmp eax, -1
            je L0051d5e2
            push 0
            push 0x80
            push 3
            push 0
            push 0
            lea eax, [esp + 0x24]
            push 0x80000000
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x64
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov esi, eax
            cmp esi, -1
            je L0051d5cb
            push 0
            push esi
            _emit 0xff
        _emit 0x15
        _emit 0x60
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov ebp, eax
            push esi
            _emit 0xff
        _emit 0x15
        _emit 0xb0
        _emit 0x90
        _emit 0x58
        _emit 0x00
    L0051d5cb:
            cmp ebp, dword ptr [esp + 0x114]
            sbb eax, eax
            inc eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
            ret 4
    L0051d5e2:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x100
            ret 4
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
            nop
    }
}
