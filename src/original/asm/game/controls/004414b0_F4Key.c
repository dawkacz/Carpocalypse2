/* Original assembly of F4Key. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004414b0
void C2_NAKED C2_HOOK_FASTCALL F4Key(void) {
    __asm {
            mov eax, dword ptr [gI_am_cheating]
            sub esp, 0x100
            cmp eax, 0xa11ee75d
            je L004414e3
            cmp eax, 0x564e78b9
            jne L004414d2
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004414e3
    L004414d2:
            mov dword ptr [gWhich_edit_mode], 0
            add esp, 0x100
            ret
    L004414e3:
            cmp dword ptr [gINT_0068b8e4], 1
            jne L004414f1
            _emit 0xe8
        _emit 0x1f
        _emit 0xfd
        _emit 0x0c
        _emit 0x00
    L004414f1:
            cmp dword ptr [gINT_0068b8e4], 2
            jne L004414ff
            _emit 0xe8
        _emit 0x01
        _emit 0xfd
        _emit 0x0c
        _emit 0x00
    L004414ff:
            mov eax, dword ptr [gINT_0068b8e8]
            test eax, eax
            je L0044150d
            call ToggleJoystickHeadup
    L0044150d:
            xor ecx, ecx
            call PDKeyDown
            test eax, eax
            mov eax, dword ptr [gWhich_edit_mode]
            je L0044152b
            test eax, eax
            jne L00441528
            mov eax, 1
            jmp L00441538
    L00441528:
            dec eax
            jmp L00441538
    L0044152b:
            inc eax
            cmp eax, 2
            mov dword ptr [gWhich_edit_mode], eax
            jl L0044153d
            xor eax, eax
    L00441538:
            mov dword ptr [gWhich_edit_mode], eax
    L0044153d:
            mov eax, dword ptr [eax*4 + gEdit_mode_names]
            lea ecx, [esp]
            push eax
            push offset gMatchString_00590ff0
            push ecx
            call sprintf
            add esp, 0xc
            lea edx, [esp]
            mov ecx, 4
            push 0
            push edx
            push -4
            push 0x7d0
            xor edx, edx
            call NewTextHeadupSlot2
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
    }
}
