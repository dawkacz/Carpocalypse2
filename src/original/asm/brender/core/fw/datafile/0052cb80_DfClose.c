/* Original assembly of DfClose. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052cb80
void C2_NAKED C2_HOOK_STDCALL DfClose(br_datafile* df) {
    __asm {
            push esi
    L0052cb81:
            mov eax, dword ptr [DatafileStackTop]
    L0052cb86:
            test eax, eax
            jg L0052cb8e
            xor ecx, ecx
            jmp L0052cb98
    L0052cb8e:
            lea ecx, [eax + eax*2]
            mov ecx, dword ptr [ecx*4 + _diag_scratch+0x7c]
    L0052cb98:
            cmp ecx, 0x15
            je L0052cbea
            test eax, eax
            jg L0052cba5
            xor esi, esi
            jmp L0052cbaf
    L0052cba5:
            lea edx, [eax + eax*2]
            mov esi, dword ptr [edx*4 + _diag_scratch+0x7c]
    L0052cbaf:
            test eax, eax
            jg L0052cbc5
            push 0x667530
            call BrFailure
            mov eax, dword ptr [DatafileStackTop]
            add esp, 4
    L0052cbc5:
            dec eax
            mov dword ptr [DatafileStackTop], eax
            lea ecx, [eax + eax*2]
            mov ecx, dword ptr [ecx*4 + DatafileStack]
            cmp esi, ecx
            je L0052cb86
            push ecx
            push esi
            push 0x667548
            call BrFailure
            add esp, 0xc
            jmp L0052cb81
    L0052cbea:
            test eax, eax
            jg L0052cc00
            push 0x667530
            call BrFailure
            mov eax, dword ptr [DatafileStackTop]
            add esp, 4
    L0052cc00:
            dec eax
            mov dword ptr [DatafileStackTop], eax
            lea edx, [eax + eax*2]
            mov eax, dword ptr [edx*4 + DatafileStack]
            cmp eax, 0x15
            je L0052cc25
            push eax
            push 0x15
            push 0x667548
            call BrFailure
            add esp, 0xc
    L0052cc25:
            mov esi, dword ptr [esp + 8]
            mov eax, dword ptr [esi]
            push eax
            call BrFileClose
            add esp, 4
            push esi
            call BrResFree
            add esp, 4
            pop esi
            ret 4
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
            nop
            nop
    }
}
