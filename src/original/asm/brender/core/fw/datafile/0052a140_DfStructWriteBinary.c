/* Original assembly of DfStructWriteBinary. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052a140
br_uint_32 C2_NAKED C2_HOOK_STDCALL DfStructWriteBinary(br_datafile* df, br_file_struct* str, void* base) {
    __asm {
    L0052a140:
            sub esp, 0xc
            mov eax, dword ptr [esp + 0x14]
            push ebp
            mov dword ptr [esp + 4], 0
            mov ecx, dword ptr [eax + 4]
            mov ebp, dword ptr [eax + 8]
            test ecx, ecx
            jbe L0052a46a
            push edi
            push esi
            mov esi, dword ptr [esp + 0x1c]
            push ebx
    L0052a165:
            mov edi, dword ptr [ebp + 4]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esi + 8]
            mov bx, word ptr [ebp]
            add edi, edx
            sub eax, 0xb
            je L0052a4ca
            dec eax
            mov eax, ebx
            je L0052a476
            and eax, 0xffff
            cmp eax, 0xa
            je L0052a19b
            cmp eax, 0x12
            jle L0052a1a8
            cmp eax, 0x15
            jg L0052a1a8
    L0052a19b:
            push offset gMatchFloat_00667718
            call BrFailure
            add esp, 4
    L0052a1a8:
            mov eax, ebx
    L0052a1aa:
            and eax, 0xffff
            cmp eax, 0x1f
            ja L0052a44c
            jmp dword ptr [eax*4 + 0x52a524]
            mov edx, dword ptr [esi]
            xor eax, eax
            mov al, byte ptr [edi + 3]
            push edx
            push eax
            call BrFilePutChar
            add esp, 8
            mov ecx, dword ptr [esi]
            xor edx, edx
            mov dl, byte ptr [edi + 2]
            push ecx
            push edx
            call BrFilePutChar
            mov eax, dword ptr [esi]
            add esp, 8
            xor ecx, ecx
            mov cl, byte ptr [edi + 1]
            push eax
            push ecx
            call BrFilePutChar
            add esp, 8
            mov edx, dword ptr [esi]
            xor eax, eax
            mov al, byte ptr [edi]
            push edx
            push eax
            jmp L0052a444
            mov ecx, dword ptr [esi]
            xor edx, edx
            mov dl, byte ptr [edi + 7]
            push ecx
            push edx
            call BrFilePutChar
            mov eax, dword ptr [esi]
            add esp, 8
            xor ecx, ecx
            mov cl, byte ptr [edi + 6]
            push eax
            push ecx
            call BrFilePutChar
            mov edx, dword ptr [esi]
            add esp, 8
            xor eax, eax
            mov al, byte ptr [edi + 5]
            push edx
            push eax
            call BrFilePutChar
            mov ecx, dword ptr [esi]
            add esp, 8
            xor edx, edx
            mov dl, byte ptr [edi + 4]
            push ecx
            push edx
            call BrFilePutChar
            mov eax, dword ptr [esi]
            add esp, 8
            xor ecx, ecx
            mov cl, byte ptr [edi + 3]
            push eax
            push ecx
            call BrFilePutChar
            mov edx, dword ptr [esi]
            add esp, 8
            xor eax, eax
            mov al, byte ptr [edi + 2]
            push edx
            push eax
            call BrFilePutChar
            add esp, 8
            mov ecx, dword ptr [esi]
            xor edx, edx
            mov dl, byte ptr [edi + 1]
            push ecx
            push edx
            call BrFilePutChar
            mov eax, dword ptr [esi]
            add esp, 8
            xor ecx, ecx
            mov cl, byte ptr [edi]
            push eax
            push ecx
            jmp L0052a444
            _emit 0xdb
        _emit 0x07
            jmp L0052a2ab
            movsx edx, word ptr [edi]
            shl edx, 1
            mov dword ptr [esp + 0x20], edx
            fild dword ptr [esp + 0x20]
            fmul qword ptr [gMatchDouble_0058b840]
            jmp L0052a2b1
            xor eax, eax
            mov ax, word ptr [edi]
            shl eax, 1
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
    L0052a2ab:
            fmul qword ptr [gMatchDouble_0058b838]
    L0052a2b1:
            mov ecx, dword ptr [esi]
            fstp dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x17]
            push ecx
            and edx, 0xff
            push edx
            call BrFilePutChar
            mov ecx, dword ptr [esp + 0x1e]
            mov eax, dword ptr [esi]
            add esp, 8
            and ecx, 0xff
            push eax
            push ecx
            call BrFilePutChar
            mov eax, dword ptr [esp + 0x1d]
            mov edx, dword ptr [esi]
            add esp, 8
            and eax, 0xff
            push edx
            push eax
            call BrFilePutChar
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi]
            add esp, 8
            and edx, 0xff
            push ecx
            push edx
            jmp L0052a444
            mov ebx, 2
            jmp L0052a31c
            mov ebx, 3
            jmp L0052a31c
            mov ebx, 4
    L0052a31c:
            test ebx, ebx
            jle L0052a44c
    L0052a324:
            _emit 0xdb
        _emit 0x07
            mov eax, dword ptr [esi]
            push eax
            fmul qword ptr [gMatchDouble_0058b838]
            fstp dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1b]
            and ecx, 0xff
            push ecx
            call BrFilePutChar
            mov eax, dword ptr [esp + 0x1e]
            mov edx, dword ptr [esi]
            add esp, 8
            and eax, 0xff
            push edx
            push eax
            call BrFilePutChar
            mov edx, dword ptr [esp + 0x1d]
            mov ecx, dword ptr [esi]
            add esp, 8
            and edx, 0xff
            push ecx
            push edx
            call BrFilePutChar
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi]
            add esp, 8
            and ecx, 0xff
            push eax
            push ecx
            call BrFilePutChar
            add esp, 8
            add edi, 4
            dec ebx
            jne L0052a324
            jmp L0052a44c
            mov ebx, 2
            jmp L0052a3a5
            mov ebx, 3
            jmp L0052a3a5
            mov ebx, 4
    L0052a3a5:
            test ebx, ebx
            jle L0052a44c
    L0052a3ad:
            mov edx, dword ptr [edi]
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x14], edx
            push eax
            mov ecx, dword ptr [esp + 0x1b]
            and ecx, 0xff
            push ecx
            call BrFilePutChar
            mov eax, dword ptr [esp + 0x1e]
            mov edx, dword ptr [esi]
            add esp, 8
            and eax, 0xff
            push edx
            push eax
            call BrFilePutChar
            mov edx, dword ptr [esp + 0x1d]
            mov ecx, dword ptr [esi]
            add esp, 8
            and edx, 0xff
            push ecx
            push edx
            call BrFilePutChar
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi]
            add esp, 8
            and ecx, 0xff
            push eax
            push ecx
            call BrFilePutChar
            add esp, 8
            add edi, 4
            dec ebx
            jne L0052a3ad
            jmp L0052a44c
            mov edx, dword ptr [ebp + 0xc]
            push edi
            push edx
            push esi
            call L0052a140
            jmp L0052a44c
            mov eax, dword ptr [edi]
            test eax, eax
            je L0052a43f
            mov ecx, dword ptr [esi]
            push ecx
            push eax
            call BrStrLen
            mov edx, dword ptr [edi]
            add esp, 4
            push eax
            push 1
            push edx
            call BrFileWrite
            add esp, 0x10
    L0052a43f:
            mov eax, dword ptr [esi]
            push eax
            push 0
    L0052a444:
            call BrFilePutChar
            add esp, 8
    L0052a44c:
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x10]
            inc eax
            add ebp, 0x10
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x10], eax
            cmp eax, edx
            jb L0052a165
            pop ebx
            pop esi
            pop edi
    L0052a46a:
            mov eax, 1
            pop ebp
            add esp, 0xc
            ret 0xc
    L0052a476:
            and eax, 0xffff
            add eax, -0xa
            cmp eax, 0xb
            ja L0052a1a8
            jmp dword ptr [eax*4 + 0x52a5a4]
            mov eax, 8
            jmp L0052a1aa
            mov eax, 0x18
            jmp L0052a1aa
            mov eax, 0x19
            jmp L0052a1aa
            mov eax, 0x1d
            jmp L0052a1aa
            mov eax, 0x1e
            jmp L0052a1aa
            mov eax, 0x1f
            jmp L0052a1aa
    L0052a4ca:
            mov ecx, ebx
            and ecx, 0xffff
            lea eax, [ecx - 0xa]
            cmp eax, 0xb
            ja L0052a1a8
            jmp dword ptr [eax*4 + 0x52a5d4]
            mov eax, 6
            jmp L0052a1aa
            mov eax, 0x16
            jmp L0052a1aa
            mov eax, 0x17
            jmp L0052a1aa
            mov eax, 0x1a
            jmp L0052a1aa
            mov eax, 0x1b
            jmp L0052a1aa
            mov eax, 0x1c
            jmp L0052a1aa
            lea ecx, [ecx]
            _emit 0xf2
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xf2
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xa2
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xa2
            _emit 0x52
            _emit 0x00
            _emit 0xbf
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xbf
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa2
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xa2
            _emit 0x52
            _emit 0x00
            _emit 0xbf
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xff
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x4c
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0x4c
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0x4c
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xf2
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xa2
            _emit 0x52
            _emit 0x00
            _emit 0xbf
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x12
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0x1f
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xd0
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x4c
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0x4c
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0x4c
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0x87
            _emit 0xa2
            _emit 0x52
            _emit 0x00
            _emit 0x9c
            _emit 0xa2
            _emit 0x52
            _emit 0x00
            _emit 0xbf
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xbf
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x09
            _emit 0xa3
            _emit 0x52
            _emit 0x00
            _emit 0x10
            _emit 0xa3
            _emit 0x52
            _emit 0x00
            _emit 0x17
            _emit 0xa3
            _emit 0x52
            _emit 0x00
            _emit 0x92
            _emit 0xa3
            _emit 0x52
            _emit 0x00
            _emit 0x99
            _emit 0xa3
            _emit 0x52
            _emit 0x00
            _emit 0xa0
            _emit 0xa3
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0x98
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xa2
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xac
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xb6
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xc0
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xe5
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xef
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xf9
            _emit 0xa4
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa1
            _emit 0x52
            _emit 0x00
            _emit 0x03
            _emit 0xa5
            _emit 0x52
            _emit 0x00
            _emit 0x0d
            _emit 0xa5
            _emit 0x52
            _emit 0x00
            _emit 0x17
            _emit 0xa5
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
