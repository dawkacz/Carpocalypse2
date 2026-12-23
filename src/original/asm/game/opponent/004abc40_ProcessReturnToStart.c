/* Original assembly of ProcessReturnToStart. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004abc40
void C2_NAKED C2_HOOK_FASTCALL ProcessReturnToStart(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    __asm {
            sub esp, 0x10
            mov eax, edx
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            sub eax, ebx
            push edi
            mov esi, ecx
            je L004abef6
            dec eax
            jne L004abf4d
            test byte ptr [esi + 0xb0], 0x20
            je L004abda4
            mov ecx, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [ecx + 0x80]
            and al, bl
            cmp eax, 0x300
            jne L004abda4
            mov eax, dword ptr [gProgram_state+0xbc]
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [esi + 0x1c]
            fxch st(1)
            fsub dword ptr [esi + 0x20]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esi + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcomp dword ptr [gIn_view_distance]
            fnstsw ax
            test ah, 0x41
            jne L004abda4
            mov ecx, dword ptr [ecx + 0x10]
            mov edx, dword ptr [esi + 0x1c]
            mov dword ptr [ecx + 0x50], edx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0x20]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ecx + 0x54], edx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0x24]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ecx + 0x58], edx
            mov eax, dword ptr [esi + 8]
            lea edx, [esi + 0x28]
            mov ecx, dword ptr [eax + 0x10]
            call PointActorAlongThisBloodyVector
            mov edi, dword ptr [esi + 0xb0]
            mov ecx, esi
            and edi, 0xfffffff7
            push ebx
            mov dword ptr [esi + 0xb0], edi
            call RematerialiseOpponent
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [eax + 0x12b8], ebx
            mov dword ptr [eax + 0x12c0], ebx
            mov dword ptr [eax + 0x1254], ebx
            mov dword ptr [eax + 0x135c], ebx
            mov dword ptr [eax + 0x1340], ebx
            mov dword ptr [ecx + 0x74], ebx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], ebx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x7c], ebx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x68], ebx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x6c], ebx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x70], ebx
            mov eax, dword ptr [esi + 0xb0]
            test al, 8
            je L004abd8c
            and al, 0xf7
            xor edx, edx
            mov dword ptr [esi + 0xb0], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x10]
            mov byte ptr [ecx + 0x20], 1
            mov ecx, esi
            call PipeSingleOppoRenderage
            mov dword ptr [gActive_car_list_rebuild_required], 1
    L004abd8c:
            call RebuildActiveCarList
            push 8
            push esi
            call NewObjective
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004abda4:
            cmp byte ptr [esi + 0x1a2], bl
            jne L004abed9
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x10]
            fld dword ptr [eax + 0x50]
            fld dword ptr [esi + 0x20]
            fld dword ptr [eax + 0x58]
            fxch st(2)
            fsubr dword ptr [esi + 0x1c]
            fxch st(2)
            fsubr dword ptr [esi + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcomp dword ptr [DAT_0058a4ec]
            fnstsw ax
            test ah, 1
            je L004abe1d
            mov byte ptr [esi + 0x1a2], 1
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            fstp dword ptr [ecx + 0x12c0]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004abe1d:
            mov ax, word ptr [esi + 0xe8]
            cmp ax, 0x4e20
            jle L004abe73
            movsx ebp, ax
            mov eax, dword ptr [esi + 0x7c]
            sub ebp, 0x4e20
            cmp eax, ebp
            jle L004abe6a
            mov edi, 0xc
            sub edi, ebp
            cmp edi, ebx
            jle L004abe67
            lea ecx, [esi + 0x82]
            lea eax, [esi + ebp*4 + 0x80]
    L004abe52:
            mov dx, word ptr [eax]
            add eax, 4
            mov word ptr [ecx - 2], dx
            mov dl, byte ptr [eax - 2]
            mov byte ptr [ecx], dl
            add ecx, 4
            dec edi
            jne L004abe52
    L004abe67:
            sub dword ptr [esi + 0x7c], ebp
    L004abe6a:
            mov word ptr [esi + 0xe8], 0x4e20
    L004abe73:
            cmp dword ptr [esi + 0x7c], 0xa
            jg L004abe80
            mov ecx, esi
            call CalcReturnToStartPointRoute
    L004abe80:
            push ebx
            push ebx
            push ebx
            mov edx, 1
            mov ecx, esi
            call ProcessFollowPath
            cmp eax, 2
            je L004abea2
            cmp eax, 1
            jne L004abf4d
            cmp eax, 2
            jne L004abebd
    L004abea2:
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065ae40
            call DoNotDprintf_opponent
            add esp, 8
            mov dword ptr [esi + 0x7c], ebx
            jmp L004abf3a
    L004abebd:
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065ae00
            call DoNotDprintf_opponent
            add esp, 8
            mov dword ptr [esi + 0x7c], ebx
            jmp L004abf3a
    L004abed9:
            mov esi, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 8]
            fld dword ptr [edx + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            fstp dword ptr [esi + 0x12c0]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004abef6:
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065adcc
            call DoNotDprintf_opponent
            add esp, 8
            lea ecx, [esp + 0x10]
            lea edx, [esi + 0x194]
            lea eax, [esp + 0x14]
            push ecx
            push edx
            push eax
            lea edx, [esi + 0x1c]
            xor ecx, ecx
            mov byte ptr [esi + 0x1a2], bl
            call FindNearestGeneralSection
            mov word ptr [esi + 0x1a0], ax
            mov dword ptr [esi + 0x198], ebx
    L004abf3a:
            mov ecx, esi
            call CalcReturnToStartPointRoute
            xor edx, edx
            mov ecx, esi
            push ebx
            push ebx
            push ebx
            call ProcessFollowPath
    L004abf4d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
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
    }
}
