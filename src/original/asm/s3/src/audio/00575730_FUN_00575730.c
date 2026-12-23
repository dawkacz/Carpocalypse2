/* Original assembly of FUN_00575730. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00575730
void C2_NAKED C2_HOOK_CDECL FUN_00575730(void) {
    __asm {
            push esi
            mov eax, dword ptr [gQuickTime_module]
            push edi
            xor esi, esi
            cmp eax, esi
            jne L00575750
            call LoadQuickTimeModule
            mov dword ptr [gQuickTime_module], eax
            test eax, eax
            je L005757c3
            mov esi, 1
    L00575750:
            push 0x6736e8
            _emit 0x8b
        _emit 0x3d
        _emit 0xa4
        _emit 0x91
        _emit 0x58
        _emit 0x00
            push eax
            mov dword ptr [gQuickTime_module], eax
            call edi
            mov dword ptr [gQuickTime_call_component_with_storage], eax
            test eax, eax
            je L005757a9
            push 0x6736d8
            mov eax, dword ptr [gQuickTime_module]
            push eax
            call edi
            mov dword ptr [gQuickTime_call_component], eax
            test eax, eax
            mov eax, dword ptr [gQuickTime_module]
            je L005757ae
            push 0x6736c0
            push eax
            call edi
            mov dword ptr [gQuickTime_trap_dispatcher], eax
            test eax, eax
            mov eax, dword ptr [gQuickTime_module]
            je L005757ae
            mov dword ptr [gQuickTime_trap_callback], 0
            jmp L005757ae
    L005757a9:
            mov eax, dword ptr [gQuickTime_module]
    L005757ae:
            test esi, esi
            je L005757c3
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x18
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov dword ptr [gQuickTime_module], 0
    L005757c3:
            pop edi
            pop esi
            ret
    }
}
