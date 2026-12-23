/* Original assembly of SynchronizeActionReplay. replay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e7110
void C2_NAKED C2_HOOK_FASTCALL SynchronizeActionReplay(void) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x24
            push esi
            call ARGetReplayRate
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            xor esi, esi
            fnstsw ax
            test ah, 0x40
            jne L004e718d
    L004e712e:
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0xc], esi
            mov dword ptr [esp + 8], eax
            fild qword ptr [esp + 8]
            fstp qword ptr [esp + 0x18]
            call PDGetTotalTime
            mov ecx, dword ptr [gLast_synch_time]
            mov dword ptr [esp + 0x14], esi
            sub eax, ecx
            mov dword ptr [esp + 0x10], eax
            fild qword ptr [esp + 0x10]
            fstp qword ptr [esp + 0x20]
            call ARGetReplayRate
            fabs
            fdivr qword ptr [esp + 0x18]
            fcomp qword ptr [esp + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L004e718d
            call ServiceGameInRace
            call ARGetReplayRate
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            je L004e712e
    L004e718d:
            call PDGetTotalTime
            mov dword ptr [gLast_synch_time], eax
            mov eax, dword ptr [gSingle_frame_mode]
            cmp eax, esi
            je L004e71ac
            push esi
            call ARSetReplayRate
            mov dword ptr [gSingle_frame_mode], esi
    L004e71ac:
            pop esi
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
            nop
            nop
    }
}
