/* Original assembly of PDGetMousePosition. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051c900
void C2_NAKED C2_HOOK_FASTCALL PDGetMousePosition(int *pX, int *pY) {
    __asm {
            mov eax, dword ptr [gWindowActiveState]
            sub esp, 8
            cmp eax, 2
            push ebp
            push edi
            mov edi, edx
            mov ebp, ecx
            je L0051c929
            mov eax, dword ptr [gPD_mouse_position]
            mov dword ptr [ebp], eax
            mov ecx, dword ptr [gPD_mouse_position+0x4]
            mov dword ptr [edi], ecx
            pop edi
            pop ebp
            add esp, 8
            ret
    L0051c929:
            push esi
            lea edx, [esp + 0xc]
            push ebx
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0x24
        _emit 0x92
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [gScaleMouse]
            test eax, eax
            jmp L0051c9ad
            mov eax, dword ptr [gRenderer]
            mov esi, 0x662518
    L0051c949:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0051c971
            test cl, cl
            je L0051c96d
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0051c971
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0051c949
    L0051c96d:
            xor eax, eax
            jmp L0051c976
    L0051c971:
            sbb eax, eax
            sbb eax, -1
    L0051c976:
            test eax, eax
            je L0051c9ad
            fild dword ptr [esp + 0x10]
            fild dword ptr [gScreenWidth]
            _emit 0xdc
        _emit 0x0d
        _emit 0x48
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fdivp st(1), st(0)
            call _ftol
            fild dword ptr [esp + 0x14]
            mov dword ptr [ebp], eax
            fild dword ptr [gScreenHeight]
            _emit 0xdc
        _emit 0x0d
        _emit 0x50
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fdivp st(1), st(0)
            call _ftol
            jmp L0051c9ca
    L0051c9ad:
            mov ecx, dword ptr [gHWnd]
            lea eax, [esp + 0x10]
            push eax
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0xb8
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [ebp], edx
    L0051c9ca:
            mov dword ptr [edi], eax
            mov ecx, dword ptr [ebp]
            mov dword ptr [gPD_mouse_position], ecx
            mov edx, dword ptr [edi]
            pop ebx
            pop esi
            pop edi
            mov dword ptr [gPD_mouse_position+0x4], edx
            pop ebp
            add esp, 8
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
    }
}
