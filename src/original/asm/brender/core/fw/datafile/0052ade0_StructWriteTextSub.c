/* Original assembly of StructWriteTextSub. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052ade0
br_uint_32 C2_NAKED C2_HOOK_STDCALL StructWriteTextSub(br_datafile* df, br_file_struct* str, void* base, int indent) {
    __asm {
    L0052ade0:
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x14
            mov eax, dword ptr [ebp + 0xc]
            push ebx
            push esi
            push edi
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            jbe L0052b4b2
            mov eax, dword ptr [ebp + 0x14]
            mov edi, dword ptr [ebp + 8]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L0052ae18
    L0052ae15:
            mov eax, dword ptr [ebp + 0x14]
    L0052ae18:
            mov edx, dword ptr [esp + 0x10]
            mov esi, dword ptr [edx + 4]
            mov edx, dword ptr [ebp + 0x10]
            add esi, edx
            test eax, eax
            jle L0052ae44
            mov dword ptr [esp + 0x14], eax
    L0052ae2c:
            mov eax, dword ptr [edi]
            push eax
            push 0x20
            call BrFilePutChar
            mov eax, dword ptr [esp + 0x1c]
            add esp, 8
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0052ae2c
    L0052ae44:
            mov edx, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cx, word ptr [edx]
            mov eax, dword ptr [ecx*4 + member_type_names]
            mov ecx, dword ptr [edi]
            push eax
            push offset gMatchString_00667768
            push ecx
            call BrFilePrintf
            mov edx, dword ptr [esp + 0x1c]
            add esp, 0xc
            mov dword ptr [esp + 0x18], 1
            mov ax, word ptr [edx]
            mov word ptr [esp + 0x14], ax
            mov eax, dword ptr [edi + 8]
            sub eax, 0xb
            je L0052aef3
            dec eax
            mov eax, dword ptr [esp + 0x14]
            je L0052aeb2
            and eax, 0xffff
            cmp eax, 0xa
            je L0052ae9c
            cmp eax, 0x12
            jle L0052aea9
            cmp eax, 0x15
            jg L0052aea9
    L0052ae9c:
            push offset gMatchFloat_00667718
            call BrFailure
            add esp, 4
    L0052aea9:
            mov eax, dword ptr [esp + 0x14]
            jmp L0052af36
    L0052aeb2:
            mov ecx, eax
            and ecx, 0xffff
            add ecx, -0xa
            cmp ecx, 0xb
            ja L0052af36
            jmp dword ptr [ecx*4 + 0x52b4cc]
            mov eax, 8
            jmp L0052af36
            mov eax, 0x18
            jmp L0052af36
            mov eax, 0x19
            jmp L0052af36
            mov eax, 0x1d
            jmp L0052af36
            mov eax, 0x1e
            jmp L0052af36
            mov eax, 0x1f
            jmp L0052af36
    L0052aef3:
            mov eax, dword ptr [esp + 0x14]
            mov edx, eax
            and edx, 0xffff
            lea ecx, [edx - 0xa]
            cmp ecx, 0xb
            ja L0052af36
            jmp dword ptr [ecx*4 + 0x52b4fc]
            mov eax, 6
            jmp L0052af36
            mov eax, 0x16
            jmp L0052af36
            mov eax, 0x17
            jmp L0052af36
            mov eax, 0x1a
            jmp L0052af36
            mov eax, 0x1b
            jmp L0052af36
            mov eax, 0x1c
    L0052af36:
            and eax, 0xffff
            cmp eax, 0x1f
            ja L0052b449
            jmp dword ptr [eax*4 + 0x52b52c]
            movsx eax, byte ptr [esi]
            mov ecx, dword ptr [edi]
            push eax
            push offset gMatchData_00667770
            push ecx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            mov eax, dword ptr [edi]
            xor edx, edx
            mov dl, byte ptr [esi]
            push edx
            push offset gMatchData_00667774
            push eax
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            movsx ecx, word ptr [esi]
            mov edx, dword ptr [edi]
            push ecx
            push offset gMatchData_00667778
            push edx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            mov ecx, dword ptr [edi]
            xor eax, eax
            mov ax, word ptr [esi]
            push eax
            push offset gMatchData_0066777c
            push ecx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            mov eax, dword ptr [esi]
            xor ecx, ecx
            mov edx, eax
            mov dword ptr [esp + 0x14], eax
            and edx, 0xff
            mov cl, ah
            mov eax, dword ptr [edi]
            push edx
            xor edx, edx
            push ecx
            mov dl, byte ptr [esp + 0x1e]
            push edx
            push offset gMatchString_00667780
            push eax
            call BrFilePrintf
            add esp, 0x14
            jmp L0052b447
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [edi]
            push ecx
            push offset gMatchData_0066778c
            push edx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [edi]
            push eax
            push offset gMatchData_00667790
            push ecx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            _emit 0xdb
        _emit 0x06
            mov edx, dword ptr [edi]
            sub esp, 8
            fmul qword ptr [gMatchDouble_0058b838]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchData_00667794
            push edx
            call BrFilePrintf
            add esp, 0x10
            jmp L0052b447
            movsx eax, word ptr [esi]
            mov dword ptr [esp + 0x14], eax
            mov ecx, dword ptr [edi]
            fild dword ptr [esp + 0x14]
            sub esp, 8
            fmul qword ptr [gMatchDouble_0058b840]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchData_00667798
            push ecx
            call BrFilePrintf
            add esp, 0x10
            jmp L0052b447
            xor edx, edx
            mov eax, dword ptr [edi]
            mov dx, word ptr [esi]
            sub esp, 8
            mov dword ptr [esp + 0x1c], edx
            fild dword ptr [esp + 0x1c]
            fmul qword ptr [gMatchDouble_0058b838]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchData_0066779c
            push eax
            call BrFilePrintf
            add esp, 0x10
            jmp L0052b447
            xor ecx, ecx
            push 0x1680000
            mov cx, word ptr [esi]
            push ecx
            call BrFixedMul
            mov dword ptr [esp + 0x1c], eax
            mov edx, dword ptr [edi]
            fild dword ptr [esp + 0x1c]
            add esp, 8
            sub esp, 8
            fmul dword ptr [gMatchFloat_0058b850]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchData_006677a0
            push edx
            call BrFilePrintf
            add esp, 0x10
            jmp L0052b447
            _emit 0xd9
        _emit 0x06
            mov eax, dword ptr [edi]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchData_006677a4
            push eax
            call BrFilePrintf
            add esp, 0x10
            jmp L0052b447
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edi]
            push ecx
            push edx
            push offset gMatchData_006677a8
            push eax
            call BrFilePrintf
            add esp, 0x10
            jmp L0052b447
            mov ecx, dword ptr [esp + 0x10]
            xor ebx, ebx
            mov bl, byte ptr [esi]
            xor eax, eax
            mov edx, dword ptr [ecx + 0xc]
            mov ecx, dword ptr [edx]
            test ecx, ecx
            jbe L0052b12c
            mov edx, dword ptr [edx + 4]
            mov esi, edx
    L0052b11c:
            cmp ebx, dword ptr [esi]
            je L0052b4c0
            inc eax
            add esi, 8
            cmp eax, ecx
            jb L0052b11c
    L0052b12c:
            push ebx
            push offset gMatchString_00667748
            call BrFailure
            add esp, 8
            xor eax, eax
    L0052b13c:
            mov edx, dword ptr [edi]
            push eax
            push offset gMatchData_006677ac
            push edx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi]
            mov esi, dword ptr [ecx + 0xc]
            xor ecx, ecx
            mov edx, dword ptr [esi]
            test edx, edx
            jbe L0052b17f
            mov esi, dword ptr [esi + 4]
            mov ebx, esi
    L0052b16b:
            cmp eax, dword ptr [ebx]
            je L0052b179
            inc ecx
            add ebx, 8
            cmp ecx, edx
            jb L0052b16b
            jmp L0052b17f
    L0052b179:
            mov ecx, dword ptr [esi + ecx*8 + 4]
            jmp L0052b18f
    L0052b17f:
            push eax
            push offset gMatchString_00667748
            call BrFailure
            add esp, 8
            xor ecx, ecx
    L0052b18f:
            mov edx, dword ptr [edi]
            push ecx
            push offset gMatchData_006677b0
            push edx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esi]
            mov edx, dword ptr [eax + 0xc]
            xor eax, eax
            mov ecx, dword ptr [edx]
            test ecx, ecx
            jbe L0052b1cf
            mov edx, dword ptr [edx + 4]
            mov ebx, edx
    L0052b1bb:
            cmp esi, dword ptr [ebx]
            je L0052b1c9
            inc eax
            add ebx, 8
            cmp eax, ecx
            jb L0052b1bb
            jmp L0052b1cf
    L0052b1c9:
            mov eax, dword ptr [edx + eax*8 + 4]
            jmp L0052b1df
    L0052b1cf:
            push esi
            push offset gMatchString_00667748
            call BrFailure
            add esp, 8
            xor eax, eax
    L0052b1df:
            mov ecx, dword ptr [edi]
            push eax
            push offset gMatchData_006677b4
            push ecx
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
            _emit 0xdb
        _emit 0x06
            fild dword ptr [esi + 4]
            mov edx, dword ptr [edi]
            sub esp, 8
            sub esp, 8
            fmul qword ptr [gMatchDouble_0058b838]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b838]
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fstp qword ptr [esp + 8]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchString_006677b8
            push edx
            call BrFilePrintf
            add esp, 0x18
            jmp L0052b447
            fild dword ptr [esi + 8]
            fild dword ptr [esi + 4]
            _emit 0xdb
        _emit 0x06
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058b838]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b838]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058b838]
            fld st(1)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            sub esp, 8
            mov eax, dword ptr [edi]
            fxch st(3)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            sub esp, 8
            fst dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fxch st(1)
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchString_006677c0
            push eax
            fstp st(0)
            call BrFilePrintf
            add esp, 0x20
            jmp L0052b447
            fild dword ptr [esi + 0xc]
            fild dword ptr [esi + 8]
            fild dword ptr [esi + 4]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058b838]
            _emit 0xdb
        _emit 0x06
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058b838]
            fxch st(3)
            fmul qword ptr [gMatchDouble_0058b838]
            fld st(1)
            fxch st(3)
            fmul qword ptr [gMatchDouble_0058b838]
            fxch st(4)
            fst dword ptr [esp + 0x14]
            sub esp, 8
            mov ecx, dword ptr [edi]
            fxch st(3)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            sub esp, 8
            fst dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fxch st(2)
            fst dword ptr [esp + 0x24]
            sub esp, 8
            fxch st(1)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchString_006677cc
            push ecx
            fstp st(0)
            call BrFilePrintf
            add esp, 0x28
            jmp L0052b447
            fld dword ptr [esi + 4]
            sub esp, 8
            mov edx, dword ptr [edi]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x06
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchString_006677d8
            push edx
            call BrFilePrintf
            add esp, 0x18
            jmp L0052b447
            fld dword ptr [esi + 8]
            sub esp, 8
            mov eax, dword ptr [edi]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 4]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x06
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchString_006677e0
            push eax
            call BrFilePrintf
            add esp, 0x20
            jmp L0052b447
            fld dword ptr [esi + 0xc]
            sub esp, 8
            mov ecx, dword ptr [edi]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 8]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 4]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x06
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchString_006677ec
            push ecx
            call BrFilePrintf
            add esp, 0x28
            jmp L0052b447
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 0xc]
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [eax]
            push ecx
            push offset gMatchData_006677f8
            push edx
            call BrFilePrintf
            mov ebx, eax
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            mov dword ptr [esp + 0x18], 0
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L0052b3f9
            cmp ebx, 0x28
            jge L0052b3e1
            mov eax, 0x28
            sub eax, ebx
            mov dword ptr [esp + 0x14], eax
    L0052b3c9:
            mov ecx, dword ptr [edi]
            push ecx
            push 0x20
            call BrFilePutChar
            mov eax, dword ptr [esp + 0x1c]
            add esp, 8
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0052b3c9
    L0052b3e1:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [edx + 8]
            push eax
            push offset gMatchString_006677fc
            push ecx
            call BrFilePrintf
            add esp, 0xc
    L0052b3f9:
            mov edx, dword ptr [edi]
            push edx
            push 0xa
            call BrFilePutChar
            mov eax, dword ptr [ebp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            add esp, 8
            add eax, 2
            mov edx, dword ptr [ecx + 0xc]
            push eax
            push esi
            push edx
            push edi
            call L0052ade0
            jmp L0052b449
            mov esi, dword ptr [esi]
            test esi, esi
            je L0052b437
            mov eax, dword ptr [edi]
            push esi
            push offset gMatchString_00667804
            push eax
            call BrFilePrintf
            add esp, 0xc
            jmp L0052b447
    L0052b437:
            mov ecx, dword ptr [edi]
            push offset gMatchString_0066780c
            push ecx
            call BrFilePrintf
            add esp, 8
    L0052b447:
            mov ebx, eax
    L0052b449:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0052b490
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 8]
            test eax, eax
            je L0052b490
            cmp ebx, 0x28
            jge L0052b478
            mov esi, 0x28
            sub esi, ebx
    L0052b468:
            mov eax, dword ptr [edi]
            push eax
            push 0x20
            call BrFilePutChar
            add esp, 8
            dec esi
            jne L0052b468
    L0052b478:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edi]
            mov edx, dword ptr [ecx + 8]
            push edx
            push offset gMatchFloat_00667814
            push eax
            call BrFilePrintf
            add esp, 0xc
    L0052b490:
            mov ecx, dword ptr [ebp + 0xc]
            mov eax, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esp + 0x10]
            inc eax
            mov edx, dword ptr [ecx + 4]
            add esi, 0x10
            cmp eax, edx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x10], esi
            jb L0052ae15
    L0052b4b2:
            pop edi
            pop esi
            mov eax, 1
            pop ebx
            mov esp, ebp
            pop ebp
            ret 0x10
    L0052b4c0:
            mov eax, dword ptr [edx + eax*8 + 4]
            jmp L0052b13c
            lea ecx, [ecx]
            _emit 0xc9
            _emit 0xae
            _emit 0x52
            _emit 0x00
            _emit 0xd0
            _emit 0xae
            _emit 0x52
            _emit 0x00
            _emit 0xd7
            _emit 0xae
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0xde
            _emit 0xae
            _emit 0x52
            _emit 0x00
            _emit 0xe5
            _emit 0xae
            _emit 0x52
            _emit 0x00
            _emit 0xec
            _emit 0xae
            _emit 0x52
            _emit 0x00
            _emit 0x0e
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x15
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x1c
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x23
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x2a
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x31
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x4b
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x64
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x7e
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x97
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0xe2
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0xfa
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x12
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0x8f
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0xcb
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0xe8
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0x49
            _emit 0xb4
            _emit 0x52
            _emit 0x00
            _emit 0x49
            _emit 0xb4
            _emit 0x52
            _emit 0x00
            _emit 0x49
            _emit 0xb4
            _emit 0x52
            _emit 0x00
            _emit 0x04
            _emit 0xb1
            _emit 0x52
            _emit 0x00
            _emit 0x52
            _emit 0xb1
            _emit 0x52
            _emit 0x00
            _emit 0xa5
            _emit 0xb1
            _emit 0x52
            _emit 0x00
            _emit 0x8a
            _emit 0xb3
            _emit 0x52
            _emit 0x00
            _emit 0x1e
            _emit 0xb4
            _emit 0x52
            _emit 0x00
            _emit 0xb2
            _emit 0xaf
            _emit 0x52
            _emit 0x00
            _emit 0x49
            _emit 0xb4
            _emit 0x52
            _emit 0x00
            _emit 0x49
            _emit 0xb4
            _emit 0x52
            _emit 0x00
            _emit 0x49
            _emit 0xb4
            _emit 0x52
            _emit 0x00
            _emit 0x35
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0x61
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0xcb
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0xcb
            _emit 0xb0
            _emit 0x52
            _emit 0x00
            _emit 0xf5
            _emit 0xb1
            _emit 0x52
            _emit 0x00
            _emit 0x30
            _emit 0xb2
            _emit 0x52
            _emit 0x00
            _emit 0x8b
            _emit 0xb2
            _emit 0x52
            _emit 0x00
            _emit 0xfd
            _emit 0xb2
            _emit 0x52
            _emit 0x00
            _emit 0x23
            _emit 0xb3
            _emit 0x52
            _emit 0x00
            _emit 0x52
            _emit 0xb3
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
