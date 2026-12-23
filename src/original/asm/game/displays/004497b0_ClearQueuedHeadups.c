/* Original assembly of ClearQueuedHeadups. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004497b0
void C2_NAKED C2_HOOK_FASTCALL ClearQueuedHeadups(void) {
    __asm {
            mov eax, dword ptr [gQueued_headup_count]
            push ebx
            mov ecx, eax
            push esi
            shl ecx, 5
            add ecx, eax
            push edi
            lea edx, [eax + ecx*2]
            shl edx, 2
            test eax, eax
            je L004497ee
    L004497c9:
            sub edx, 0x10c
            mov esi, offset gQueued_headups+0x10c
            mov ecx, edx
            mov edi, offset gQueued_headups
            mov ebx, ecx
            dec eax
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            test eax, eax
            rep movsb
            jne L004497c9
    L004497ee:
            pop edi
            pop esi
            mov dword ptr [gQueued_headup_count], eax
            pop ebx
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
    }
}
