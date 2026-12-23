/* Original assembly of Carma2MainWndProc. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051b0c0
LRESULT C2_NAKED C2_HOOK_STDCALL Carma2MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x154
            push ebx
            push esi
            push edi
            mov edi, dword ptr [ebp + 0xc]
            cmp edi, 0xf
            ja L0051b215
            je L0051b1f1
            mov eax, edi
            sub eax, 2
            je L0051b1df
            dec eax
            je L0051b0f5
            sub eax, 2
            jne L0051b367
    L0051b0f5:
            mov eax, dword ptr [ebp + 8]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x0c
        _emit 0x92
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L0051b367
            push 0x6627c4
            call dr_dprintf
            add esp, 4
            push 0x6627ac
            call dr_dprintf
            mov eax, dword ptr [gWindowMovingResizing]
            xor ebx, ebx
            add esp, 4
            cmp eax, ebx
            jne L0051b1c6
            cmp dword ptr [gWindowActiveState], 2
            jne L0051b1c6
            push 0x662788
            call dr_dprintf
            mov eax, dword ptr [gDirectInputDevice]
            add esp, 4
            cmp eax, ebx
            mov dword ptr [gWindowMovingResizing], 1
            je L0051b163
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x20]
    L0051b163:
            mov eax, dword ptr [gHWnd]
            cmp eax, ebx
            je L0051b17d
            push 0x414
            push ebx
            push ebx
            push ebx
            push ebx
            push ebx
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x1c
        _emit 0x92
        _emit 0x58
        _emit 0x00
    L0051b17d:
            mov eax, dword ptr [gRenderer]
            mov esi, 0x662518
    L0051b187:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0051b1ab
            cmp cl, bl
            je L0051b1a7
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0051b1ab
            add eax, 2
            add esi, 2
            cmp cl, bl
            jne L0051b187
    L0051b1a7:
            xor eax, eax
            jmp L0051b1b0
    L0051b1ab:
            sbb eax, eax
            sbb eax, -1
    L0051b1b0:
            mov edi, dword ptr [ebp + 0xc]
            xor ecx, ecx
            cmp eax, ebx
            mov dword ptr [gWindowMovingResizing], ebx
            setne cl
            mov dword ptr [gWindowActiveState], ecx
    L0051b1c6:
            mov edx, dword ptr [gWindowActiveState]
            push edx
            push 0x66275c
            call dr_dprintf
            add esp, 8
            jmp L0051b367
    L0051b1df:
            push 0x662734
            call dr_dprintf
            add esp, 4
            jmp L0051b367
    L0051b1f1:
            mov esi, dword ptr [ebp + 8]
            lea eax, [ebp - 0x54]
            push eax
            push esi
            _emit 0xff
        _emit 0x15
        _emit 0x20
        _emit 0x92
        _emit 0x58
        _emit 0x00
            lea ecx, [ebp - 0x54]
            push ecx
            push esi
            _emit 0xff
        _emit 0x15
        _emit 0x18
        _emit 0x92
        _emit 0x58
        _emit 0x00
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret 0x10
    L0051b215:
            cmp edi, 0x102
            ja L0051b4f8
            je L0051b478
            cmp edi, 0x1c
            jne L0051b367
            mov edx, dword ptr [gHWnd]
            _emit 0x8b
        _emit 0x3d
        _emit 0x0c
        _emit 0x92
        _emit 0x58
        _emit 0x00
            push edx
            call edi
            mov ecx, dword ptr [gHWnd]
            _emit 0x8b
        _emit 0x35
        _emit 0x28
        _emit 0x92
        _emit 0x58
        _emit 0x00
            push eax
            mov eax, dword ptr [ebp + 8]
            push eax
            push ecx
            call esi
            mov edx, dword ptr [ebp + 0x14]
            push eax
            mov eax, dword ptr [ebp + 0x10]
            push edx
            push eax
            push 0x6626cc
            call dr_dprintf
            mov eax, dword ptr [gHWnd]
            xor ebx, ebx
            add esp, 0x1c
            cmp eax, ebx
            je L0051b364
            call esi
            mov ecx, dword ptr [gHWnd]
            cmp eax, ecx
            jne L0051b396
            push ecx
            call edi
            test eax, eax
            jne L0051b396
            push 0x6626bc
            call dr_dprintf
            mov eax, dword ptr [gDirectInputDevice]
            add esp, 4
            cmp eax, ebx
            je L0051b2af
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
    L0051b2af:
            mov ecx, dword ptr [gHWnd]
            cmp ecx, ebx
            je L0051b2d9
            mov eax, dword ptr [gScreenWidth]
            cmp eax, ebx
            je L0051b2d9
            mov edx, dword ptr [gScreenHeight]
            push 0x414
            push edx
            push eax
            push ebx
            push ebx
            push ebx
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0x1c
        _emit 0x92
        _emit 0x58
        _emit 0x00
    L0051b2d9:
            cmp dword ptr [gPerformanceCounterInitialized], ebx
            je L0051b383
            lea eax, [ebp - 0x14]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x40
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [ebp - 0x10]
            mov esi, 0x10
            cdq
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 4], edx
            mov dword ptr [ebp - 0xc], esi
            mov ecx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 4]
            shld edx, eax, cl
            shl eax, cl
            mov dword ptr [ebp - 4], edx
            mov dword ptr [ebp - 8], eax
            mov dword ptr [ebp - 0xc], esi
            mov ecx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 4]
            shld edx, eax, cl
            shl eax, cl
            mov ecx, dword ptr [ebp - 0x14]
            xor esi, esi
            add ecx, eax
            mov eax, dword ptr [gPerformanceCounterStart+0x4]
            adc esi, edx
            mov edx, dword ptr [gPerformanceCounterStart]
            sub ecx, edx
            mov edx, dword ptr [gPerformanceCounterFrequency_ms+0x4]
            sbb esi, eax
            mov eax, dword ptr [gPerformanceCounterFrequency_ms]
            push edx
            push eax
            push esi
            push ecx
            call _alldiv
            mov dword ptr [ebp - 4], edx
            mov dword ptr [gTime_app_activated], eax
            mov dword ptr [gWindowActiveState], 2
    L0051b364:
            mov edi, dword ptr [ebp + 0xc]
    L0051b367:
            mov edx, dword ptr [ebp + 0x14]
            mov eax, dword ptr [ebp + 0x10]
            mov ecx, dword ptr [ebp + 8]
            push edx
            push eax
            push edi
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0x2c
        _emit 0x92
        _emit 0x58
        _emit 0x00
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret 0x10
    L0051b383:
            xor eax, eax
            mov dword ptr [gWindowActiveState], 2
            mov dword ptr [gTime_app_activated], eax
            jmp L0051b364
    L0051b396:
            mov eax, dword ptr [gBack_screen]
            cmp eax, ebx
            je L0051b3b2
            cmp dword ptr [eax + 8], ebx
            je L0051b3b2
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret 0x10
    L0051b3b2:
            push 0x6627ac
            call dr_dprintf
            mov eax, dword ptr [gWindowMovingResizing]
            add esp, 4
            cmp eax, ebx
            jne L0051b45f
            cmp dword ptr [gWindowActiveState], 2
            jne L0051b45f
            push 0x662788
            call dr_dprintf
            mov eax, dword ptr [gDirectInputDevice]
            add esp, 4
            cmp eax, ebx
            mov dword ptr [gWindowMovingResizing], 1
            je L0051b3ff
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x20]
    L0051b3ff:
            mov eax, dword ptr [gHWnd]
            cmp eax, ebx
            je L0051b419
            push 0x414
            push ebx
            push ebx
            push ebx
            push ebx
            push ebx
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x1c
        _emit 0x92
        _emit 0x58
        _emit 0x00
    L0051b419:
            mov eax, dword ptr [gRenderer]
            mov esi, 0x662518
    L0051b423:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0051b447
            cmp cl, bl
            je L0051b443
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0051b447
            add eax, 2
            add esi, 2
            cmp cl, bl
            jne L0051b423
    L0051b443:
            xor eax, eax
            jmp L0051b44c
    L0051b447:
            sbb eax, eax
            sbb eax, -1
    L0051b44c:
            xor ecx, ecx
            cmp eax, ebx
            setne cl
            mov dword ptr [gWindowActiveState], ecx
            mov dword ptr [gWindowMovingResizing], ebx
    L0051b45f:
            mov edx, dword ptr [gWindowActiveState]
            push edx
            push 0x66275c
            call dr_dprintf
            add esp, 8
            jmp L0051b364
    L0051b478:
            mov bl, byte ptr [ebp + 0x10]
            cmp bl, 0x20
            jb L0051b367
            cmp bl, 0x7f
            je L0051b367
            mov eax, dword ptr [gKeyboardBufferLength]
            cmp eax, 0x14
            jl L0051b4b0
            push 0x13
            push offset gKeyboardBuffer+0x1
            push offset gKeyboardBuffer
            call memmove
            add esp, 0xc
            mov eax, 0x13
    L0051b4b0:
            mov byte ptr [eax + gKeyboardBuffer], bl
            inc eax
            mov dword ptr [gKeyboardBufferLength], eax
            push eax
            lea eax, [ebp - 0x154]
            push offset gKeyboardBuffer
            push eax
            call strncpy
            mov ecx, dword ptr [gKeyboardBufferLength]
            add esp, 0xc
            lea edx, [ebp - 0x154]
            push edx
            push 0x662698
            mov byte ptr [ebp + ecx - 0x154], 0
            call dr_dprintf
            add esp, 8
            jmp L0051b367
    L0051b4f8:
            lea eax, [edi - 0x112]
            cmp eax, 0xf4
            ja L0051b367
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x51b710]
            jmp dword ptr [ecx*4 + 0x51b6f0]
            cmp dword ptr [gWindowActiveState], 2
            je L0051b546
            mov edx, dword ptr [gPD_mouse_position]
            mov eax, dword ptr [gPD_mouse_position+0x4]
            mov dword ptr [gCursorPos_LastClick], edx
            mov dword ptr [gCursorPos_LastClick+0x4], eax
            mov dword ptr [gCursorPos_LastClick_Valid], 1
            jmp L0051b367
    L0051b546:
            lea ecx, [ebp - 8]
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0x24
        _emit 0x92
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [gScaleMouse]
            xor ebx, ebx
            cmp eax, ebx
            je L0051b5d3
            mov eax, dword ptr [gRenderer]
            mov esi, 0x662518
    L0051b565:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0051b589
            cmp cl, bl
            je L0051b585
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0051b589
            add eax, 2
            add esi, 2
            cmp cl, bl
            jne L0051b565
    L0051b585:
            xor eax, eax
            jmp L0051b58e
    L0051b589:
            sbb eax, eax
            sbb eax, -1
    L0051b58e:
            cmp eax, ebx
            je L0051b5d0
            fild dword ptr [ebp - 8]
            fild dword ptr [gScreenWidth]
            _emit 0xdc
        _emit 0x0d
        _emit 0x48
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fdivp st(1), st(0)
            call _ftol
            fild dword ptr [ebp - 4]
            fild dword ptr [gScreenHeight]
            mov esi, eax
            mov dword ptr [gCursorPos_LastClick], esi
            _emit 0xdc
        _emit 0x0d
        _emit 0x50
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fdivp st(1), st(0)
            call _ftol
            mov edi, dword ptr [ebp + 0xc]
            mov dword ptr [gCursorPos_LastClick+0x4], eax
            jmp L0051b5f5
    L0051b5d0:
            mov edi, dword ptr [ebp + 0xc]
    L0051b5d3:
            mov ecx, dword ptr [gHWnd]
            lea eax, [ebp - 8]
            push eax
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0xb8
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov esi, dword ptr [ebp - 8]
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [gCursorPos_LastClick], esi
            mov dword ptr [gCursorPos_LastClick+0x4], eax
    L0051b5f5:
            mov dword ptr [gPD_mouse_position], esi
            mov dword ptr [gPD_mouse_position+0x4], eax
            mov dword ptr [gCursorPos_LastClick_Valid], 1
            jmp L0051b367
            mov eax, dword ptr [gWindowActiveState]
            mov ecx, dword ptr [gMouseCaptured]
            xor edx, edx
            cmp eax, 2
            sete dl
            test ecx, ecx
            mov dword ptr [gMouseLButtonDown], edx
            jne L0051b367
            cmp eax, 2
            jne L0051b367
            mov eax, dword ptr [gHWnd]
            push eax
            jmp L0051b67c
            xor ebx, ebx
            mov dword ptr [gMouseLButtonDown], ebx
            jmp L0051b699
            mov eax, dword ptr [gWindowActiveState]
            xor ecx, ecx
            cmp eax, 2
            sete cl
            mov dword ptr [gMouseRButtonDown], ecx
            mov ecx, dword ptr [gMouseCaptured]
            test ecx, ecx
            jne L0051b367
            cmp eax, 2
            jne L0051b367
            mov edx, dword ptr [gHWnd]
            push edx
    L0051b67c:
            _emit 0xff
        _emit 0x15
        _emit 0x30
        _emit 0x92
        _emit 0x58
        _emit 0x00
            mov dword ptr [gMouseCaptured], 1
            jmp L0051b367
            xor ebx, ebx
            mov dword ptr [gMouseRButtonDown], ebx
    L0051b699:
            cmp dword ptr [gMouseCaptured], ebx
            je L0051b367
            _emit 0xff
        _emit 0x15
        _emit 0xbc
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov dword ptr [gMouseCaptured], ebx
            jmp L0051b367
            mov eax, dword ptr [ebp + 0x10]
            and eax, 0xfff0
            cmp eax, 0xf060
            jne L0051b367
            mov ecx, dword ptr [gHWnd]
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0xfc
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov dword ptr [gHWnd], 0
            call PDShutdownSystem
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            mov esp, ebp
            pop ebp
            ret 0x10
            _emit 0xb6
            _emit 0xb6
            _emit 0x51
            _emit 0x00
            _emit 0x0f
            _emit 0xb6
            _emit 0x51
            _emit 0x00
            _emit 0x41
            _emit 0xb6
            _emit 0x51
            _emit 0x00
            _emit 0x18
            _emit 0xb5
            _emit 0x51
            _emit 0x00
            _emit 0x4b
            _emit 0xb6
            _emit 0x51
            _emit 0x00
            _emit 0x91
            _emit 0xb6
            _emit 0x51
            _emit 0x00
            _emit 0x18
            _emit 0xb5
            _emit 0x51
            _emit 0x00
            _emit 0x67
            _emit 0xb3
            _emit 0x51
            _emit 0x00
            _emit 0x00
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x01
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x05
            _emit 0x06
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
