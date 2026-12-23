/* Original assembly of PDSetKeyArray. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051cef0
void C2_NAKED C2_HOOK_FASTCALL PDSetKeyArray(int* pKeys, int pMark) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x114
            push ebx
            push esi
            push edi
            xor ebx, ebx
            mov edi, edx
            mov esi, ecx
            mov dword ptr [gKeys_pressed], ebx
            call SDL3ServiceMessages
            cmp dword ptr [gWindowActiveState], 2
            jne L0051d14b
            cmp dword ptr [gTime_app_activated], ebx
            je L0051cfba
            cmp dword ptr [gPerformanceCounterInitialized], ebx
            je L0051cfa4
            lea eax, [ebp - 0xc]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x40
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [ebp - 8]
            mov ebx, 0x10
            cdq
            mov dword ptr [ebp - 0x14], eax
            mov dword ptr [ebp - 0x10], edx
            mov dword ptr [ebp - 4], ebx
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 0x10]
            shld edx, eax, cl
            shl eax, cl
            mov dword ptr [ebp - 0x10], edx
            mov dword ptr [ebp - 0x14], eax
            mov dword ptr [ebp - 4], ebx
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 0x10]
            shld edx, eax, cl
            shl eax, cl
            mov ecx, dword ptr [ebp - 0xc]
            xor ebx, ebx
            add eax, ecx
            mov ecx, dword ptr [gPerformanceCounterStart+0x4]
            adc edx, ebx
            mov ebx, dword ptr [gPerformanceCounterStart]
            sub eax, ebx
            sbb edx, ecx
            mov ecx, dword ptr [gPerformanceCounterFrequency_ms+0x4]
            push ecx
            mov ecx, dword ptr [gPerformanceCounterFrequency_ms]
            push ecx
            push edx
            push eax
            call _alldiv
            mov dword ptr [ebp - 0x10], edx
            xor ebx, ebx
            jmp L0051cfa6
    L0051cfa4:
            xor eax, eax
    L0051cfa6:
            mov edx, dword ptr [gTime_app_activated]
            add edx, 0x3e8
            cmp eax, edx
            jb L0051d14b
    L0051cfba:
            mov eax, dword ptr [gDirectInputDevice]
            lea edx, [ebp - 0x114]
            mov dword ptr [gTime_app_activated], ebx
            push edx
            mov ecx, dword ptr [eax]
            push 0x100
            push eax
            call dword ptr [ecx + 0x24]
            cmp eax, ebx
            je L0051d04f
            push offset gMatchFloat_006630fc
            call dr_dprintf
            add esp, 4
            push offset gMatchFloat_006630d8
            call dr_dprintf
            mov eax, dword ptr [gDirectInputDevice]
            add esp, 4
            cmp eax, ebx
            je L0051d009
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            mov eax, dword ptr [gDirectInputDevice]
    L0051d009:
            mov edx, dword ptr [eax]
            lea ecx, [ebp - 0x114]
            push ecx
            push 0x100
            push eax
            call dword ptr [edx + 0x24]
            cmp eax, ebx
            je L0051d042
            push offset gMatchFloat_006630a4
            call dr_dprintf
            add esp, 4
            push offset gMatchString_00663094
            call dr_dprintf
            add esp, 4
            mov dword ptr [esi], ebx
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret
    L0051d042:
            push offset gMatchFloat_0066307c
            call dr_dprintf
            add esp, 4
    L0051d04f:
            xor ecx, ecx
            mov dl, 0x80
    L0051d053:
            mov eax, dword ptr [ecx*4 + gScan_code+0x30]
            cmp eax, ebx
            je L0051d137
            cmp eax, 0xff
            jne L0051d110
            cmp ecx, 3
            ja L0051d137
            jmp dword ptr [ecx*4 + 0x51d154]
            mov eax, dword ptr [gScan_code+0x50]
            test byte ptr [ebp + eax - 0x114], dl
            jne L0051d0a8
            mov eax, dword ptr [gScan_code+0x44]
            test byte ptr [ebp + eax - 0x114], dl
            jne L0051d0a8
            cmp dword ptr [esi], edi
            jne L0051d137
            mov dword ptr [esi], ebx
            jmp L0051d137
    L0051d0a8:
            mov dword ptr [esi], edi
            jmp L0051d137
            mov eax, dword ptr [gScan_code+0x54]
            test byte ptr [ebp + eax - 0x114], dl
            jne L0051d0d5
            mov eax, dword ptr [gScan_code+0x48]
            test byte ptr [ebp + eax - 0x114], dl
            jne L0051d0d5
            cmp dword ptr [esi + 4], edi
            jne L0051d137
            mov dword ptr [esi + 4], ebx
            jmp L0051d137
    L0051d0d5:
            mov dword ptr [esi + 4], edi
            jmp L0051d137
            mov eax, dword ptr [gScan_code+0x58]
            test byte ptr [ebp + eax - 0x114], dl
            jne L0051d108
            mov eax, dword ptr [gScan_code+0x4c]
            test byte ptr [ebp + eax - 0x114], dl
            jne L0051d108
            cmp dword ptr [esi + 8], edi
            je L0051d100
            cmp dword ptr [esi + 0xc], edi
            jne L0051d137
    L0051d100:
            mov dword ptr [esi + 8], ebx
            mov dword ptr [esi + 0xc], ebx
            jmp L0051d137
    L0051d108:
            mov dword ptr [esi + 8], edi
            mov dword ptr [esi + 0xc], edi
            jmp L0051d137
    L0051d110:
            test byte ptr [ebp + eax - 0x114], dl
            je L0051d12f
            mov dword ptr [esi + ecx*4], edi
            mov eax, dword ptr [gKeys_pressed]
            shl eax, 8
            lea eax, [eax + ecx + 1]
            mov dword ptr [gKeys_pressed], eax
            jmp L0051d137
    L0051d12f:
            cmp dword ptr [esi + ecx*4], edi
            jne L0051d137
            mov dword ptr [esi + ecx*4], ebx
    L0051d137:
            inc ecx
            cmp ecx, 0x97
            jl L0051d053
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret
    L0051d14b:
            mov dword ptr [esi], ebx
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret
            _emit 0x7d
            _emit 0xd0
            _emit 0x51
            _emit 0x00
            _emit 0xaf
            _emit 0xd0
            _emit 0x51
            _emit 0x00
            _emit 0xda
            _emit 0xd0
            _emit 0x51
            _emit 0x00
            _emit 0xda
            _emit 0xd0
            _emit 0x51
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
            _emit 0xa1
            _emit 0xa0
            _emit 0xce
            _emit 0x6a
            _emit 0x00
            _emit 0x85
            _emit 0xc0
            _emit 0x74
            _emit 0x1b
            _emit 0x8b
            _emit 0x08
            _emit 0x50
            _emit 0xff
            _emit 0x51
            _emit 0x20
            _emit 0xa1
            _emit 0xa0
            _emit 0xce
            _emit 0x6a
            _emit 0x00
            _emit 0x50
            _emit 0x8b
            _emit 0x10
            _emit 0xff
            _emit 0x52
            _emit 0x08
            _emit 0xc7
            _emit 0x05
            _emit 0xa0
            _emit 0xce
            _emit 0x6a
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xa1
            _emit 0x78
            _emit 0xcc
            _emit 0x6a
            _emit 0x00
            _emit 0x85
            _emit 0xc0
            _emit 0x74
            _emit 0x10
            _emit 0x8b
            _emit 0x08
            _emit 0x50
            _emit 0xff
            _emit 0x51
            _emit 0x08
            _emit 0xc7
            _emit 0x05
            _emit 0x78
            _emit 0xcc
            _emit 0x6a
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xc3
            _emit 0x90
            _emit 0x90
            _emit 0xa1
            _emit 0xa0
            _emit 0xce
            _emit 0x6a
            _emit 0x00
            _emit 0x85
            _emit 0xc0
            _emit 0x74
            _emit 0x06
            _emit 0x8b
            _emit 0x08
            _emit 0x50
            _emit 0xff
            _emit 0x51
            _emit 0x1c
            _emit 0xc3
            _emit 0xa1
            _emit 0xa0
            _emit 0xce
            _emit 0x6a
            _emit 0x00
            _emit 0x85
            _emit 0xc0
            _emit 0x74
            _emit 0x06
            _emit 0x8b
            _emit 0x08
            _emit 0x50
            _emit 0xff
            _emit 0x51
            _emit 0x20
            _emit 0xc3
    }
}
