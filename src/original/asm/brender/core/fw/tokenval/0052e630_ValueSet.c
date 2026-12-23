/* Original assembly of ValueSet. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052e630
br_error C2_NAKED C2_HOOK_STDCALL ValueSet(void* block, br_token_value* tv, br_tv_template_entry* tep) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            push ebx
            push ebp
            push esi
            mov cl, byte ptr [eax + 0xc]
            push edi
            test cl, 8
            je L0052e64c
            mov eax, 0x1002
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L0052e64c:
            movsx ecx, word ptr [eax + 0xe]
            mov esi, dword ptr [eax + 8]
            mov edx, dword ptr [esp + 0x14]
            add ecx, -2
            add esi, edx
            cmp ecx, 0x1e
            ja L0052e8b4
            jmp dword ptr [ecx*4 + 0x52e8c0]
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 4]
            xor eax, eax
            mov dword ptr [esi], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov edx, dword ptr [esp + 0x18]
            mov al, byte ptr [edx + 4]
            mov byte ptr [esi], al
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, dword ptr [esp + 0x18]
            xor eax, eax
            mov dx, word ptr [ecx + 4]
            mov word ptr [esi], dx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov eax, dword ptr [esp + 0x18]
            mov cl, byte ptr [eax + 4]
            xor eax, eax
            mov byte ptr [esi], cl
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov edx, dword ptr [esp + 0x18]
            mov ax, word ptr [edx + 4]
            mov word ptr [esi], ax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 4]
            test edx, edx
            je L0052e704
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [esi]
            or eax, edx
            mov dword ptr [esi], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 4]
            test edx, edx
            jne L0052e704
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [esi]
            or eax, edx
            mov dword ptr [esi], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L0052e704:
            mov eax, dword ptr [eax + 0x10]
            mov ecx, dword ptr [esi]
            not eax
            and ecx, eax
            xor eax, eax
            mov dword ptr [esi], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, dword ptr [esp + 0x18]
            xor eax, eax
            fild dword ptr [ecx + 4]
            fmul qword ptr [gMatchDouble_0058b870]
            _emit 0xd9
        _emit 0x1e
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov edx, dword ptr [esp + 0x18]
            fld dword ptr [edx + 4]
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov dword ptr [esi], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov edx, 2
            jmp L0052e798
            mov ebx, 2
            jmp L0052e7cf
            mov edx, 3
            jmp L0052e798
            mov ebx, 3
            jmp L0052e7cf
            mov edx, 4
            jmp L0052e798
            mov ebx, 4
            jmp L0052e7cf
            mov edx, 6
            jmp L0052e798
            mov ebx, 6
            jmp L0052e7cf
            mov edx, 0x10
            jmp L0052e798
            mov ebx, 0x10
            jmp L0052e7cf
            mov edx, 0xc
    L0052e798:
            xor eax, eax
            test edx, edx
            jle L0052e887
            mov edi, dword ptr [esp + 0x18]
    L0052e7a6:
            mov ebx, dword ptr [edi + 4]
            lea ecx, [eax*4]
            inc eax
            fild dword ptr [ebx + ecx]
            cmp eax, edx
            fmul qword ptr [gMatchDouble_0058b870]
            fstp dword ptr [esi + ecx]
            jl L0052e7a6
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ebx, 0xc
    L0052e7cf:
            xor edi, edi
            test ebx, ebx
            jle L0052e887
            mov ebp, dword ptr [esp + 0x18]
    L0052e7dd:
            mov eax, dword ptr [ebp + 4]
            fld dword ptr [eax + edi*4]
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov dword ptr [esi + edi*4], eax
            inc edi
            cmp edi, ebx
            jl L0052e7dd
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, 2
            jmp L0052e827
            mov ecx, 3
            jmp L0052e827
            mov ecx, 4
            jmp L0052e827
            mov ecx, 6
            jmp L0052e827
            mov ecx, 0x10
            jmp L0052e827
            mov ecx, 0xc
    L0052e827:
            xor eax, eax
            test ecx, ecx
            jle L0052e887
            mov edx, dword ptr [esp + 0x18]
    L0052e831:
            mov edi, dword ptr [edx + 4]
            inc eax
            cmp eax, ecx
            mov edi, dword ptr [edi + eax*4 - 4]
            mov dword ptr [esi + eax*4 - 4], edi
            jl L0052e831
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esi]
            push 0x40
            mov edx, dword ptr [ecx + 4]
            push edx
            push eax
            call BrStrNCpy
            add esp, 0xc
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 4]
            test edx, edx
            je L0052e881
            mov edx, dword ptr [eax + 0x10]
            xor eax, eax
            mov dword ptr [esi], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L0052e881:
            mov dword ptr [esi], 1
    L0052e887:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
            mov ecx, dword ptr [eax + 0x10]
            test ecx, ecx
            je L0052e8b4
            mov ecx, dword ptr [ecx + 4]
            test ecx, ecx
            je L0052e8b4
            push eax
            mov eax, dword ptr [esp + 0x1c]
            add eax, 4
            push eax
            push edx
            call ecx
            add esp, 0xc
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L0052e8b4:
            pop edi
            pop esi
            pop ebp
            mov eax, 0x1001
            pop ebx
            ret 0xc
            _emit 0x90
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0x6c
            _emit 0xe6
            _emit 0x52
            _emit 0x00
            _emit 0xff
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x06
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0x0d
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0x14
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0x22
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0x1b
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0x7e
            _emit 0xe6
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0xe6
            _emit 0x52
            _emit 0x00
            _emit 0xa4
            _emit 0xe6
            _emit 0x52
            _emit 0x00
            _emit 0xb6
            _emit 0xe6
            _emit 0x52
            _emit 0x00
            _emit 0x18
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x30
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x4d
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x54
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x5b
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x62
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x69
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x70
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x77
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x7e
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x93
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0xca
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x85
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x8c
            _emit 0xe7
            _emit 0x52
            _emit 0x00
            _emit 0x4a
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0xb4
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0x68
            _emit 0xe8
            _emit 0x52
            _emit 0x00
            _emit 0xca
            _emit 0xe6
            _emit 0x52
            _emit 0x00
            _emit 0xe7
            _emit 0xe6
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
