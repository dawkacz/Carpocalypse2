/* Original assembly of Win32AllocateActionReplayBuffer. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051b810
void C2_NAKED C2_HOOK_FASTCALL Win32AllocateActionReplayBuffer(void) {
    __asm {
            mov eax, dword ptr [gWin32ActionReplayBufferAllocated]
            sub esp, 0x20
            push edi
            xor edi, edi
            test eax, eax
            jne L0051b98e
            push esi
            lea eax, [esp + 8]
            push ebx
            _emit 0x8b
        _emit 0x1d
        _emit 0x44
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push eax
            mov dword ptr [gWin32ActionReplayBufferAllocated], 1
            mov dword ptr [esp + 0x10], 0x20
            call ebx
            mov ecx, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            push ecx
            push edx
            push offset gMatchFloat_00662a5c
            call dr_dprintf
            mov eax, dword ptr [esp + 0x38]
            add esp, 0x24
            cmp eax, 0x16e3600
            mov esi, offset gMatchData_007a1200
            jae L0051b890
            mov esi, 0x7a120
            jmp L0051b8aa
    L0051b890:
            cmp eax, 0x1e84800
            jae L0051b89e
            mov esi, 0x1e8480
            jmp L0051b8aa
    L0051b89e:
            cmp eax, 0x2dc6c00
            jae L0051b8aa
            mov esi, 0x3d0900
    L0051b8aa:
            push esi
            push offset gMatchFloat_00662a24
            call dr_dprintf
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x20]
            add eax, ecx
            add esp, 8
            cmp esi, eax
            jbe L0051b8da
            lea esi, [eax - 0x100000]
            push esi
            push offset gMatchFloat_006629d4
            call dr_dprintf
            add esp, 8
    L0051b8da:
            cmp esi, 0x10000
            jge L0051b8f9
            mov esi, 0x10000
            push esi
            push offset gMatchFloat_0066297c
            call dr_dprintf
            add esp, 8
            cmp esi, esi
            jl L0051b91b
    L0051b8f9:
            push 0xf4
            push esi
            call BrMemAllocate
            mov edi, eax
            add esp, 8
            test edi, edi
            jne L0051b91b
            sub esi, 0x10000
            cmp esi, 0x10000
            jge L0051b8f9
    L0051b91b:
            test edi, edi
            mov dword ptr [gPDActionReplayBuffer], edi
            je L0051b938
            push 0x3e8
            mov dword ptr [gPDActionReplayBufferSize], esi
            _emit 0xff
        _emit 0x15
        _emit 0x94
        _emit 0x90
        _emit 0x58
        _emit 0x00
            jmp L0051b942
    L0051b938:
            mov dword ptr [gPDActionReplayBufferSize], 0
    L0051b942:
            push esi
            push offset gMatchFloat_0066293c
            call dr_dprintf
            add esp, 8
            lea edx, [esp + 0xc]
            push edx
            call ebx
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x20]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            push eax
            push ecx
            push offset gMatchFloat_006627e8
            call dr_dprintf
            add esp, 0x24
            pop ebx
            pop esi
    L0051b98e:
            pop edi
            add esp, 0x20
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
