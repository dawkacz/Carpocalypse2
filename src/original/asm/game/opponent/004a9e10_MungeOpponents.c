/* Original assembly of MungeOpponents. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a9e10
void C2_NAKED C2_HOOK_FASTCALL MungeOpponents(void) {
    __asm {
            sub esp, 0x50
            mov eax, dword ptr [gProgram_state+0x1c20]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x14], 0
            jne L004a9e35
            mov eax, dword ptr [gNumber_of_cops_before_faffage]
            test eax, eax
            je L004aa3f7
    L004a9e35:
            mov eax, dword ptr [gProgram_state+0x1c28]
            test eax, eax
            je L004aa3f7
            mov eax, dword ptr [gProgram_state+0x1c2c]
            test eax, eax
            je L004aa3f7
            mov ecx, dword ptr [gAcme_frame_count]
            mov eax, dword ptr [gAcknowledged_start]
            inc ecx
            mov ebx, 1
            test eax, eax
            mov dword ptr [gAcme_frame_count], ecx
            jne L004a9e86
            mov eax, dword ptr [gCountdown]
            test eax, eax
            jne L004a9e86
            mov eax, dword ptr [gStart_jumped]
            mov dword ptr [gAcknowledged_start], ebx
            test eax, eax
            jne L004a9e86
            mov dword ptr [esp + 0x14], ebx
    L004a9e86:
            mov eax, dword ptr [gProgram_state+0x14a0]
            test eax, eax
            je L004aa190
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [gProgram_state+0x15dc]
            cmp eax, ecx
            mov edi, ebx
            mov byte ptr [gProgram_state+0x15e6], 0
            jbe L004aa19a
            fld dword ptr [gProgram_state+0x15d8]
            fld dword ptr [gProgram_state+0x124]
            fld dword ptr [gProgram_state+0x15d4]
            fld dword ptr [gProgram_state+0x120]
            fld dword ptr [gProgram_state+0x15d0]
            fxch st(3)
            fmulp st(4), st(0)
            add eax, 0x1f4
            mov ecx, 0x1e
            fmulp st(1), st(0)
            mov dword ptr [gProgram_state+0x15dc], eax
            faddp st(2), st(0)
            fmul dword ptr [gProgram_state+0x11c]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x10]
            call FastScalarCos
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004a9f06
            mov byte ptr [gProgram_state+0x15e5], bl
    L004a9f06:
            mov eax, dword ptr [gProgram_state+0x15e4]
            mov esi, dword ptr [gProgram_state+0xbc]
            and eax, 0xff
            lea ecx, [esi + 0x50]
            lea edx, [eax + eax*2]
            lea eax, [eax + eax*2]
            fld dword ptr [eax*4 + gProgram_state+0x1490]
            fld dword ptr [edx*4 + gProgram_state+0x148c]
            fsub dword ptr [ecx]
            fxch st(1)
            fsub dword ptr [esi + 0x54]
            lea edx, [edx*4 + gProgram_state+0x148c]
            fld dword ptr [eax*4 + gProgram_state+0x1494]
            fsub dword ptr [esi + 0x58]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gTrail_minimum_distance]
            fnstsw ax
            test ah, 1
            jne L004aa19a
            push 0x3f000000
            push ecx
            lea ecx, [esp + 0x20]
            call CalcNegativeXVector
            mov eax, dword ptr [gProgram_state+0x15e4]
            mov ecx, dword ptr [gProgram_state+0xbc]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            and eax, 0xff
            cmp byte ptr [gProgram_state+0x15e5], 0
            lea edx, [eax + eax*2]
            lea eax, [eax + eax*2]
            fadd dword ptr [edx*4 + gProgram_state+0x148c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            fxch st(2)
            fadd dword ptr [eax*4 + gProgram_state+0x1490]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fxch st(3)
            fadd dword ptr [eax*4 + gProgram_state+0x1494]
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fadd dword ptr [ecx + 0x54]
            fstp dword ptr [esp + 0x34]
            fadd dword ptr [ecx + 0x58]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [edx*4 + gProgram_state+0x148c]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [eax*4 + gProgram_state+0x1490]
            fsub dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [eax*4 + gProgram_state+0x1494]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [ecx + 0x50]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x48]
            fld dword ptr [ecx + 0x54]
            fsub dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [ecx + 0x58]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x50]
            jne L004aa0af
            lea edx, [esp + 0x30]
            lea ecx, [esp + 0x3c]
            call PointVisibleFromHere
            mov edi, eax
            test edi, edi
            je L004aa0a9
            lea edx, [esp + 0x48]
            lea ecx, [esp + 0x54]
            call PointVisibleFromHere
            mov edi, eax
            test edi, edi
            je L004aa0a9
            mov eax, dword ptr [gProgram_state+0xbc]
            lea edx, [eax + 0x50]
            mov eax, dword ptr [gProgram_state+0x15e4]
            and eax, 0xff
            lea ecx, [eax + eax*2]
            lea ecx, [ecx*4 + gProgram_state+0x148c]
            call PointVisibleFromHere
            mov edi, eax
            test edi, edi
            jne L004aa139
    L004aa0a9:
            mov ecx, dword ptr [gProgram_state+0xbc]
    L004aa0af:
            test edi, edi
            je L004aa0c8
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOppo_pursuit_minimum_velocity_ratio]
            fnstsw ax
            test ah, 0x41
            je L004aa0d9
            test edi, edi
            jne L004aa13f
    L004aa0c8:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gTrail_obstructed_distance]
            fnstsw ax
            test ah, 0x41
            jne L004aa13f
    L004aa0d9:
            mov al, byte ptr [gProgram_state+0x15e4]
            cmp al, 0x19
            jae L004aa0eb
            inc al
            mov byte ptr [gProgram_state+0x15e4], al
            jmp L004aa10e
    L004aa0eb:
            push 0x120
            push offset gProgram_state+0x14b0
            push offset gProgram_state+0x14a4
            call memmove
            mov ecx, dword ptr [gProgram_state+0xbc]
            add esp, 0xc
            mov byte ptr [gProgram_state+0x15e6], bl
    L004aa10e:
            mov edx, dword ptr [gProgram_state+0x11c]
            mov eax, dword ptr [gProgram_state+0x120]
            mov dword ptr [gProgram_state+0x15d0], edx
            mov edx, dword ptr [gProgram_state+0x124]
            mov byte ptr [gProgram_state+0x15e5], 0
            mov dword ptr [gProgram_state+0x15d4], eax
            mov dword ptr [gProgram_state+0x15d8], edx
            jmp L004aa13f
    L004aa139:
            mov ecx, dword ptr [gProgram_state+0xbc]
    L004aa13f:
            mov eax, dword ptr [gProgram_state+0x15e4]
            mov ecx, dword ptr [ecx + 0x50]
            and eax, 0xff
            lea eax, [eax + eax*2]
            mov dword ptr [eax*4 + gProgram_state+0x1498], ecx
            mov eax, dword ptr [gProgram_state+0x15e4]
            and eax, 0xff
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0xbc]
            mov ecx, dword ptr [eax + 0x54]
            mov dword ptr [edx*4 + gProgram_state+0x149c], ecx
            mov eax, dword ptr [gProgram_state+0x15e4]
            and eax, 0xff
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0xbc]
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [edx*4 + gProgram_state+0x14a0], ecx
            jmp L004aa19a
    L004aa190:
            mov ecx, offset gProgram_state+0xac
            call StartRecordingTrail
    L004aa19a:
            mov edx, dword ptr [gProgram_state+0x1c20]
            xor ebp, ebp
            xor edi, edi
            xor esi, esi
            test edx, edx
            mov dword ptr [gNum_of_opponents_pursuing], ebp
            mov dword ptr [gNum_of_opponents_getting_near], edi
            mov dword ptr [gNum_of_opponents_completing_race], esi
            jle L004aa1fc
            mov ecx, offset gProgram_state+0x1d24
    L004aa1c1:
            test byte ptr [ecx + 0xac], 2
            jne L004aa1e1
            mov eax, dword ptr [ecx]
            cmp eax, 2
            jne L004aa1d4
            inc ebp
            jmp L004aa1e1
    L004aa1d4:
            cmp eax, 4
            jne L004aa1dc
            inc edi
            jmp L004aa1e1
    L004aa1dc:
            cmp eax, ebx
            jne L004aa1e1
            inc esi
    L004aa1e1:
            add ecx, 0x1a4
            dec edx
            jne L004aa1c1
            mov dword ptr [gNum_of_opponents_completing_race], esi
            mov dword ptr [gNum_of_opponents_getting_near], edi
            mov dword ptr [gNum_of_opponents_pursuing], ebp
    L004aa1fc:
            mov eax, dword ptr [gProgram_state+0x1c20]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            mov ebx, 0xfffffffb
            mov ebp, 0xfffffffe
            jle L004aa2b0
            mov esi, offset gProgram_state+0x1d28
    L004aa220:
            test byte ptr [esi + 0xa8], 2
            jne L004aa293
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L004aa238
            mov dword ptr [esi + 0x54], 0
    L004aa238:
            lea edi, [esi - 8]
            mov ecx, edi
            call CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck
            mov ecx, edi
            call CalcPlayerConspicuousness
            mov ecx, edi
            call ProcessThisOpponent
            mov eax, dword ptr [esi]
            mov edi, dword ptr [eax + 0x153c]
            and edi, 0xfffffffd
            mov dword ptr [eax + 0x153c], edi
            mov eax, dword ptr [esi]
            mov edx, dword ptr [eax + 0x153c]
            and edx, ebx
            mov dword ptr [eax + 0x153c], edx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x153c]
            and ecx, ebp
            mov dword ptr [eax + 0x153c], ecx
            mov edx, dword ptr [esi]
            xor eax, eax
            mov dword ptr [edx + 0x1560], eax
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x1564], eax
    L004aa293:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gProgram_state+0x1c20]
            inc eax
            add esi, 0x1a4
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004aa220
    L004aa2b0:
            mov eax, dword ptr [gNumber_of_cops_before_faffage]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L004aa374
            mov esi, offset gProgram_state+0x4e60
    L004aa2ca:
            test byte ptr [esi + 0xa8], 2
            jne L004aa357
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L004aa2e6
            mov dword ptr [esi + 0x54], 0
    L004aa2e6:
            lea edi, [esi - 8]
            mov ecx, edi
            call CalcDistanceFromHome
            mov ecx, edi
            call CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck
            mov ecx, edi
            call CalcPlayerConspicuousness
            mov ecx, edi
            call ProcessThisOpponent
            mov eax, dword ptr [esi]
            mov edi, dword ptr [eax + 0x153c]
            and edi, 0xfffffffd
            mov dword ptr [eax + 0x153c], edi
            mov eax, dword ptr [esi]
            mov edx, dword ptr [eax + 0x153c]
            and edx, ebx
            mov dword ptr [eax + 0x153c], edx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x153c]
            and ecx, ebp
            mov dword ptr [eax + 0x153c], ecx
            mov edx, dword ptr [esi]
            xor eax, eax
            mov dword ptr [edx + 0x1560], eax
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x1564], eax
            mov eax, dword ptr [esi + 0xa8]
            and ah, 0xf7
            mov dword ptr [esi + 0xa8], eax
    L004aa357:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNumber_of_cops_before_faffage]
            inc eax
            add esi, 0x1a4
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004aa2ca
    L004aa374:
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [gNext_grudge_reduction]
            cmp eax, ecx
            jbe L004aa3e8
            add eax, 0x1388
            xor ebx, ebx
            mov dword ptr [gNext_grudge_reduction], eax
            mov eax, dword ptr [gProgram_state+0x1c20]
            test eax, eax
            jle L004aa3e8
            mov esi, offset gProgram_state+0x1d20
    L004aa39d:
            test byte ptr [esi + 0xb0], 2
            jne L004aa3d8
            mov eax, dword ptr [esi]
            mov edi, dword ptr [gGrudge_reduction_per_period]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [gOpponents]
            shl edx, 6
            lea edx, [edx + eax + 0x1b8]
            mov al, byte ptr [edx]
            mov ecx, eax
            and ecx, 0xff
            cmp edi, ecx
            jge L004aa3d4
            mov ecx, edi
    L004aa3d4:
            sub al, cl
            mov byte ptr [edx], al
    L004aa3d8:
            mov eax, dword ptr [gProgram_state+0x1c20]
            inc ebx
            add esi, 0x1a4
            cmp ebx, eax
            jl L004aa39d
    L004aa3e8:
            call RebuildActiveCarList
            mov dword ptr [gFirst_frame], 0
    L004aa3f7:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x50
            ret
            nop
    }
}
