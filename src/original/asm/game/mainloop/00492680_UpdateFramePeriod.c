/* Original assembly of UpdateFramePeriod. mainloop.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00492680
void C2_NAKED C2_HOOK_FASTCALL UpdateFramePeriod(tU32* pCamera_period) {
    __asm {
            mov eax, dword ptr [gPed_676914]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov ebx, ecx
            je L004926eb
            mov ecx, dword ptr [gLast_replay_frame_time]
            mov edx, dword ptr [gLast_tick_count]
            mov eax, ecx
            mov dword ptr [gLast_tick_count], ecx
            sub eax, edx
            cdq
            xor eax, edx
            sub eax, edx
            mov dword ptr [gFrame_period], eax
            call PDGetTotalTime
            mov edi, eax
            call GetTotalTime
            mov ecx, dword ptr [gOld_camera_time]
            mov esi, eax
            test ecx, ecx
            je L004926cd
            mov eax, edi
            sub eax, ecx
            jmp L004926cf
    L004926cd:
            xor eax, eax
    L004926cf:
            mov dword ptr [ebx], eax
            mov eax, dword ptr [gFrame_period]
            test eax, eax
            mov dword ptr [gOld_camera_time], edi
            je L004927d5
            mov dword ptr [ebx], eax
            jmp L004927d0
    L004926eb:
            call PDGetTotalTime
            mov edx, dword ptr [gFrame_period]
            mov esi, eax
            mov eax, dword ptr [gLast_tick_count]
            mov ecx, esi
            add eax, edx
            mov edx, dword ptr [gActual_last_tick_count]
            mov edi, esi
            sub ecx, edx
            sub edi, eax
            cmp ecx, 0x1f4
            mov dword ptr [gLast_tick_count], eax
            mov dword ptr [gFrame_period], ecx
            jbe L00492774
            mov edx, dword ptr [gRace_start]
            mov eax, esi
            sub eax, edx
            cmp eax, 0x7d0
            jbe L00492774
            mov eax, 0xcccccccd
            mov dword ptr [gLast_tick_count], esi
            mul dword ptr [gAverage_frame_period]
            mov eax, dword ptr [gNet_mode]
            mov ecx, edx
            shr ecx, 3
            test eax, eax
            mov dword ptr [gFrame_period], ecx
            je L00492774
            sub eax, 2
            je L00492774
            dec eax
            jne L00492774
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov dword ptr [ecx + 0x49c], 0
            mov ecx, dword ptr [gFrame_period]
    L00492774:
            mov eax, dword ptr [gAverage_frame_period]
            mov ebp, dword ptr [gRace_start]
            lea edx, [eax + eax*8]
            mov eax, 0xcccccccd
            mul edx
            mov eax, esi
            shr edx, 3
            sub eax, ebp
            add edx, ecx
            cmp eax, 0x7d0
            mov dword ptr [gAverage_frame_period], edx
            jbe L004927b1
            mov eax, 0xcccccccd
            mul edx
            mov ecx, edx
            shr ecx, 3
            mov dword ptr [gFrame_period], ecx
    L004927b1:
            lea eax, [edi + ecx]
            test eax, eax
            jg L004927c0
            mov dword ptr [gLast_tick_count], esi
            jmp L004927c8
    L004927c0:
            mov ecx, eax
            mov dword ptr [gFrame_period], ecx
    L004927c8:
            mov dword ptr [ebx], ecx
            mov dword ptr [gActual_last_tick_count], esi
    L004927d0:
            mov eax, dword ptr [gFrame_period]
    L004927d5:
            cmp eax, 0xa
            jae L004927e6
            mov dword ptr [gFrame_period], 0xa
            jmp L004927f7
    L004927e6:
            cmp eax, 0x3e8
            jbe L004927fd
            mov dword ptr [gFrame_period], 0x3e8
    L004927f7:
            mov dword ptr [gLast_tick_count], esi
    L004927fd:
            mov eax, dword ptr [ebx]
            cmp eax, 0xa
            jae L0049280f
            mov dword ptr [ebx], 0xa
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0049280f:
            cmp eax, 0x3e8
            jbe L0049281c
            mov dword ptr [ebx], 0x3e8
    L0049281c:
            pop edi
            pop esi
            pop ebp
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
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
