/* Original assembly of EarnCredits2. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044b300
void C2_NAKED C2_HOOK_FASTCALL EarnCredits2(int pAmount, const char* pPrefix_text) {
    __asm {
            mov eax, dword ptr [gRace_finished]
            sub esp, 0x100
            test eax, eax
            push ebx
            push ebp
            push esi
            mov ebx, edx
            mov esi, ecx
            jne L0044b429
            call GetTotalTime
            test esi, esi
            mov ebp, eax
            je L0044b429
            mov eax, dword ptr [gCredit_multiplier]
            push edi
            test eax, eax
            je L0044b336
            imul esi, eax
    L0044b336:
            mov eax, dword ptr [gLast_credit_headup__displays]
            mov edi, esi
            test eax, eax
            jl L0044b358
            mov edx, dword ptr [gLast_earn_time]
            mov eax, ebp
            sub eax, edx
            cmp eax, 0x7d0
            jae L0044b358
            add esi, dword ptr [gLast_credit_amount]
    L0044b358:
            cmp esi, 1
            mov dword ptr [gLast_credit_amount], esi
            jle L0044b377
            mov ecx, 0xc
            call GetMiscString
            push eax
            push esi
            push ebx
            push offset gMatchString_00591604
            jmp L0044b3ea
    L0044b377:
            test esi, esi
            jle L0044b39b
            mov ecx, 0xd
            call GetMiscString
            lea edx, [esp + 0x10]
            push eax
            push ebx
            push offset gMatchString_005915fc
            push edx
            call sprintf
            add esp, 0x10
            jmp L0044b3f7
    L0044b39b:
            cmp esi, -1
            jge L0044b3ce
            mov ecx, 0xc
            call GetMiscString
            neg esi
            push eax
            push esi
            push ebx
            mov ecx, 0xe
            call GetMiscString
            push eax
            lea eax, [esp + 0x20]
            push offset gMatchString_005915f0
            push eax
            call sprintf
            add esp, 0x18
            jmp L0044b3f7
    L0044b3ce:
            mov ecx, 0xd
            call GetMiscString
            mov ecx, 0xe
            push eax
            call GetMiscString
            push eax
            push ebx
            push offset gMatchString_005915e4
    L0044b3ea:
            lea ecx, [esp + 0x20]
            push ecx
            call sprintf
            add esp, 0x14
    L0044b3f7:
            mov eax, dword ptr [gProgram_state]
            lea edx, [esp + 0x10]
            push 1
            push edx
            add eax, edi
            push -4
            push 0x7d0
            xor edx, edx
            mov ecx, 4
            mov dword ptr [gProgram_state], eax
            call NewTextHeadupSlot2
            mov dword ptr [gLast_credit_headup__displays], eax
            mov dword ptr [gLast_earn_time], ebp
            pop edi
    L0044b429:
            pop esi
            pop ebp
            pop ebx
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
            nop
            nop
            nop
            nop
            nop
    }
}
