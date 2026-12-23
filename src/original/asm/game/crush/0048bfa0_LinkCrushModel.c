/* Original assembly of LinkCrushModel. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0048bfa0
intptr_t C2_NAKED C2_HOOK_CDECL LinkCrushModel(br_actor* pActor, void* pData) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x1c]
            test esi, esi
            push edi
            je L0048c119
            mov eax, dword ptr [esi + 0x14]
            test eax, eax
            je L0048c119
            mov ecx, dword ptr [esi + 0x60]
            test ecx, ecx
            mov dword ptr [esp + 0x14], ecx
            je L0048c119
            push 0x2e
            push eax
            call strrchr
            add esp, 8
            test eax, eax
            jne L0048bfed
            mov edi, dword ptr [esi + 0x14]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov dword ptr [esp + 0x10], ecx
            jmp L0048bff4
    L0048bfed:
            sub eax, dword ptr [esi + 0x14]
            mov dword ptr [esp + 0x10], eax
    L0048bff4:
            mov ebp, dword ptr [esp + 0x24]
            xor eax, eax
            mov dword ptr [esp + 0x18], eax
            mov ecx, dword ptr [ebp + 4]
            test ecx, ecx
            jle L0048c119
    L0048c009:
            mov ecx, dword ptr [ebp]
            mov ebx, dword ptr [ecx + eax*4]
            test ebx, ebx
            je L0048c105
            mov eax, dword ptr [ebx + 4]
            test eax, eax
            je L0048c105
            push 0x2e
            push eax
            call strrchr
            mov edx, dword ptr [ebx + 4]
            mov esi, eax
            add esp, 8
            test esi, esi
            jne L0048c044
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            jmp L0048c048
    L0048c044:
            mov ecx, esi
            sub ecx, edx
    L0048c048:
            mov eax, dword ptr [esp + 0x10]
            cmp ecx, eax
            jne L0048c105
            push eax
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [eax + 0x14]
            push ecx
            push edx
            call strncmp
            add esp, 0xc
            test eax, eax
            jne L0048c105
            test esi, esi
            je L0048c0a9
            _emit 0x83
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
        _emit 0x01
            jle L0048c08c
            movsx edx, byte ptr [esi + 1]
            push 4
            push edx
            call _isctype
            add esp, 8
            jmp L0048c09c
    L0048c08c:
            movsx eax, byte ptr [esi + 1]
            _emit 0x8b
        _emit 0x0d
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            mov al, byte ptr [ecx + eax*2]
            and eax, 4
    L0048c09c:
            test eax, eax
            je L0048c0a9
            movsx eax, byte ptr [esi + 1]
            sub eax, 0x30
            jmp L0048c0ac
    L0048c0a9:
            or eax, 0xffffffff
    L0048c0ac:
            mov edi, dword ptr [ebp + 8]
            test eax, eax
            jl L0048c0b9
            cmp eax, edi
            jge L0048c105
            jmp L0048c0df
    L0048c0b9:
            xor eax, eax
            test edi, edi
            jle L0048c0db
            mov edx, dword ptr [esp + 0x14]
    L0048c0c3:
            mov ecx, dword ptr [edx]
            test ecx, ecx
            je L0048c0db
            mov si, word ptr [ebx + 0x10]
            cmp si, word ptr [ecx + 0x10]
            ja L0048c0db
            inc eax
            add edx, 4
            cmp eax, edi
            jl L0048c0c3
    L0048c0db:
            cmp eax, edi
            je L0048c105
    L0048c0df:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edx + eax*4]
            lea esi, [edx + eax*4]
            test ecx, ecx
            je L0048c103
            lea edx, [edi - 1]
            cmp eax, edx
            jge L0048c103
            mov ecx, esi
            sub edx, eax
    L0048c0f8:
            mov eax, dword ptr [ecx]
            mov dword ptr [ecx + 4], eax
            add ecx, 4
            dec edx
            jne L0048c0f8
    L0048c103:
            mov dword ptr [esi], ebx
    L0048c105:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [ebp + 4]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x18], eax
            jl L0048c009
    L0048c119:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0xc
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
            nop
            nop
            nop
            nop
    }
}
