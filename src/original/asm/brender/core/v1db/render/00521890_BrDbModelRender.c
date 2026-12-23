/* Original assembly of BrDbModelRender. render.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00521890
void C2_NAKED C2_HOOK_CDECL BrDbModelRender(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen, int use_custom) {
    __asm {
            sub esp, 0x60
            mov eax, dword ptr [esp + 0x7c]
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x74]
            push edi
            xor edi, edi
            mov dword ptr [esp + 0x48], 0x104
            cmp eax, edi
            mov dword ptr [esp + 0x4c], edi
            mov dword ptr [esp + 0x50], 0x105
            mov dword ptr [esp + 0x54], edi
            mov dword ptr [esp + 0x58], 0x106
            mov dword ptr [esp + 0x5c], edi
            mov dword ptr [esp + 0x60], 0x107
            mov dword ptr [esp + 0x64], edi
            mov dword ptr [esp + 0x68], edi
            mov dword ptr [esp + 0x6c], edi
            mov dword ptr [v1db+0x90], edi
            je L0052191d
            test byte ptr [esi + 0x20], 0x20
            je L0052191d
            mov eax, dword ptr [esp + 0x88]
            mov ecx, dword ptr [esp + 0x84]
            mov edx, dword ptr [esp + 0x80]
            push eax
            mov eax, dword ptr [esp + 0x80]
            push ecx
            mov ecx, dword ptr [esp + 0x7c]
            push edx
            push eax
            push esi
            push ecx
            call dword ptr [esi + 0x24]
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x60
            ret
    L0052191d:
            cmp dword ptr [esi + 0x4c], edi
            jne L00521941
            cmp dword ptr [esi + 0x50], edi
            jne L00521941
            mov eax, dword ptr [esi + 4]
            cmp eax, edi
            jne L00521933
            mov eax, offset gMatchString_00663390
    L00521933:
            push eax
            push offset gMatchFloat_00663398
            call BrFailure
            add esp, 8
    L00521941:
            mov eax, dword ptr [v1db+0x8]
            mov ebp, dword ptr [esp + 0x80]
            cmp eax, 2
            je L00521981
            cmp eax, 3
            jne L00521a0a
            mov ax, word ptr [esi + 0x20]
            test ah, 0x10
            jne L00521981
            test ah, 0x80
            je L00521a0a
            mov ebx, dword ptr [esp + 0x7c]
            push ebx
            call IsMaterialTransparent
            test eax, eax
            je L00521a0e
            jmp L00521985
    L00521981:
            mov ebx, dword ptr [esp + 0x7c]
    L00521985:
            cmp ebp, edi
            je L00521a0e
            lea edx, [esi + 0x34]
            push ebp
            push edx
            call SetOrderTableBounds
            cmp word ptr [ebp + 0x22], di
            jne L005219ac
            push ebp
            call BrZsOrderTableClear
            add esp, 4
            push ebp
            call InsertOrderTableList
    L005219ac:
            inc word ptr [ebp + 0x22]
            mov eax, dword ptr [v1db+0xc]
            push ebp
            push 0x102
            mov ecx, dword ptr [eax]
            push edi
            push 0x7b
            push eax
            call dword ptr [ecx + 0x80]
            mov eax, dword ptr [v1db+0x4dc]
            add esp, 0x14
            cmp eax, edi
            je L00521a0e
            mov edx, dword ptr [esp + 0x74]
            mov dword ptr [esp + 0x4c], eax
            mov eax, dword ptr [v1db+0xc]
            mov dword ptr [esp + 0x54], edx
            lea edx, [esp + 0x8c]
            mov dword ptr [esp + 0x5c], esi
            push edx
            lea edx, [esp + 0x4c]
            push edx
            mov dword ptr [esp + 0x6c], ebx
            mov ecx, dword ptr [eax]
            push edi
            push 0x7b
            push eax
            call dword ptr [ecx + 0x84]
            add esp, 0x14
            jmp L00521a0e
    L00521a0a:
            mov ebx, dword ptr [esp + 0x7c]
    L00521a0e:
            cmp dword ptr [v1db+0x4e0], edi
            je L00521bba
            mov eax, dword ptr [v1db+0xc]
            mov dword ptr [esp + 0x30], 0xe6
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x38], 0xe9
            mov dword ptr [esp + 0x3c], edi
            mov dword ptr [esp + 0x40], edi
            mov dword ptr [esp + 0x44], edi
            mov ecx, dword ptr [eax]
            push 0x20
            push eax
            call dword ptr [ecx + 0xcc]
            mov ecx, dword ptr [esp + 0x90]
            mov eax, dword ptr [esp + 0x8c]
            add esp, 8
            mov edx, eax
            and edx, 0xff
            push ecx
            push eax
            mov eax, dword ptr [esp + 0x7c]
            push ebp
            push ebx
            push esi
            push eax
            call dword ptr [edx*4 + RenderStyleCalls]
            mov eax, dword ptr [v1db+0xc]
            lea edx, [esp + 0x80]
            push edx
            lea edx, [esp + 0x24]
            mov ecx, dword ptr [eax]
            push 0x10
            push edx
            lea edx, [esp + 0x3c]
            push edx
            push edi
            push 0x7a
            push eax
            call dword ptr [ecx + 0x90]
            mov ebx, dword ptr [esp + 0x50]
            add esp, 0x1c
            _emit 0xd9
        _emit 0x03
            call _ftol
            mov esi, eax
            mov dword ptr [esp + 0x10], esi
            fld dword ptr [ebx + 4]
            call _ftol
            mov ebx, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x14], eax
            _emit 0xd9
        _emit 0x03
            call _ftol
            mov dword ptr [esp + 0x18], eax
            fld dword ptr [ebx + 4]
            call _ftol
            cmp esi, edi
            mov dword ptr [esp + 0x1c], eax
            jge L00521ade
            xor esi, esi
            mov dword ptr [esp + 0x10], esi
    L00521ade:
            cmp dword ptr [esp + 0x14], edi
            jge L00521ae8
            mov dword ptr [esp + 0x14], edi
    L00521ae8:
            cmp dword ptr [esp + 0x18], edi
            jge L00521af2
            mov dword ptr [esp + 0x18], edi
    L00521af2:
            cmp eax, edi
            jge L00521afc
            xor eax, eax
            mov dword ptr [esp + 0x1c], eax
    L00521afc:
            mov ecx, dword ptr [v1db+0x4fc]
            xor edx, edx
            mov dx, word ptr [ecx + 0x34]
            cmp esi, edx
            jl L00521b13
            lea esi, [edx - 1]
            mov dword ptr [esp + 0x10], esi
    L00521b13:
            mov edi, dword ptr [esp + 0x14]
            xor edx, edx
            mov dx, word ptr [ecx + 0x36]
            cmp edi, edx
            jl L00521b26
            dec edx
            mov dword ptr [esp + 0x14], edx
    L00521b26:
            mov edi, dword ptr [esp + 0x18]
            xor edx, edx
            mov dx, word ptr [ecx + 0x34]
            cmp edi, edx
            jl L00521b39
            dec edx
            mov dword ptr [esp + 0x18], edx
    L00521b39:
            xor edx, edx
            mov dx, word ptr [ecx + 0x36]
            cmp eax, edx
            jl L00521b4a
            lea eax, [edx - 1]
            mov dword ptr [esp + 0x1c], eax
    L00521b4a:
            movsx edx, word ptr [ecx + 0x38]
            mov edi, dword ptr [esp + 0x14]
            sub esi, edx
            mov dword ptr [esp + 0x10], esi
            movsx edx, word ptr [ecx + 0x3a]
            sub edi, edx
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x14], edi
            movsx edi, word ptr [ecx + 0x38]
            sub edx, edi
            mov dword ptr [esp + 0x18], edx
            movsx ecx, word ptr [ecx + 0x3a]
            sub eax, ecx
            cmp esi, edx
            mov dword ptr [esp + 0x1c], eax
            jg L00521be1
            cmp dword ptr [esp + 0x14], eax
            jg L00521be1
            mov eax, dword ptr [esp + 0x84]
            mov ecx, dword ptr [esp + 0x7c]
            lea edx, [esp + 0x10]
            push edx
            mov edx, dword ptr [esp + 0x7c]
            push offset v1db+0x20
            push eax
            mov eax, dword ptr [esp + 0x80]
            push ebp
            push ecx
            push edx
            push eax
            call dword ptr [v1db+0x4e0]
            add esp, 0x1c
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x60
            ret
    L00521bba:
            mov edx, dword ptr [esp + 0x88]
            mov eax, dword ptr [esp + 0x84]
            push edx
            push eax
            mov ecx, eax
            mov eax, dword ptr [esp + 0x7c]
            push ebp
            push ebx
            and ecx, 0xff
            push esi
            push eax
            call dword ptr [ecx*4 + RenderStyleCalls]
    L00521be1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x60
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
