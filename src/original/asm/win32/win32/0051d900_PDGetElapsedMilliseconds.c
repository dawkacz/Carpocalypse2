/* Original assembly of PDGetElapsedMilliseconds. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051d900
tU32 C2_NAKED C2_HOOK_FASTCALL PDGetElapsedMilliseconds(void) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x14
            mov eax, dword ptr [gPerformanceCounterInitialized]
            test eax, eax
            je L0051d987
            lea eax, [ebp - 0xc]
            push esi
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x40
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [ebp - 8]
            mov esi, 0x10
            cdq
            mov dword ptr [ebp - 0x14], eax
            mov dword ptr [ebp - 0x10], edx
            mov dword ptr [ebp - 4], esi
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 0x10]
            shld edx, eax, cl
            shl eax, cl
            mov dword ptr [ebp - 0x10], edx
            mov dword ptr [ebp - 0x14], eax
            mov dword ptr [ebp - 4], esi
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 0x10]
            shld edx, eax, cl
            shl eax, cl
            mov ecx, dword ptr [ebp - 0xc]
            xor esi, esi
            add eax, ecx
            mov ecx, dword ptr [gPerformanceCounterStart+0x4]
            adc edx, esi
            mov esi, dword ptr [gPerformanceCounterStart]
            sub eax, esi
            sbb edx, ecx
            mov ecx, dword ptr [gPerformanceCounterFrequency_ms+0x4]
            push ecx
            mov ecx, dword ptr [gPerformanceCounterFrequency_ms]
            push ecx
            push edx
            push eax
            call _alldiv
            mov dword ptr [ebp - 0x10], edx
            pop esi
            mov esp, ebp
            pop ebp
            ret
    L0051d987:
            xor eax, eax
            mov esp, ebp
            pop ebp
            ret
            nop
            nop
            nop
    }
}
