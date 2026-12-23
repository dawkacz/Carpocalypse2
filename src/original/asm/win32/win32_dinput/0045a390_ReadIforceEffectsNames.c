/* Original assembly of ReadIforceEffectsNames. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045a390
int C2_NAKED C2_HOOK_FASTCALL ReadIforceEffectsNames(const char *path, char **names, size_t capacity) {
    __asm {
            sub esp, 0x90
            push ebx
            push ebp
            push esi
            push edi
            push offset gFile_mode_rb
            mov esi, edx
            push ecx
            mov dword ptr [esp + 0x20], 0
            call fopen
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            jne L0045a3c8
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
            ret 4
    L0045a3c8:
            push ebp
            call rewind
            add esp, 4
            lea eax, [esp + 0x20]
            push ebp
            push 5
            push 1
            push eax
            call fread
            add esp, 0x10
            lea ecx, [esp + 0x20]
            push 4
            push offset gMatchString_00596248
            push ecx
            call strncmp
            add esp, 0xc
            test eax, eax
            je L0045a40a
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
            ret 4
    L0045a40a:
            push 1
            push 7
            push ebp
            call fseek
            mov al, byte ptr [ebp + 0xc]
            add esp, 0xc
            test al, 0x10
            jne L0045a654
            mov dword ptr [esp + 0x1c], esi
    L0045a426:
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0xa4]
            cmp edx, eax
            jge L0045a654
            _emit 0xa0
        _emit 0x20
        _emit 0x69
        _emit 0x67
        _emit 0x00
            xor ebx, ebx
            push ebp
            mov byte ptr [esp + 0x24], al
            mov byte ptr [esp + 0x1b], bl
            call fgetc
            add esp, 4
            mov byte ptr [esp + 0x16], al
            test al, al
            je L0045a4a6
    L0045a459:
            cmp ebx, 0x80
            jge L0045a4a6
            test byte ptr [ebp + 0xc], 0x10
            jne L0045a4a6
            lea edi, [esp + 0x16]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x20]
            repne scasb
            not ecx
            sub edi, ecx
            push ebp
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
            inc ebx
            rep movsb
            call fgetc
            add esp, 4
            mov byte ptr [esp + 0x16], al
            test al, al
            jne L0045a459
    L0045a4a6:
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            push ecx
            call malloc
            mov edx, eax
            mov eax, dword ptr [esp + 0x20]
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            mov dword ptr [eax], edx
            xor eax, eax
            add esp, 4
            xor ebx, ebx
            repne scasb
            not ecx
            sub edi, ecx
            push ebp
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov byte ptr [esp + 0x19], bl
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            _emit 0x8a
        _emit 0x0d
        _emit 0x20
        _emit 0x69
        _emit 0x67
        _emit 0x00
            mov byte ptr [esp + 0x24], cl
            call fgetc
            add esp, 4
            mov byte ptr [esp + 0x14], al
            test al, al
            je L0045a553
    L0045a506:
            cmp ebx, 0x80
            jge L0045a553
            test byte ptr [ebp + 0xc], 0x10
            jne L0045a553
            lea edi, [esp + 0x14]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x20]
            repne scasb
            not ecx
            sub edi, ecx
            push ebp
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
            inc ebx
            rep movsb
            call fgetc
            add esp, 4
            mov byte ptr [esp + 0x14], al
            test al, al
            jne L0045a506
    L0045a553:
            push 1
            push 0x2f
            push ebp
            call fseek
            add esp, 0xc
            mov byte ptr [esp + 0x13], 0
    L0045a565:
            _emit 0xa0
        _emit 0x20
        _emit 0x69
        _emit 0x67
        _emit 0x00
            push ebp
            xor ebx, ebx
            mov byte ptr [esp + 0x24], al
            call fgetc
            add esp, 4
            mov byte ptr [esp + 0x12], al
            test al, al
            je L0045a5ce
    L0045a581:
            cmp ebx, 0x80
            jge L0045a5ce
            test byte ptr [ebp + 0xc], 0x10
            jne L0045a5ce
            lea edi, [esp + 0x12]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x20]
            repne scasb
            not ecx
            sub edi, ecx
            push ebp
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
            inc ebx
            rep movsb
            call fgetc
            add esp, 4
            mov byte ptr [esp + 0x12], al
            test al, al
            jne L0045a581
    L0045a5ce:
            movsx esi, byte ptr [ebp + 0xc]
            and esi, 0x10
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            shr esi, 4
            repne scasb
            not ecx
            dec ecx
            je L0045a5f0
            test esi, esi
            je L0045a565
    L0045a5f0:
            push ebp
            call fgetc
            add esp, 4
            movsx eax, al
            push ebp
            push eax
            call ungetc
            add esp, 8
            test eax, eax
            jne L0045a635
    L0045a60a:
            test esi, esi
            jne L0045a635
            push 1
            push 1
            push ebp
            call fseek
            add esp, 0xc
            push ebp
            call fgetc
            add esp, 4
            movsx ecx, al
            push ebp
            push ecx
            call ungetc
            add esp, 8
            test eax, eax
            je L0045a60a
    L0045a635:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
            mov al, byte ptr [ebp + 0xc]
            inc edx
            add ecx, 4
            mov dword ptr [esp + 0x18], edx
            test al, 0x10
            mov dword ptr [esp + 0x1c], ecx
            je L0045a426
    L0045a654:
            mov eax, dword ptr [esp + 0x18]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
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
    }
}
