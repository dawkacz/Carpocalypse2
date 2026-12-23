/* Original assembly of FUN_0045a7f0. joystick.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045a7f0
int C2_NAKED C2_HOOK_FASTCALL FUN_0045a7f0(char* pFilename, void** pContext) {
    __asm {
            sub esp, 0x100
            xor eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ebp, dword ptr [edx]
            mov ebx, dword ptr [edx + 4]
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x10]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x10]
            call DRstrlwr
            lea ecx, [esp + 0x10]
            push offset gMatchString_00596414
            push ecx
            call strstr
            add esp, 8
            test eax, eax
            jne L0045a90a
            lea edx, [esp + 0x10]
            push offset gMatchString_0059640c
            push edx
            call strstr
            add esp, 8
            test eax, eax
            jne L0045a90a
            lea eax, [esp + 0x10]
            push offset gMatchString_00596404
            push eax
            call strstr
            add esp, 8
            test eax, eax
            jne L0045a90a
            lea ecx, [esp + 0x10]
            push ebx
            push ecx
            call strstr
            add esp, 8
            test eax, eax
            jne L0045a8c3
            mov esi, offset gMatchData_00596400
            mov eax, ebx
    L0045a892:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0045a8ba
            test cl, cl
            je L0045a8b6
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0045a8ba
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0045a892
    L0045a8b6:
            xor eax, eax
            jmp L0045a8bf
    L0045a8ba:
            sbb eax, eax
            sbb eax, -1
    L0045a8bf:
            test eax, eax
            jne L0045a90a
    L0045a8c3:
            push 0x3c
            call malloc
            mov esi, eax
            add esp, 4
            test esi, esi
            je L0045a90a
            lea eax, [esp + 0x10]
            push 0x28
            push eax
            push esi
            mov dword ptr [esi + 0x38], 0
            call strncpy
            add esp, 0xc
            mov ecx, esi
            call StringTransformToLower
            movsx ecx, byte ptr [esi]
            push ecx
            call toupper
            add esp, 4
            mov edx, esi
            mov ecx, ebp
            mov byte ptr [esi], al
            push 1
            call FUN_0045a920
    L0045a90a:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x100
            ret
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
