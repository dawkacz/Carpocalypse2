/* Original assembly of SetPedFall. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cd640
int C2_NAKED C2_HOOK_FASTCALL SetPedFall(tPedestrian* pPed, int pSpeed, int pMove1, int pMove2, tPhysics_object* pCollision_info) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x10], edx
            mov eax, dword ptr [esi]
            xor ebp, ebp
            mov ecx, dword ptr [eax]
            movsx edx, byte ptr [eax + 5]
            mov edi, dword ptr [ecx + 0x28]
            mov eax, dword ptr [edi + 0x38]
            mov ecx, dword ptr [eax + edx*8 + 4]
            fld dword ptr [ecx + 4]
            fdivr qword ptr [gPed_fall_speed_mass_scale]
            fld st(0)
            fmul st(0), st(1)
            fimul dword ptr [esp + 0x10]
            call _ftol
            mov ebx, eax
            mov al, byte ptr [edi + 0x4c]
            test al, al
            fstp st(0)
            mov dword ptr [esp + 0x10], ebx
            je L004cd6a6
            mov eax, dword ptr [gPed_dismemberfest]
            test eax, eax
            jne L004cd698
            mov eax, dword ptr [gExploding_pedestrians]
            test eax, eax
            je L004cd6a6
    L004cd698:
            cmp ebx, 0x64
            jge L004cd6a6
            mov ebx, 0x64
            mov dword ptr [esp + 0x10], ebx
    L004cd6a6:
            fild dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x24]
            test edi, edi
            fstp dword ptr [esp + 0x10]
            je L004cd74e
            mov eax, dword ptr [gImmortal_peds]
            test eax, eax
            jne L004cd74e
            cmp dword ptr [gGoreLevel], 2
            jl L004cd74e
    L004cd6d0:
            mov ecx, dword ptr [gPed_dismemberfest]
            test ecx, ecx
            je L004cd6e4
            mov dword ptr [esp + 0x14], 5
            jmp L004cd6ee
    L004cd6e4:
            mov edx, dword ptr [gPed_severing_damage]
            mov dword ptr [esp + 0x14], edx
    L004cd6ee:
            fild dword ptr [esp + 0x14]
            fsubr dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            jne L004cd74e
            cmp ebp, 5
            jge L004cd74e
            mov eax, dword ptr [gExploding_pedestrians]
            test eax, eax
            jne L004cd728
            test ecx, ecx
            jne L004cd728
            mov ecx, dword ptr [gPed_severing_chance]
            call PercentageChance
            test eax, eax
            je L004cd6d0
    L004cd728:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, 1
            mov al, byte ptr [edx + 0x29]
            mov edx, eax
            dec edx
            call IRandomBetween
            mov edx, eax
            mov ecx, esi
            call FUN_004cd9e0
            add ebp, eax
            jmp L004cd6d0
    L004cd74e:
            cmp ebp, 4
            jle L004cd75a
            mov eax, dword ptr [esi + 0xc]
            or byte ptr [eax + 0x2e], 2
    L004cd75a:
            mov al, byte ptr [esi + 4]
            test al, al
            jg L004cd788
            cmp ebx, 2
            jle L004cd862
            push edi
            push 0
            mov edx, 5
            mov ecx, esi
            call MakePedNoise
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L004cd788:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [ecx + 0x28]
            mov cl, byte ptr [edx + 0x4c]
            test cl, cl
            je L004cd7a3
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004cd7a3
            mov byte ptr [esi + 4], 0
            xor ebx, ebx
    L004cd7a3:
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [ecx + 0x28]
            movsx ecx, byte ptr [edx + 0x4d]
            mov edx, dword ptr [ecx*4 + gPow2_array]
            mov ecx, dword ptr [eax + 0xc]
            test edx, ecx
            je L004cd7c0
            mov byte ptr [esi + 4], 0
            jmp L004cd7ce
    L004cd7c0:
            cmp ebx, 0x64
            jl L004cd7cb
            mov byte ptr [esi + 4], 0
            jmp L004cd7ce
    L004cd7cb:
            sub byte ptr [esi + 4], bl
    L004cd7ce:
            mov eax, dword ptr [gImmortal_peds]
            test eax, eax
            je L004cd7e2
            mov al, byte ptr [esi + 4]
            test al, al
            jg L004cd7e9
            mov byte ptr [esi + 4], 1
    L004cd7e2:
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004cd827
    L004cd7e9:
            mov edi, dword ptr [esp + 0x1c]
            test edi, edi
            jl L004cd808
            push 5
            call GetTotalTime
            mov edx, edi
            mov ecx, esi
            push eax
            push 1
            push 0
            push -1
            call SetPedMove
    L004cd808:
            mov eax, dword ptr [esp + 0x24]
            mov edx, 4
            push eax
            push 0
            mov ecx, esi
            call MakePedNoise
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L004cd827:
            mov edi, dword ptr [esp + 0x20]
            test edi, edi
            jl L004cd846
            push 5
            call GetTotalTime
            mov edx, edi
            mov ecx, esi
            push eax
            push 1
            push 0
            push -1
            call SetPedMove
    L004cd846:
            mov edi, dword ptr [esp + 0x24]
            mov edx, 1
            push edi
            push 0
            mov ecx, esi
            call MakePedNoise
            mov edx, edi
            mov ecx, esi
            call KillPedestrian
    L004cd862:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 8
            ret 0xc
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
