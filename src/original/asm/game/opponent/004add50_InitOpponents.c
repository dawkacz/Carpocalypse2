/* Original assembly of InitOpponents. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004add50
void C2_NAKED C2_HOOK_FASTCALL InitOpponents(tRace_info* pRace_info) {
    __asm {
            sub esp, 0x24
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov edx, dword ptr [gProgram_state+0x1bb4]
            push ebx
            add eax, 0x2710
            push ebp
            push esi
            mov ebx, ecx
            mov dword ptr [gNext_grudge_reduction], eax
            push edi
            mov edi, dword ptr [gProgram_state+0x20]
            mov eax, 1
            mov ecx, 3
            mov dword ptr [gFirst_frame], eax
            mov dword ptr [gNum_viewable_cars], eax
            sub ecx, edi
            lea eax, [esp + 0x1c]
            xor edi, edi
            push edx
            push eax
            mov dword ptr [esp + 0x1c], ebx
            mov dword ptr [gGrudge_reduction_per_period], ecx
            mov dword ptr [gAcknowledged_start], edi
            mov dword ptr [gStart_jumped], edi
            mov dword ptr [gViewable_car_list], 0x75bc2c
            call BrActorToBounds
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gOppo_pursuit_minimum_velocity_ratio]
            add esp, 8
            mov dword ptr [gAcme_frame_count], edi
            mov dword ptr [gProgram_state+0x14a0], edi
            mov dword ptr [gProgram_state+0x15ec], edi
            mov word ptr [gProgram_state+0x1608], 0xffff
            fstp dword ptr [gMinimum_yness_before_knackerisation]
            fld qword ptr [gMatchDouble_0058a570]
            fcos
            fstp dword ptr [gHead_on_cos_value]
            fild dword ptr [gCurrent_race]
            fidiv dword ptr [gNumber_of_races]
            fsubr qword ptr [DAT_0058a4a0]
            fmul qword ptr [gMatchDouble_0058a578]
            fsubr qword ptr [gMatchDouble_0058a580]
            fmul qword ptr [gMatchDouble_0058a588]
            call _ftol
            lea ecx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0x20]
            lea edx, [eax + eax*4]
            shl edx, 1
            sub edx, ecx
            mov dword ptr [esp + 0x10], edx
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gOpponent_nastyness_frigger]
            fsubr dword ptr [gMatchFloat_0058a590]
            call _ftol
            fld dword ptr [gCamera_yon]
            fsub dword ptr [gMatchFloat_0058a594]
            fld dword ptr [gMatchFloat_0058a598]
            mov dword ptr [gBig_bang], eax
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004ade72
            fstp st(0)
            mov dword ptr [gIn_view_distance], 0x42340000
            jmp L004ade78
    L004ade72:
            fstp dword ptr [gIn_view_distance]
    L004ade78:
            cmp dword ptr [gNet_mode], edi
            je L004ade84
            xor ecx, ecx
            jmp L004ade8b
    L004ade84:
            mov ecx, dword ptr [ebx + 0x90]
            dec ecx
    L004ade8b:
            xor ebp, ebp
            cmp ecx, edi
            mov dword ptr [gProgram_state+0x1c20], ecx
            jle L004ae0dc
            mov eax, dword ptr [esp + 0x14]
            add ebx, 0xce4
            add eax, 0xcf0
            mov esi, offset gProgram_state+0x1d7c
            mov dword ptr [esp + 0x10], eax
    L004adeb3:
            call PossibleService
            cmp dword ptr [ebx], edi
            jge L004adeca
            mov ecx, dword ptr [esp + 0x10]
            add ecx, 0x10
            add ebx, 0x10
            mov dword ptr [esp + 0x10], ecx
    L004adeca:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [ebp + 0x200]
            mov eax, dword ptr [ecx]
            xor ecx, ecx
            mov dword ptr [esi - 0x54], eax
            mov word ptr [eax + 0x80], dx
            mov eax, dword ptr [esi - 0x54]
            mov cx, word ptr [eax + 0x80]
            add eax, 0xec
            push ecx
            push eax
            push offset gMatchFloat_0065b650
            call DoNotDprintf_opponent
            mov edx, dword ptr [ebx]
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [gMinTimeOpponentRepair]
            mov dword ptr [esi - 0x5c], edx
            mov edx, dword ptr [gMaxTimeOpponentRepair]
            add esp, 0xc
            mov dword ptr [esi + 0x10], eax
            mov dword ptr [esi - 0xc], edi
            call IRandomBetween
            lea eax, [eax + eax*2]
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            shl ecx, 5
            mov dword ptr [esi - 8], ecx
            mov dword ptr [esi - 4], edx
            mov ecx, dword ptr [esi - 0x54]
            mov eax, dword ptr [esi - 8]
            add ecx, 0xec
            push eax
            push ecx
            push 0x65b590
            call DoNotDprintf_opponent
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add esp, 0xc
            mov dword ptr [esi + 0x14], eax
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0xc], edi
            mov edx, 0x384
            xor ecx, ecx
            mov dword ptr [esi], edi
            call IRandomBetween
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            lea edx, [eax + ecx + 0x7d0]
            add ecx, 0x1f4
            mov dword ptr [esi + 4], edx
            mov dword ptr [esi - 0x10], ecx
            mov eax, dword ptr [esi + 0x54]
            and al, 0xc9
            or al, 8
            mov dword ptr [esi + 0x54], eax
            mov word ptr [esi + 0x1c], 0xffff
            mov ecx, dword ptr [esi - 0x54]
            mov dword ptr [ecx + 0x1560], edi
            mov edx, dword ptr [esi - 0x54]
            mov dword ptr [edx + 0x1564], edi
            mov eax, dword ptr [esi - 0x54]
            mov dword ptr [eax + 0x1544], edi
            mov ecx, dword ptr [esi - 0x54]
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [ecx + 0x1548], edx
            mov eax, dword ptr [esi - 0x54]
            mov ecx, 1
            mov edx, dword ptr [eax + 0x153c]
            or edx, ecx
            mov dword ptr [eax + 0x153c], edx
            mov eax, dword ptr [esi - 0x54]
            mov dword ptr [eax + 0x13f4], edi
            mov dword ptr [esi + 0x20], edi
            mov eax, dword ptr [esi + 0x54]
            or eax, ecx
            mov dword ptr [esi + 0x54], eax
            mov dword ptr [esi - 0x58], edi
            mov edx, dword ptr [esi + 0x54]
            and dh, 0xf8
            mov dword ptr [esi + 0x54], edx
            mov ecx, dword ptr [gCurrent_race+0x98]
            mov dword ptr [esi + 0x58], edi
            mov eax, dword ptr [esi - 0x5c]
            fld dword ptr [ecx + 0x180]
            mov ecx, dword ptr [gOpponents]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            shl edx, 6
            mov eax, dword ptr [edx + ecx + 0x19c]
            dec eax
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_0058a5a0]
            fild dword ptr [gProgram_state+0x20]
            fmul qword ptr [gCop_nastiness_skill_adjustment]
            faddp st(1), st(0)
            fsubp st(1), st(0)
            fmul qword ptr [gCop_nastiness_divisor]
            fmul dword ptr [gOpponent_nastyness_frigger]
            fstp dword ptr [esi - 0x50]
            mov dword ptr [esi - 0x28], edi
            mov dword ptr [esi - 0x24], edi
            mov dword ptr [esi - 0x20], edi
            mov eax, dword ptr [esi - 0x5c]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            shl edx, 6
            mov byte ptr [edx + ecx + 0x1b8], 0xa
            mov eax, dword ptr [gNum_viewable_cars]
            mov ecx, dword ptr [esi - 0x54]
            mov dword ptr [eax*4 + gViewable_car_list], ecx
            inc eax
            mov edx, ecx
            mov dword ptr [gNum_viewable_cars], eax
            mov dword ptr [edx + 0x12b8], edi
            mov eax, dword ptr [esi - 0x54]
            mov dword ptr [eax + 0x12c0], edi
            mov ecx, dword ptr [esi - 0x54]
            mov dword ptr [ecx + 0x1254], edi
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [esi]
            lea eax, [edx + 0xfffffff]
            cmp ecx, eax
            jbe L004ae0b7
            mov eax, ecx
    L004ae0b7:
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esi], eax
            mov ecx, dword ptr [gProgram_state+0x1c20]
            inc ebp
            add esi, 0x1a4
            add edx, 0x10
            add ebx, 0x10
            cmp ebp, ecx
            mov dword ptr [esp + 0x10], edx
            jl L004adeb3
    L004ae0dc:
            mov ebx, dword ptr [gChallenger_index__opponent]
            cmp ebx, edi
            jl L004ae1b1
            xor eax, eax
            cmp ecx, edi
            jle L004ae108
            mov edx, offset gProgram_state+0x1d20
    L004ae0f5:
            cmp dword ptr [edx], ebx
            je L004ae367
            inc eax
            add edx, 0x1a4
            cmp eax, ecx
            jl L004ae0f5
    L004ae108:
            xor ebx, ebx
    L004ae10a:
            xor eax, eax
            mov ax, word ptr [ebx + 0x80]
            and al, 0
            cmp eax, 0x200
            jne L004ae14a
            xor eax, eax
            mov edx, offset gProgram_state+0x1d28
    L004ae123:
            cmp eax, ecx
            jge L004ae185
            cmp dword ptr [edx], ebx
            je L004ae134
            inc eax
            add edx, 0x1a4
            jmp L004ae123
    L004ae134:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea ecx, [eax + eax*4]
            lea eax, [ecx*4 + gProgram_state+0x1d20]
            jmp L004ae187
    L004ae14a:
            cmp eax, 0x300
            jne L004ae185
            mov edx, dword ptr [gNumber_of_cops_before_faffage]
            xor eax, eax
            mov ecx, offset gProgram_state+0x4e60
    L004ae15e:
            cmp eax, edx
            jge L004ae185
            cmp dword ptr [ecx], ebx
            je L004ae16f
            inc eax
            add ecx, 0x1a4
            jmp L004ae15e
    L004ae16f:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea edx, [eax + eax*4]
            lea eax, [edx*4 + gProgram_state+0x4e58]
            jmp L004ae187
    L004ae185:
            xor eax, eax
    L004ae187:
            cmp eax, edi
            je L004ae194
            or dword ptr [eax + 0xb0], 0x10
            jmp L004ae1a1
    L004ae194:
            push offset gMatchFloat_0065b614
            call DoNotDprintf_opponent
            add esp, 4
    L004ae1a1:
            mov ecx, dword ptr [gProgram_state+0x1c20]
            mov dword ptr [gChallenger_index__opponent], 0xffffffff
    L004ae1b1:
            xor esi, esi
            cmp ecx, edi
            mov dword ptr [esp + 0x10], esi
            jle L004ae1d9
            mov eax, offset gProgram_state+0x1d28
            mov ebx, ecx
    L004ae1c2:
            mov edx, dword ptr [eax]
            cmp dword ptr [edx + 0x1d4], edi
            jne L004ae1cd
            inc esi
    L004ae1cd:
            add eax, 0x1a4
            dec ebx
            jne L004ae1c2
            mov dword ptr [esp + 0x10], esi
    L004ae1d9:
            cmp esi, edi
            je L004ae350
            mov eax, dword ptr [gCurrent_race+0x98]
            fld dword ptr [eax + 0x180]
            fcomp dword ptr [DAT_0058a4ec]
            fnstsw ax
            test ah, 1
            jne L004ae221
            cmp ecx, edi
            jle L004ae350
            mov eax, offset gProgram_state+0x1dd4
    L004ae206:
            mov dword ptr [eax], 3
            mov ecx, dword ptr [gProgram_state+0x1c20]
            inc edi
            add eax, 0x1a4
            cmp edi, ecx
            jl L004ae206
            jmp L004ae350
    L004ae221:
            xor eax, eax
            cmp ecx, edi
            jle L004ae23f
            mov ecx, offset gProgram_state+0x1dd4
    L004ae22c:
            mov dword ptr [ecx], edi
            mov edx, dword ptr [gProgram_state+0x1c20]
            inc eax
            add ecx, 0x1a4
            cmp eax, edx
            jl L004ae22c
    L004ae23f:
            fild dword ptr [esp + 0x10]
            fld st(0)
            fmul qword ptr [gMatchDouble_0058a5b8]
            call _ftol
            fmul qword ptr [gMatchDouble_0058a5c0]
            mov ebp, eax
            mov dword ptr [esp + 0x18], ebp
            call _ftol
            cmp ebp, edi
            mov dword ptr [esp + 0x14], eax
            jle L004ae2dd
            mov ebx, esi
            mov esi, ebp
            mov ebp, 2
    L004ae272:
            lea edx, [ebx - 1]
            xor ecx, ecx
            call IRandomBetween
            mov ecx, eax
            mov edx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [ecx + ecx*4]
            cmp dword ptr [ecx*4 + gProgram_state+0x1dd4], edi
            je L004ae2b9
    L004ae294:
            mov ecx, dword ptr [esp + 0x10]
            inc eax
            cmp eax, ecx
            jl L004ae29f
            xor eax, eax
    L004ae29f:
            cmp eax, edx
            je L004ae2cd
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [ecx + ecx*4]
            cmp dword ptr [ecx*4 + gProgram_state+0x1dd4], edi
            jne L004ae294
    L004ae2b9:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea edx, [eax + eax*4]
            mov dword ptr [edx*4 + gProgram_state+0x1dd4], ebp
    L004ae2cd:
            dec ebx
            dec esi
            jne L004ae272
            mov esi, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x18]
    L004ae2dd:
            cmp eax, edi
            jle L004ae350
            mov ebx, esi
            mov dword ptr [esp + 0x10], eax
    L004ae2e7:
            mov edx, ebx
            xor ecx, ecx
            sub edx, ebp
            dec edx
            call IRandomBetween
            mov ecx, eax
            mov edx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [ecx + ecx*4]
            cmp dword ptr [ecx*4 + gProgram_state+0x1dd4], edi
            je L004ae32c
    L004ae30b:
            inc eax
            cmp eax, esi
            jl L004ae312
            xor eax, eax
    L004ae312:
            cmp eax, edx
            je L004ae344
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [ecx + ecx*4]
            cmp dword ptr [ecx*4 + gProgram_state+0x1dd4], edi
            jne L004ae30b
    L004ae32c:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea edx, [eax + eax*4]
            mov dword ptr [edx*4 + gProgram_state+0x1dd4], 1
    L004ae344:
            mov eax, dword ptr [esp + 0x10]
            dec ebx
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L004ae2e7
    L004ae350:
            mov dword ptr [gActive_car_list_rebuild_required], 1
            call RebuildActiveCarList
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L004ae367:
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea eax, [edx + edx*2]
            lea eax, [eax + eax*4]
            mov ebx, dword ptr [eax*4 + gProgram_state+0x1d28]
            jmp L004ae10a
    }
}
