/* Original assembly of SetPissed. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004df220
int C2_NAKED C2_HOOK_FASTCALL SetPissed(tPowerup* powerup, tCar_spec* car) {
    __asm {
            push ecx
            push ebx
            push edi
            test edx, edx
            mov edi, ecx
            je L004df2d9
            cmp dword ptr [edx + 0xc], 8
            jne L004df2d9
            mov ecx, dword ptr [gXXX_outlet]
            push esi
            push ebp
            push -1
            push -1
            push 0xff
            push 0xff
            push 1
            mov edx, 0xe11
            call DRS3StartSound2
            mov edx, 0xbb8
            mov ecx, 0x5dc
            call IRandomBetween
            mov esi, eax
            call GetTotalTime
            add esi, eax
            mov ebp, offset gPissed_flicker_frames
            mov dword ptr [gPissed_next_time], esi
            mov eax, dword ptr [edi + 0x24]
            mov ecx, dword ptr [eax]
            mov dword ptr [gCredit_multiplier], ecx
            mov edx, dword ptr [edi + 0x48]
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [gPissed_hold_time], eax
    L004df292:
            mov esi, ebp
            mov ebx, 1
    L004df299:
            mov ecx, dword ptr [edi + 0x48]
            mov edx, dword ptr [ecx]
            mov dword ptr [esi - 0x30], edx
            mov eax, dword ptr [edi + 0x48]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [eax + 4]
            push ecx
            push edx
            call FRandomBetween
            fst dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [esi]
            push eax
            push 0
            call FRandomBetween
            fstp dword ptr [esi + 0x30]
            add esi, 4
            dec ebx
            jne L004df299
            add ebp, 0xc
            cmp ebp, offset gPissed_flicker_limit
            jl L004df292
            pop ebp
            pop esi
    L004df2d9:
            mov ebx, dword ptr [gPowerup_array]
            mov eax, 0x2fa0be83
            sub edi, ebx
            imul edi
            mov eax, edx
            pop edi
            sar eax, 5
            mov ecx, eax
            pop ebx
            shr ecx, 0x1f
            add eax, ecx
            pop ecx
            ret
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
