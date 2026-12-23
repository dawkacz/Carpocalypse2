/* Original assembly of ProcessCurrentObjective. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004aa900
void C2_NAKED C2_HOOK_FASTCALL ProcessCurrentObjective(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    __asm {
            sub esp, 0x11c
            push ebx
            push esi
            mov esi, ecx
            push edi
            mov eax, dword ptr [esi + 4]
            dec eax
            cmp eax, 8
            ja L004aad3f
            jmp dword ptr [eax*4 + 0x4aad4c]
            xor ebx, ebx
            sub edx, ebx
            je L004aaa22
            dec edx
            jne L004aad3f
            mov ax, word ptr [esi + 0xe8]
            cmp ax, 0x4e20
            jle L004aa956
            movsx edx, ax
            sub edx, 0x4e20
            mov ecx, esi
            call ShiftOpponentsProjectedRoute
            mov word ptr [esi + 0xe8], 0x4e20
    L004aa956:
            cmp dword ptr [esi + 0x7c], 0xa
            jg L004aa96b
            cmp byte ptr [esi + 0xb8], bl
            jne L004aa96b
            mov ecx, esi
            call CalcRaceRoute
    L004aa96b:
            cmp dword ptr [esi + 0x7c], ebx
            je L004aa988
            push ebx
            push ebx
            push ebx
            mov edx, 1
            mov ecx, esi
            call ProcessFollowPath
            mov edi, eax
            cmp edi, 1
            jne L004aa9ad
            jmp L004aa98c
    L004aa988:
            mov edi, dword ptr [esp + 0xc]
    L004aa98c:
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065a994
            call DoNotDprintf_opponent
            add esp, 8
            push 4
            push esi
            call NewObjective
            add esp, 8
    L004aa9ad:
            cmp edi, ebx
            je L004aad3f
            cmp edi, 2
            je L004aaa39
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push 0x65a97c
            call DoNotDprintf_opponent
            mov ecx, dword ptr [esi + 0xb0]
            add esp, 8
            or ecx, 1
            mov dword ptr [esi + 0xb0], ecx
            mov esi, dword ptr [esi + 4]
            dec esi
            je L004aaa12
            dec esi
            je L004aaa02
            sub esi, 2
            jne L004aad3f
            dec dword ptr [gNum_of_opponents_getting_near]
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
    L004aaa02:
            dec dword ptr [gNum_of_opponents_pursuing]
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
    L004aaa12:
            dec dword ptr [gNum_of_opponents_completing_race]
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
    L004aaa22:
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065a948
            call DoNotDprintf_opponent
            add esp, 8
    L004aaa39:
            mov ecx, esi
            mov dword ptr [esi + 0x7c], ebx
            call CalcRaceRoute
            xor edx, edx
            mov ecx, esi
            push ebx
            push ebx
            push ebx
            call ProcessFollowPath
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            mov ecx, esi
            call ProcessPursueAndTwat
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            xor ebx, ebx
            sub edx, ebx
            je L004aab68
            dec edx
            jne L004aad3f
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [esi + 0x190]
            cmp eax, ecx
            jbe L004aaa9b
            mov ecx, esi
            call ObjectiveComplete
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
    L004aaa9b:
            mov ax, word ptr [esi + 0xe8]
            cmp ax, 0x4e20
            jle L004aaac1
            movsx edx, ax
            sub edx, 0x4e20
            mov ecx, esi
            call ShiftOpponentsProjectedRoute
            mov word ptr [esi + 0xe8], 0x4e20
    L004aaac1:
            mov eax, dword ptr [esi + 0x7c]
            cmp eax, 0xc
            jge L004aaad7
            mov edx, 0xc
            mov ecx, esi
            sub edx, eax
            call TopUpRandomRoute
    L004aaad7:
            push ebx
            push ebx
            push ebx
            mov edx, 1
            mov ecx, esi
            call ProcessFollowPath
            cmp eax, 2
            jne L004aad3f
            lea ecx, [esp + 0xc]
            lea edx, [esp + 0x1c]
            push ecx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [esi + 0x7c], ebx
            push edx
            mov edx, dword ptr [ecx + 0x10]
            lea eax, [esp + 0x18]
            push eax
            add edx, 0x50
            xor ecx, ecx
            call FindNearestGeneralSection
            mov edx, eax
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x74]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x70]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x78]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            jne L004aab40
            push 1
            jmp L004aab41
    L004aab40:
            push ebx
    L004aab41:
            mov ecx, esi
            call AddToOpponentsProjectedRoute
            or edx, 0xffffffff
            mov ecx, esi
            call TopUpRandomRoute
            xor edx, edx
            mov ecx, esi
            push ebx
            push ebx
            push ebx
            call ProcessFollowPath
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
    L004aab68:
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065a918
            call DoNotDprintf_opponent
            add esp, 8
            mov edx, 0x5a
            mov ecx, 0x1e
            call IRandomBetween
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            lea eax, [eax + eax*4]
            mov dword ptr [esi + 0x7c], ebx
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea edx, [ecx + eax*8]
            lea eax, [esp + 0xc]
            mov dword ptr [esi + 0x190], edx
            push eax
            mov eax, dword ptr [esi + 8]
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x14]
            push ecx
            push edx
            mov edx, dword ptr [eax + 0x10]
            add edx, 0x50
            xor ecx, ecx
            call FindNearestGeneralSection
            mov edx, eax
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x74]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x70]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x78]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            jne L004aabf7
            push 1
            jmp L004aabf8
    L004aabf7:
            push ebx
    L004aabf8:
            mov ecx, esi
            call AddToOpponentsProjectedRoute
            or edx, 0xffffffff
            mov ecx, esi
            call TopUpRandomRoute
            xor edx, edx
            mov ecx, esi
            push ebx
            push ebx
            push ebx
            call ProcessFollowPath
            mov ecx, dword ptr [esi + 8]
            lea edx, [esp + 0x28]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065a8f8
            push edx
            call sprintf
            add esp, 0xc
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            mov ecx, esi
            call ProcessGetNearPlayer
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            mov ecx, esi
            call ProcessLevitate
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            mov eax, dword ptr [esi + 8]
            add eax, 0x12d0
            xor ebx, ebx
            mov dword ptr [eax], ebx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x12b8], ebx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x12c0], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x1254], ebx
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            xor ebx, ebx
            sub edx, ebx
            je L004aacd0
            dec edx
            je L004aacb1
            dec edx
            jne L004aad3f
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x12c0], ebx
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
    L004aacb1:
            mov esi, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 8]
            fld dword ptr [edx + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            fstp dword ptr [esi + 0x12c0]
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
    L004aacd0:
            mov eax, dword ptr [esi]
            push eax
            push offset gMatchFloat_0065a8d0
            call DoNotDprintf_opponent
            mov ecx, dword ptr [esi + 8]
            add esp, 8
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065a894
            call DoNotDprintf_opponent
            add esp, 8
            mov ecx, esi
            push ebx
            call RematerialiseOpponentOnNearestSection
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x12b8], ebx
            mov esi, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            fstp dword ptr [esi + 0x12c0]
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            mov ecx, esi
            call ProcessWaitForSomeHaplessSod
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            mov ecx, esi
            call ProcessReturnToStart
    L004aad3f:
            pop edi
            pop esi
            pop ebx
            add esp, 0x11c
            ret
            lea ecx, [ecx]
            _emit 0x1f
            _emit 0xa9
            _emit 0x4a
            _emit 0x00
            _emit 0x59
            _emit 0xaa
            _emit 0x4a
            _emit 0x00
            _emit 0x6a
            _emit 0xaa
            _emit 0x4a
            _emit 0x00
            _emit 0x3b
            _emit 0xac
            _emit 0x4a
            _emit 0x00
            _emit 0x4c
            _emit 0xac
            _emit 0x4a
            _emit 0x00
            _emit 0x5d
            _emit 0xac
            _emit 0x4a
            _emit 0x00
            _emit 0x8e
            _emit 0xac
            _emit 0x4a
            _emit 0x00
            _emit 0x27
            _emit 0xad
            _emit 0x4a
            _emit 0x00
            _emit 0x38
            _emit 0xad
            _emit 0x4a
            _emit 0x00
    }
}
