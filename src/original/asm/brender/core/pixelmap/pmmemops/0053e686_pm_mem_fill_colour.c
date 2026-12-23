/* Original assembly of pm_mem_fill_colour. pmmemops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053e686
void C2_NAKED C2_HOOK_CDECL pm_mem_fill_colour(br_uint_8 *dest, br_uint_32 qual, br_uint_32 nbpixels, br_uint_32 bpp, br_uint_32 colour) {
    __asm {
            push ebp
            mov ebp, esp
            add esp, -0xc
            push ebx
            push ecx
            push edx
            push edi
            push ds
            push es
            fnstcw word ptr [ebp - 0xa]
            fldcw word ptr [gMatchData_0066fd1e]
            mov es, word ptr [ebp + 0xc]
            mov ebx, dword ptr [ebp + 0x14]
            cmp ebx, 4
            je L0053e94c
            cmp ebx, 3
            je L0053e859
            cmp ebx, 2
            je L0053e792
            cmp ebx, 1
            je L0053e6cd
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053e6cd:
            mov eax, dword ptr [ebp + 0x18]
            mov edi, dword ptr [ebp + 8]
            mov ebx, eax
            mov ah, al
            shl eax, 0x10
            mov ecx, 8
            mov al, bl
            sub ecx, edi
            mov ah, bl
            and ecx, 7
            mov ebx, dword ptr [ebp + 0x10]
            je L0053e6f3
    L0053e6ed:
            sub ebx, ecx
            jle L0053e741
            rep stosb
    L0053e6f3:
            mov ecx, ebx
            and ebx, 7
            and ecx, 0xfffffff8
            je L0053e783
            mov edx, ecx
            and ecx, 0x38
            shr edx, 6
            add edi, ecx
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
            shr ecx, 1
            mov ds, word ptr [ebp + 0xc]
            jmp dword ptr cs:[ecx + 0x53e721]
            _emit 0x50
            _emit 0xe7
            _emit 0x53
            _emit 0x00
            _emit 0x79
            _emit 0xe7
            _emit 0x53
            _emit 0x00
            _emit 0x74
            _emit 0xe7
            _emit 0x53
            _emit 0x00
            _emit 0x6f
            _emit 0xe7
            _emit 0x53
            _emit 0x00
            _emit 0x6a
            _emit 0xe7
            _emit 0x53
            _emit 0x00
            _emit 0x65
            _emit 0xe7
            _emit 0x53
            _emit 0x00
            _emit 0x60
            _emit 0xe7
            _emit 0x53
            _emit 0x00
            _emit 0x5b
            _emit 0xe7
            _emit 0x53
            _emit 0x00
    L0053e741:
            add ecx, ebx
            rep stosb
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
            dec edx
            jl L0053e781
    L0053e753:
            lea edi, [edi + 0x40]
            fld st(0)
            fistp qword ptr [edi - 0x40]
            fld st(0)
            fistp qword ptr [edi - 0x38]
            fld st(0)
            fistp qword ptr [edi - 0x30]
            fld st(0)
            fistp qword ptr [edi - 0x28]
            fld st(0)
            fistp qword ptr [edi - 0x20]
            fld st(0)
            fistp qword ptr [edi - 0x18]
            fld st(0)
            fistp qword ptr [edi - 0x10]
            fld st(0)
            fistp qword ptr [edi - 8]
            dec edx
            jge L0053e753
    L0053e781:
            fstp st(0)
    L0053e783:
            mov ecx, ebx
            rep stosb
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053e792:
            mov eax, dword ptr [ebp + 0x18]
            mov edi, dword ptr [ebp + 8]
            mov ebx, eax
            mov ecx, 8
            shl eax, 0x10
            sub ecx, edi
            mov al, bl
            and ecx, 6
            shr ecx, 1
            mov ah, bh
            mov ebx, dword ptr [ebp + 0x10]
            je L0053e7b9
            sub ebx, ecx
            jle L0053e806
            rep stosw
    L0053e7b9:
            mov ecx, ebx
            and ebx, 3
            and ecx, 0xfffffffc
            je L0053e849
            mov edx, ecx
            and ecx, 0x1c
            shr edx, 5
            lea edi, [edi + ecx*2]
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
            mov ds, word ptr [ebp + 0xc]
            jmp dword ptr cs:[ecx + 0x53e7e6]
            _emit 0x16
            _emit 0xe8
            _emit 0x53
            _emit 0x00
            _emit 0x3f
            _emit 0xe8
            _emit 0x53
            _emit 0x00
            _emit 0x3a
            _emit 0xe8
            _emit 0x53
            _emit 0x00
            _emit 0x35
            _emit 0xe8
            _emit 0x53
            _emit 0x00
            _emit 0x30
            _emit 0xe8
            _emit 0x53
            _emit 0x00
            _emit 0x2b
            _emit 0xe8
            _emit 0x53
            _emit 0x00
            _emit 0x26
            _emit 0xe8
            _emit 0x53
            _emit 0x00
            _emit 0x21
            _emit 0xe8
            _emit 0x53
            _emit 0x00
    L0053e806:
            add ecx, ebx
            rep stosw
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
            dec edx
            jl L0053e847
    L0053e819:
            lea edi, [edi + 0x40]
            fld st(0)
            fistp qword ptr [edi - 0x40]
            fld st(0)
            fistp qword ptr [edi - 0x38]
            fld st(0)
            fistp qword ptr [edi - 0x30]
            fld st(0)
            fistp qword ptr [edi - 0x28]
            fld st(0)
            fistp qword ptr [edi - 0x20]
            fld st(0)
            fistp qword ptr [edi - 0x18]
            fld st(0)
            fistp qword ptr [edi - 0x10]
            fld st(0)
            fistp qword ptr [edi - 8]
            dec edx
            jge L0053e819
    L0053e847:
            fstp st(0)
    L0053e849:
            mov ecx, ebx
            rep stosw
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053e859:
            mov eax, dword ptr [ebp + 0x18]
            mov edi, dword ptr [ebp + 8]
            mov ebx, eax
            mov ecx, 8
            ror ebx, 0x10
            sub ecx, edi
            cmp al, ah
            jne L0053e88c
            cmp bl, al
            jne L0053e88c
            rol eax, 8
            mov ebx, dword ptr [ebp + 0x10]
            mov al, ah
            and ecx, 7
            lea ebx, [ebx + ebx*2]
            je L0053e6f3
            jmp L0053e6ed
    L0053e88c:
            rol eax, 8
            mov bh, ah
            mov edx, eax
            mov al, bl
            rol edx, 8
            mov esi, dword ptr [ebp + 0x10]
            ror ebx, 0x10
            and ecx, 7
            mov dh, dl
            mov dl, bh
            mov ecx, dword ptr [ecx*4 + gMatchData_0066fd20]
            mov ds, word ptr [ebp + 0xc]
            sub esi, ecx
            jle L0053e92f
            dec ecx
            js L0053e8c5
    L0053e8b7:
            mov byte ptr [edi], bl
            mov byte ptr [edi + 1], dl
            mov byte ptr [edi + 2], al
            add edi, 3
            dec ecx
            jns L0053e8b7
    L0053e8c5:
            mov ecx, esi
            and esi, 0xf
            shr ecx, 4
            je L0053e913
            mov dword ptr [ebp - 8], edx
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], ebx
            fild qword ptr [ebp - 8]
            mov dword ptr [ebp - 8], ebx
            mov dword ptr [ebp - 4], edx
            fild qword ptr [ebp - 8]
    L0053e8ea:
            fld st(0)
            _emit 0xdf
        _emit 0x3f
            fld st(1)
            fistp qword ptr [edi + 8]
            fld st(2)
            fistp qword ptr [edi + 0x10]
            fld st(0)
            fistp qword ptr [edi + 0x18]
            fld st(1)
            fistp qword ptr [edi + 0x20]
            fld st(2)
            fistp qword ptr [edi + 0x28]
            lea edi, [edi + 0x30]
            dec ecx
            jne L0053e8ea
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L0053e913:
            dec esi
            js L0053e924
    L0053e916:
            mov byte ptr [edi], bl
            mov byte ptr [edi + 1], dl
            mov byte ptr [edi + 2], al
            add edi, 3
            dec esi
            jns L0053e916
    L0053e924:
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053e92f:
            add esi, ecx
            je L0053e924
    L0053e933:
            mov byte ptr [edi], bl
            mov byte ptr [edi + 1], dl
            mov byte ptr [edi + 2], al
            add edi, 3
            dec esi
            jne L0053e933
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053e94c:
            mov eax, dword ptr [ebp + 0x18]
            mov edi, dword ptr [ebp + 8]
            mov ebx, dword ptr [ebp + 0x10]
            test edi, 4
            je L0053e964
            mov dword ptr es:[edi], eax
            add edi, 4
            dec ebx
    L0053e964:
            mov ecx, ebx
            and ebx, 1
            and ecx, 0xfffffffe
            je L0053e9e1
            mov edx, ecx
            and ecx, 0xe
            shr edx, 4
            lea edi, [edi + ecx*4]
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
            mov ds, word ptr [ebp + 0xc]
            jmp dword ptr cs:[ecx*2 + 0x53e98e]
            _emit 0xae
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            _emit 0xd7
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            _emit 0xd2
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            _emit 0xcd
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            _emit 0xc8
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            _emit 0xc3
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            _emit 0xbe
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            _emit 0xb9
            _emit 0xe9
            _emit 0x53
            _emit 0x00
            dec edx
            jl L0053e9df
    L0053e9b1:
            lea edi, [edi + 0x40]
            fld st(0)
            fistp qword ptr [edi - 0x40]
            fld st(0)
            fistp qword ptr [edi - 0x38]
            fld st(0)
            fistp qword ptr [edi - 0x30]
            fld st(0)
            fistp qword ptr [edi - 0x28]
            fld st(0)
            fistp qword ptr [edi - 0x20]
            fld st(0)
            fistp qword ptr [edi - 0x18]
            fld st(0)
            fistp qword ptr [edi - 0x10]
            fld st(0)
            fistp qword ptr [edi - 8]
            dec edx
            jge L0053e9b1
    L0053e9df:
            fstp st(0)
    L0053e9e1:
            test ebx, ebx
            je L0053e9e8
            mov dword ptr es:[edi], eax
    L0053e9e8:
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
