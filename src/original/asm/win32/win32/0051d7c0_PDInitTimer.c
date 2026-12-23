/* Original assembly of PDInitTimer. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051d7c0
void C2_NAKED C2_HOOK_FASTCALL PDInitTimer(void) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x14
            lea eax, [ebp - 0xc]
            mov dword ptr [gPerformanceCounterInitialized], 0
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xa8
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L0051d8ef
            mov eax, dword ptr [ebp - 8]
            push edi
            push esi
            mov esi, 0x10
            cdq
            mov dword ptr [gPerformanceCounterInitialized], 1
            mov dword ptr [gPerformanceCounterFrequency_s], eax
            mov dword ptr [gPerformanceCounterFrequency_s+0x4], edx
            mov dword ptr [ebp - 4], esi
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [gPerformanceCounterFrequency_s]
            mov edx, dword ptr [gPerformanceCounterFrequency_s+0x4]
            shld edx, eax, cl
            shl eax, cl
            mov dword ptr [gPerformanceCounterFrequency_s+0x4], edx
            mov dword ptr [gPerformanceCounterFrequency_s], eax
            mov dword ptr [ebp - 4], esi
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [gPerformanceCounterFrequency_s]
            mov edx, dword ptr [gPerformanceCounterFrequency_s+0x4]
            shld edx, eax, cl
            shl eax, cl
            mov ecx, dword ptr [ebp - 0xc]
            add eax, ecx
            lea ecx, [ebp - 0x14]
            adc edx, 0
            push ecx
            mov dword ptr [gPerformanceCounterFrequency_s], eax
            mov dword ptr [gPerformanceCounterFrequency_s+0x4], edx
            _emit 0xff
        _emit 0x15
        _emit 0x40
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [ebp - 4], esi
            cdq
            mov dword ptr [gPerformanceCounterStart], eax
            mov dword ptr [gPerformanceCounterStart+0x4], edx
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [gPerformanceCounterStart]
            mov edx, dword ptr [gPerformanceCounterStart+0x4]
            shld edx, eax, cl
            shl eax, cl
            mov dword ptr [gPerformanceCounterStart+0x4], edx
            mov dword ptr [gPerformanceCounterStart], eax
            mov dword ptr [ebp - 4], esi
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [gPerformanceCounterStart]
            mov edx, dword ptr [gPerformanceCounterStart+0x4]
            shld edx, eax, cl
            shl eax, cl
            mov ecx, dword ptr [ebp - 0x14]
            mov esi, dword ptr [gPerformanceCounterFrequency_s+0x4]
            mov edi, dword ptr [gPerformanceCounterFrequency_s]
            add eax, ecx
            push 0
            push 0x3e8
            adc edx, 0
            push esi
            push edi
            mov dword ptr [gPerformanceCounterStart], eax
            mov dword ptr [gPerformanceCounterStart+0x4], edx
            call _alldiv
            mov dword ptr [gPerformanceCounterFrequency_ms], eax
            mov dword ptr [gPerformanceCounterFrequency_ms+0x4], edx
            push 0
            push 0xf4240
            push esi
            push edi
            call _alldiv
            mov dword ptr [gPerformanceCounterFrequency_us], eax
            mov dword ptr [gPerformanceCounterFrequency_us+0x4], edx
            pop esi
            pop edi
    L0051d8ef:
            mov esp, ebp
            pop ebp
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
