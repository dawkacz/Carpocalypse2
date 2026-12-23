/* Original assembly of PDGetTotalTime. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051d410
tU32 C2_NAKED C2_HOOK_FASTCALL PDGetTotalTime(void) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x14
            mov eax, dword ptr [gPerformanceCounterInitialized]
            test eax, eax
            je L0051d495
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
            add ecx, eax
            mov eax, dword ptr [gPerformanceCounterStart]
            adc esi, edx
            mov edx, dword ptr [gPerformanceCounterStart+0x4]
            sub ecx, eax
            mov eax, dword ptr [gPerformanceCounterFrequency_ms]
            sbb esi, edx
            mov edx, dword ptr [gPerformanceCounterFrequency_ms+0x4]
            push edx
            push eax
            push esi
            push ecx
            call _alldiv
            mov dword ptr [ebp - 0x10], edx
            pop esi
            mov esp, ebp
            pop ebp
            ret
    L0051d495:
            xor eax, eax
            mov esp, ebp
            pop ebp
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
