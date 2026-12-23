/* Original assembly of CheckCheckpoints. structur.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005034b0
void C2_NAKED C2_HOOK_FASTCALL CheckCheckpoints(void) {
    __asm {
            mov ecx, dword ptr [gNet_mode]
            sub esp, 0xf0
            cmp ecx, 3
            push ebx
            push ebp
            push esi
            push edi
            je L005039a2
            cmp ecx, 2
            jne L005034e9
            mov eax, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [eax + 0x74]
            cmp eax, 5
            je L005034e9
            cmp eax, 3
            je L005034e9
            cmp eax, 4
            jne L005039a2
    L005034e9:
            xor esi, esi
            test ecx, ecx
            mov dword ptr [esp + 0x1c], esi
            jl L005039a2
    L005034f7:
            test esi, esi
            jne L00503505
            mov dword ptr [esp + 0x18], 1
            jmp L00503510
    L00503505:
            mov ecx, esi
            call GetCarCount
            mov dword ptr [esp + 0x18], eax
    L00503510:
            mov eax, dword ptr [esp + 0x18]
            xor ebx, ebx
            test eax, eax
            mov dword ptr [esp + 0x28], ebx
            jle L00503990
    L00503522:
            test esi, esi
            jne L00503530
            mov dword ptr [esp + 0x10], 0x75bc2c
            jmp L0050353d
    L00503530:
            mov edx, ebx
            mov ecx, esi
            call GetCarSpec
            mov dword ptr [esp + 0x10], eax
    L0050353d:
            mov eax, dword ptr [esp + 0x10]
            xor ebp, ebp
            lea ecx, [eax + 0x40]
            mov edx, dword ptr [eax + 0x40]
            mov dword ptr [esp + 0x30], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x34], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x38], ecx
            mov edx, dword ptr [eax + 0x10]
            fld dword ptr [edx + 0x50]
            fsub dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x3c]
            mov ecx, dword ptr [eax + 0x10]
            fld dword ptr [ecx + 0x54]
            fsub dword ptr [esp + 0x34]
            mov ecx, dword ptr [gCurrent_race+0x8]
            test ecx, ecx
            fstp dword ptr [esp + 0x40]
            mov edx, dword ptr [eax + 0x10]
            fld dword ptr [edx + 0x58]
            fsub dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x44]
            jle L0050396b
            mov esi, offset gCurrent_race+0x228
            mov dword ptr [esp + 0x14], esi
    L0050359c:
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x20], 0
            test eax, eax
            jle L00503947
            add esi, 4
            lea ebx, [esi + 0xc0]
    L005035b7:
            mov eax, esi
            lea edi, [esi + 0x18]
            mov dword ptr [esp + 0x98], 0
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0x9c], ecx
            lea ecx, [esi + 0xc]
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0xa0], edx
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0xa8], edx
            mov dword ptr [esp + 0xa4], eax
            mov eax, dword ptr [ecx + 4]
            mov edx, edi
            mov dword ptr [esp + 0xac], eax
            mov ecx, dword ptr [ecx + 8]
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0xb0], ecx
            mov dword ptr [esp + 0xb4], eax
            mov eax, ebx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [esp + 0xb8], ecx
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esp + 0xcc], ecx
            mov dword ptr [esp + 0xbc], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0xd0], edx
            lea ecx, [esp + 0xf4]
            mov eax, dword ptr [eax + 8]
            lea edx, [esp + 0x24]
            mov dword ptr [esp + 0xd4], eax
            push ecx
            lea eax, [esp + 0xd0]
            push edx
            lea ecx, [esp + 0x44]
            push eax
            push ecx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0xa8]
            call CheckSingleFace
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchData_0058b16c]
            fnstsw ax
            test ah, 1
            jne L00503692
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchFloat_0058b170]
            fnstsw ax
            test ah, 0x41
            jne L00503762
    L00503692:
            mov edx, esi
            mov dword ptr [esp + 0x48], 0
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x4c], eax
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x58], eax
            mov dword ptr [esp + 0x50], ecx
            mov ecx, dword ptr [edi + 4]
            mov edx, dword ptr [edx + 8]
            lea eax, [esi + 0x24]
            mov dword ptr [esp + 0x54], edx
            mov edx, dword ptr [edi + 8]
            mov dword ptr [esp + 0x5c], ecx
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0x60], edx
            mov dword ptr [esp + 0x64], ecx
            mov edx, dword ptr [eax + 4]
            mov ecx, ebx
            mov dword ptr [esp + 0x68], edx
            mov eax, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            mov dword ptr [esp + 0x6c], eax
            mov dword ptr [esp + 0x7c], edx
            mov eax, dword ptr [ecx + 4]
            lea edx, [esp + 0xe8]
            mov dword ptr [esp + 0x80], eax
            lea eax, [esp + 0x2c]
            mov ecx, dword ptr [ecx + 8]
            push edx
            mov dword ptr [esp + 0x88], ecx
            lea ecx, [esp + 0x80]
            push eax
            lea edx, [esp + 0x44]
            push ecx
            push edx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0x58]
            call CheckSingleFace
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchData_0058b16c]
            fnstsw ax
            test ah, 1
            jne L00503740
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchFloat_0058b170]
            fnstsw ax
            test ah, 0x41
            jne L00503762
    L00503740:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x20]
            inc eax
            add ebx, 0xc
            mov edx, dword ptr [ecx]
            add esi, 0x30
            cmp eax, edx
            mov dword ptr [esp + 0x20], eax
            jge L00503947
            jmp L005035b7
    L00503762:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0050386b
            mov ecx, dword ptr [esp + 0x10]
            call NetPlayerFromCar
            mov edx, dword ptr [gCurrent_net_game]
            mov esi, eax
            mov eax, dword ptr [edx + 0x74]
            cmp eax, 3
            jne L005037b9
            mov eax, 1
            mov ecx, ebp
            shl eax, cl
            mov ecx, dword ptr [esi + 0x64]
            test ecx, eax
            je L00503852
            not eax
            and ecx, eax
            push 0
            push 0
            mov dword ptr [esi + 0x64], ecx
            mov ecx, dword ptr [esi + 0x24]
            push 0
            push ebp
            xor edx, edx
            call SendGameplay
            jmp L00503947
    L005037b9:
            mov ecx, dword ptr [esi + 0x64]
            cmp eax, 5
            mov eax, ecx
            cdq
            jne L0050382e
            idiv dword ptr [gCurrent_race+0x8]
            cmp edx, ebp
            jne L00503852
            inc ecx
            push 0
            push 0
            mov dword ptr [esi + 0x64], ecx
            mov ecx, dword ptr [esi + 0x24]
            push 0
            push ebp
            xor edx, edx
            call SendGameplay
            call GetTotalTime
            mov dword ptr [gLast_checkpoint_time], eax
            mov eax, dword ptr [gCurrent_net_game]
            mov ecx, dword ptr [eax + 0x60]
            mov eax, dword ptr [esi + 0x64]
            imul ecx, dword ptr [gCurrent_race+0x8]
            cmp eax, ecx
            jl L00503947
            sub esi, offset gNet_players
            mov eax, 0x4d4873ed
            imul esi
            sar edx, 6
            mov eax, edx
            mov ecx, edx
            shr eax, 0x1f
            add ecx, eax
            call DeclareWinner
            jmp L00503947
    L0050382e:
            idiv dword ptr [gCurrent_race+0x8]
            cmp edx, ebp
            jne L00503852
            inc ecx
            push 0
            push 0
            mov dword ptr [esi + 0x64], ecx
            mov ecx, dword ptr [esi + 0x24]
            push 0
            push ebp
            xor edx, edx
            call SendGameplay
            jmp L00503947
    L00503852:
            mov ecx, dword ptr [esi + 0x24]
            push 0
            push 0
            push 0
            push ebp
            mov edx, 1
            call SendGameplay
            jmp L00503947
    L0050386b:
            mov eax, dword ptr [gCheckpoint]
            lea esi, [ebp + 2]
            lea ecx, [esi - 1]
            cmp ecx, eax
            jne L00503884
            call IncrementCheckpoint
            jmp L00503947
    L00503884:
            mov eax, dword ptr [gRace_finished]
            test eax, eax
            jne L00503947
            mov edx, dword ptr [gCurrent_race+0x98]
            mov eax, dword ptr [edx + 0x210]
            test eax, eax
            je L005038aa
            cmp eax, 3
            jne L00503947
    L005038aa:
            cmp dword ptr [gLast_wrong_checkpoint], ebp
            jne L005038cc
            call GetTotalTime
            sub eax, dword ptr [gLast_checkpoint_time]
            cmp eax, 0x4e20
            ja L005038de
            cmp dword ptr [gLast_wrong_checkpoint], ebp
            je L00503947
    L005038cc:
            call GetTotalTime
            sub eax, dword ptr [gLast_checkpoint_time]
            cmp eax, 0x7d0
            jbe L00503947
    L005038de:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            jne L00503909
            cmp esi, dword ptr [gCurrent_race+0x8]
            jle L005038ff
            mov eax, dword ptr [gLap]
            dec eax
            neg eax
            sbb eax, eax
            and eax, 2
            dec eax
            jmp L00503901
    L005038ff:
            mov eax, esi
    L00503901:
            cmp eax, dword ptr [gCheckpoint]
            je L00503947
    L00503909:
            mov ecx, 0x2b
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
            mov ecx, dword ptr [gPedestrians_outlet]
            mov edx, 0x1f4d
            call DRS3StartSound
            call GetTotalTime
            mov dword ptr [gLast_checkpoint_time], eax
            mov dword ptr [gLast_wrong_checkpoint], ebp
    L00503947:
            mov esi, dword ptr [esp + 0x14]
            mov eax, dword ptr [gCurrent_race+0x8]
            inc ebp
            add esi, 0x114
            cmp ebp, eax
            mov dword ptr [esp + 0x14], esi
            jl L0050359c
            mov ebx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x10]
    L0050396b:
            mov esi, dword ptr [eax + 0x10]
            lea edi, [eax + 0x1c]
            mov eax, dword ptr [esp + 0x18]
            add esi, 0x2c
            mov ecx, 0xc
            inc ebx
            rep movsd
            mov esi, dword ptr [esp + 0x1c]
            cmp ebx, eax
            mov dword ptr [esp + 0x28], ebx
            jl L00503522
    L00503990:
            mov eax, dword ptr [gNet_mode]
            inc esi
            cmp esi, eax
            mov dword ptr [esp + 0x1c], esi
            jle L005034f7
    L005039a2:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xf0
            ret
            nop
            nop
            nop
    }
}
