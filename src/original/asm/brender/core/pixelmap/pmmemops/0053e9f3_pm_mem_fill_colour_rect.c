/* Original assembly of pm_mem_fill_colour_rect. pmmemops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053e9f3
void C2_NAKED C2_HOOK_CDECL pm_mem_fill_colour_rect(br_uint_8* dest, br_uint_32 qual, br_uint_32 width, br_uint_32 height, br_uint_32 stride, br_uint_32 bpp, br_uint_32 colour) {
    __asm {
            push ebp
            mov ebp, esp
            add esp, -0x1c
            push ebx
            push ecx
            push edx
            push esi
            push edi
            push ds
            push es
            fnstcw word ptr [ebp - 0xa]
            fldcw word ptr [gMatchData_0066fd1e]
            mov ds, word ptr [ebp + 0xc]
            mov es, word ptr [ebp + 0xc]
            mov ebx, dword ptr [ebp + 0x1c]
            cmp ebx, 4
            je L0053ed48
            cmp ebx, 3
            je L0053ec26
            cmp ebx, 2
            je L0053eb33
            cmp ebx, 1
            je L0053ea40
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053ea40:
            mov eax, dword ptr [ebp + 0x20]
            mov edi, dword ptr [ebp + 8]
            mov ebx, eax
            mov ah, al
            shl eax, 0x10
            mov ecx, 8
            mov al, bl
            sub ecx, edi
            mov ah, bl
            and ecx, 7
            mov dword ptr [ebp - 0x10], ecx
            mov ebx, dword ptr [ebp + 0x10]
    L0053ea61:
            sub ebx, ecx
            jle L0053eb12
            mov ecx, ebx
            and ebx, 7
            mov dword ptr [ebp - 0x1c], ebx
            and ecx, 0xfffffff8
            mov ebx, ecx
            and ecx, 0x38
            shr ebx, 6
            mov dword ptr [ebp - 0x14], ecx
            mov dword ptr [ebp - 0x18], ebx
            mov ebx, dword ptr [ebp + 0x14]
            mov esi, dword ptr [ebp + 0x18]
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
    L0053ea91:
            push edi
            mov ecx, dword ptr [ebp - 0x10]
            rep stosb
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 0x18]
            add edi, ecx
            shr ecx, 1
            jmp dword ptr cs:[ecx + 0x53eaa8]
            _emit 0xc8
            _emit 0xea
            _emit 0x53
            _emit 0x00
            _emit 0xf1
            _emit 0xea
            _emit 0x53
            _emit 0x00
            _emit 0xec
            _emit 0xea
            _emit 0x53
            _emit 0x00
            _emit 0xe7
            _emit 0xea
            _emit 0x53
            _emit 0x00
            _emit 0xe2
            _emit 0xea
            _emit 0x53
            _emit 0x00
            _emit 0xdd
            _emit 0xea
            _emit 0x53
            _emit 0x00
            _emit 0xd8
            _emit 0xea
            _emit 0x53
            _emit 0x00
            _emit 0xd3
            _emit 0xea
            _emit 0x53
            _emit 0x00
            dec edx
            jl L0053eaf9
    L0053eacb:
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
            jge L0053eacb
    L0053eaf9:
            mov ecx, dword ptr [ebp - 0x1c]
            rep stosb
            pop edi
            add edi, esi
            dec ebx
            jne L0053ea91
            fstp st(0)
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053eb12:
            add ecx, ebx
            mov ebx, dword ptr [ebp + 0x14]
            mov esi, dword ptr [ebp + 0x18]
            mov edx, ecx
    L0053eb1c:
            push edi
            rep stosb
            pop edi
            add edi, esi
            mov ecx, edx
            dec ebx
            jne L0053eb1c
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053eb33:
            mov eax, dword ptr [ebp + 0x20]
            mov edi, dword ptr [ebp + 8]
            mov ebx, eax
            mov ecx, 8
            shl eax, 0x10
            sub ecx, edi
            mov al, bl
            and ecx, 6
            mov ah, bh
            mov dword ptr [ebp - 0x10], ecx
            mov ebx, dword ptr [ebp + 0x10]
            sub ebx, ecx
            jle L0053ec04
            mov ecx, ebx
            and ebx, 3
            mov dword ptr [ebp - 0x1c], ebx
            and ecx, 0xfffffffc
            mov ebx, ecx
            and ecx, 0x1c
            shr ebx, 5
            mov dword ptr [ebp - 0x14], ecx
            mov dword ptr [ebp - 0x18], ebx
            mov ebx, dword ptr [ebp + 0x14]
            mov esi, dword ptr [ebp + 0x18]
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
    L0053eb82:
            push edi
            mov ecx, dword ptr [ebp - 0x10]
            rep stosw
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 0x18]
            lea edi, [edi + ecx*2]
            jmp dword ptr cs:[ecx + 0x53eb99]
            _emit 0xb9
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            _emit 0xe2
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            _emit 0xdd
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            _emit 0xd8
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            _emit 0xd3
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            _emit 0xce
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            _emit 0xc9
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            _emit 0xc4
            _emit 0xeb
            _emit 0x53
            _emit 0x00
            dec edx
            jl L0053ebea
    L0053ebbc:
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
            jge L0053ebbc
    L0053ebea:
            mov ecx, dword ptr [ebp - 0x1c]
            rep stosw
            pop edi
            add edi, esi
            dec ebx
            jne L0053eb82
            fstp st(0)
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053ec04:
            add ecx, ebx
            mov ebx, dword ptr [ebp + 0x14]
            mov esi, dword ptr [ebp + 0x18]
            mov edx, ecx
    L0053ec0e:
            push edi
            rep stosw
            pop edi
            add edi, esi
            mov ecx, edx
            dec ebx
            jne L0053ec0e
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053ec26:
            mov eax, dword ptr [ebp + 0x20]
            mov edi, dword ptr [ebp + 8]
            mov ebx, eax
            mov ecx, 8
            ror ebx, 0x10
            sub ecx, edi
            cmp al, ah
            jne L0053ec56
            cmp bl, al
            jne L0053ec56
            rol eax, 8
            mov ebx, dword ptr [ebp + 0x10]
            mov al, ah
            and ecx, 7
            lea ebx, [ebx + ebx*2]
            mov dword ptr [ebp - 0x10], ecx
            jmp L0053ea61
    L0053ec56:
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
            mov dword ptr [ebp - 0x10], ecx
            sub esi, ecx
            jle L0053ed1b
            mov ecx, esi
            and esi, 0xf
            shr ecx, 4
            mov dword ptr [ebp - 0x1c], esi
            mov dword ptr [ebp - 0x18], ecx
            mov dword ptr [ebp - 8], edx
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], ebx
            fild qword ptr [ebp - 8]
            mov dword ptr [ebp - 8], ebx
            mov dword ptr [ebp - 4], edx
            fild qword ptr [ebp - 8]
            mov ebx, dword ptr [ebp + 0x14]
            mov esi, dword ptr [ebp + 0x18]
    L0053ecb0:
            push edi
            mov ecx, dword ptr [ebp - 0x10]
            dec ecx
            js L0053ecc5
    L0053ecb7:
            mov byte ptr [edi], ah
            mov byte ptr [edi + 1], dl
            mov byte ptr [edi + 2], al
            add edi, 3
            dec ecx
            jns L0053ecb7
    L0053ecc5:
            mov ecx, dword ptr [ebp - 0x18]
            test ecx, ecx
            je L0053ecef
    L0053eccc:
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
            jne L0053eccc
    L0053ecef:
            mov ecx, dword ptr [ebp - 0x1c]
            dec ecx
            js L0053ed03
    L0053ecf5:
            mov byte ptr [edi], ah
            mov byte ptr [edi + 1], dl
            mov byte ptr [edi + 2], al
            add edi, 3
            dec ecx
            jns L0053ecf5
    L0053ed03:
            pop edi
            add edi, esi
            dec ebx
            jne L0053ecb0
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L0053ed0f:
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053ed1b:
            add ecx, esi
            je L0053ed0f
            mov ebx, dword ptr [ebp + 0x14]
            mov esi, dword ptr [ebp + 0x18]
    L0053ed25:
            push ecx
            push edi
    L0053ed27:
            mov byte ptr [edi], ah
            mov byte ptr [edi + 1], dl
            mov byte ptr [edi + 2], al
            add edi, 3
            dec ecx
            jne L0053ed27
            pop edi
            pop ecx
            add edi, esi
            dec ebx
            jne L0053ed25
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053ed48:
            mov eax, dword ptr [ebp + 0x20]
            mov edi, dword ptr [ebp + 8]
            mov ebx, edi
            mov ecx, dword ptr [ebp + 0x10]
            test ebx, 4
            je L0053ed5c
            dec ecx
    L0053ed5c:
            mov dword ptr [ebp - 0x1c], ecx
            and ecx, 0xfffffffe
            mov ebx, ecx
            and ecx, 0xe
            shr ebx, 4
            mov dword ptr [ebp - 0x14], ecx
            mov dword ptr [ebp - 0x18], ebx
            mov ebx, dword ptr [ebp + 0x14]
            mov esi, dword ptr [ebp + 0x18]
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], eax
            fild qword ptr [ebp - 8]
    L0053ed7f:
            push edi
            test edi, 4
            je L0053ed8e
            mov dword ptr es:[edi], eax
            add edi, 4
    L0053ed8e:
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 0x18]
            lea edi, [edi + ecx*4]
            jmp dword ptr cs:[ecx*2 + 0x53ed9f]
            _emit 0xbf
            _emit 0xed
            _emit 0x53
            _emit 0x00
            _emit 0xe8
            _emit 0xed
            _emit 0x53
            _emit 0x00
            _emit 0xe3
            _emit 0xed
            _emit 0x53
            _emit 0x00
            _emit 0xde
            _emit 0xed
            _emit 0x53
            _emit 0x00
            _emit 0xd9
            _emit 0xed
            _emit 0x53
            _emit 0x00
            _emit 0xd4
            _emit 0xed
            _emit 0x53
            _emit 0x00
            _emit 0xcf
            _emit 0xed
            _emit 0x53
            _emit 0x00
            _emit 0xca
            _emit 0xed
            _emit 0x53
            _emit 0x00
            dec edx
            jl L0053edf0
    L0053edc2:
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
            jge L0053edc2
    L0053edf0:
            mov ecx, dword ptr [ebp - 0x1c]
            test ecx, 1
            je L0053edfe
            mov dword ptr es:[edi], eax
    L0053edfe:
            pop edi
            add edi, esi
            dec ebx
            jne L0053ed7f
            fstp st(0)
            fldcw word ptr [ebp - 0xa]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
