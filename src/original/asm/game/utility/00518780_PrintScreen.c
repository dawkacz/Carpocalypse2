/* Original assembly of PrintScreen. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00518780
void C2_NAKED C2_HOOK_FASTCALL PrintScreen(void) {
    __asm {
            sub esp, 0x104
            push ebx
            push ebp
            push esi
            push edi
            xor ebx, ebx
    L0051878c:
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x14]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gFloat_sine_table+0x3e0
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L0051881c
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x14]
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea edx, [esp + 0x14]
            and ecx, 3
            rep movsb
            mov edi, offset gFloat_sine_table+0x3e0
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
    L0051881c:
            lea edi, [esp + 0x14]
            or ecx, 0xffffffff
            xor eax, eax
            push offset gFloat_sine_table+0x3dc
            repne scasb
            not ecx
            dec ecx
            push ebx
            push offset gFloat_sine_table+0x338
            lea eax, [esp + ecx + 0x20]
            push eax
            call sprintf
            add esp, 0x10
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x14]
            call DRfopen
            test eax, eax
            je L00518a9d
            mov ecx, eax
            call PFfclose
            inc ebx
            cmp ebx, 0x2710
            jl L0051878c
            xor esi, esi
    L0051886e:
            test esi, esi
            je L00518a92
            mov ecx, dword ptr [gBack_screen]
            cmp byte ptr [ecx + 0x2c], 3
            je L00518a84
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            jne L0051889e
            push 1
            push ecx
            call BrPixelmapDirectLock
            mov ecx, dword ptr [gBack_screen]
            add esp, 8
    L0051889e:
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [ecx + 0x34]
            mov dx, word ptr [ecx + 0x36]
            imul eax, edx
            mov dl, 0x42
            mov ecx, esi
            lea edi, [eax + eax*2]
            call WriteU8L
            mov dl, 0x4d
            mov ecx, esi
            call WriteU8L
            lea edx, [edi + 0x36]
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU16L
            xor edx, edx
            mov ecx, esi
            call WriteU16L
            mov edx, 0x36
            mov ecx, esi
            call WriteU32L
            mov edx, 0x28
            mov ecx, esi
            call WriteU32L
            mov eax, dword ptr [gBack_screen]
            xor edx, edx
            mov ecx, esi
            mov dx, word ptr [eax + 0x34]
            call WriteU32L
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            mov dx, word ptr [ecx + 0x36]
            mov ecx, esi
            call WriteU32L
            mov edx, 1
            mov ecx, esi
            call WriteU16L
            mov edx, 0x18
            mov ecx, esi
            call WriteU16L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            mov edx, 0x100
            mov ecx, esi
            call WriteU32L
            mov eax, dword ptr [gBack_screen]
            xor ecx, ecx
            mov dword ptr [esp + 0x10], 0
            mov cx, word ptr [eax + 0x36]
            mov ebx, dword ptr [eax + 8]
            movsx edi, word ptr [eax + 0x28]
            lea edx, [ecx - 1]
            imul edi, edx
            add edi, ebx
            test ecx, ecx
            jle L00518a54
    L00518996:
            xor ebp, ebp
            cmp word ptr [eax + 0x34], bp
            jbe L00518a2b
    L005189a2:
            mov al, byte ptr [eax + 0x2c]
            mov bx, word ptr [edi]
            cmp al, 5
            jne L005189d0
            mov dl, bl
            mov ecx, esi
            shl dl, 3
            call WriteU8L
            mov edx, ebx
            mov ecx, esi
            shr edx, 3
            and dl, 0xf8
            call WriteU8L
            xor edx, edx
            mov dl, bh
            and dl, 0xf8
            jmp L00518a0d
    L005189d0:
            cmp al, 4
            jne L005189f9
            mov dl, bl
            mov ecx, esi
            shl dl, 3
            call WriteU8L
            mov edx, ebx
            mov ecx, esi
            shr edx, 2
            and dl, 0xf8
            call WriteU8L
            mov edx, ebx
            shr edx, 7
            and dl, 0xf8
            jmp L00518a0d
    L005189f9:
            xor dl, dl
            mov ecx, esi
            call WriteU8L
            xor dl, dl
            mov ecx, esi
            call WriteU8L
            xor dl, dl
    L00518a0d:
            mov ecx, esi
            call WriteU8L
            mov eax, dword ptr [gBack_screen]
            xor ecx, ecx
            inc ebp
            add edi, 2
            mov cx, word ptr [eax + 0x34]
            cmp ebp, ecx
            jl L005189a2
    L00518a2b:
            movsx ecx, word ptr [eax + 0x28]
            xor edx, edx
            mov dx, word ptr [eax + 0x34]
            shl edx, 1
            neg ecx
            sub ecx, edx
            xor edx, edx
            mov dx, word ptr [eax + 0x36]
            add edi, ecx
            mov ecx, dword ptr [esp + 0x10]
            inc ecx
            cmp ecx, edx
            mov dword ptr [esp + 0x10], ecx
            jl L00518996
    L00518a54:
            xor edx, edx
            mov ecx, esi
            call WriteU16L
            mov eax, dword ptr [gBack_screen]
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L00518a8b
            push eax
            call BrPixelmapDirectUnlock
            add esp, 4
            mov ecx, esi
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret
    L00518a84:
            mov ecx, esi
            call PrintScreenFile
    L00518a8b:
            mov ecx, esi
            call PFfclose
    L00518a92:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret
    L00518a9d:
            mov edx, 0x655ab4
            lea ecx, [esp + 0x14]
            call DRfopen
            mov esi, eax
            jmp L0051886e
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
