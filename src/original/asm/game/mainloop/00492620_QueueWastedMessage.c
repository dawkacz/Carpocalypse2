/* Original assembly of QueueWastedMessage. mainloop.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00492620
void C2_NAKED C2_HOOK_FASTCALL QueueWastedMessage(int pIndex) {
    __asm {
            mov eax, dword ptr [gQueued_wasted_messages_count]
            push esi
            cmp eax, 5
            mov esi, ecx
            jne L00492655
            mov eax, offset gQueued_wasted_messages+0x4
    L00492632:
            mov ecx, dword ptr [eax]
            mov dword ptr [eax - 4], ecx
            add eax, 4
            cmp eax, offset gCompletion_bonus_post_race
            jl L00492632
            mov dword ptr [gQueued_wasted_messages_count], 4
            call GetTotalTime
            mov dword ptr [gLast_wasted_message_start], eax
    L00492655:
            mov eax, dword ptr [gQueued_wasted_messages_count]
            test eax, eax
            jne L00492668
            call GetTotalTime
            mov dword ptr [gLast_wasted_message_start], eax
    L00492668:
            mov eax, dword ptr [gQueued_wasted_messages_count]
            mov dword ptr [eax*4 + gQueued_wasted_messages], esi
            inc eax
            mov dword ptr [gQueued_wasted_messages_count], eax
            pop esi
            ret
            nop
            nop
            nop
            nop
    }
}
