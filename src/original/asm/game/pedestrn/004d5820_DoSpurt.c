/* Original assembly of DoSpurt. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d5820
void C2_NAKED C2_HOOK_FASTCALL DoSpurt(br_matrix34* pTransform, br_vector3* pPosition, br_vector3* pDirection, br_vector3* pRandom_direction) {
    __asm {
            sub esp, 0x28
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            call GetTotalTime
            mov ebx, eax
            lea eax, [esp + 0x14]
            push esi
            push edi
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x48]
            add esp, 0xc
            lea edx, [esp + 0x2c]
            push esi
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esp + 0x4c]
            add esp, 0xc
            fld dword ptr [eax]
            fmul qword ptr [gPed_spurt_seed_scale]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 4]
            fmul qword ptr [gPed_spurt_seed_scale]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 8]
            fmul qword ptr [gPed_spurt_seed_scale]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x14]
            call _ftol
            fld dword ptr [esp + 0x18]
            mov ebp, eax
            call _ftol
            fld dword ptr [esp + 0x1c]
            xor ebp, eax
            call _ftol
            xor ebp, eax
            mov eax, dword ptr [gPed_spurt_id]
            xor ebp, ebx
            mov dword ptr [esp + 0x3c], eax
            call rand
            push ebp
            mov dword ptr [esp + 0x14], eax
            call srand
            mov eax, dword ptr [gPed_spurty_lumps_count]
            add esp, 4
            xor edi, edi
            test eax, eax
            jle L004d592f
    L004d58c7:
            mov edx, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [gPed_spurt_model]
            push 1
            call FindShrapnelFragment
            mov esi, eax
            test esi, esi
            je L004d592f
            push 0
            push 0
            lea ecx, [esp + 0x1c]
            push 0
            lea edx, [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esi]
            push edx
            push 0
            mov edx, offset gPed_spurt_initial_position
            call PositionFragment
            lea eax, [esp + 0x2c]
            lea edx, [esp + 0x20]
            fstp dword ptr [esp + 0x40]
            mov ecx, dword ptr [esp + 0x40]
            push 0
            push 0
            push eax
            push ebx
            push offset gPed_spurt_min_max_time
            push ecx
            push edx
            mov edx, offset gPed_spurt_initial_speed
            mov ecx, esi
            call InitFragmentSpeed
            mov eax, dword ptr [gPed_spurty_lumps_count]
            inc edi
            cmp edi, eax
            jl L004d58c7
    L004d592f:
            mov eax, dword ptr [esp + 0x10]
            push eax
            call srand
            add esp, 4
            lea ecx, [esp + 0x2c]
            lea edx, [esp + 0x20]
            lea eax, [esp + 0x14]
            push ecx
            mov ecx, dword ptr [gPed_spurt_id]
            push edx
            push eax
            push ebp
            mov edx, ebx
            call PipeSingleBloodSpurt
            mov eax, dword ptr [gPed_spurt_id]
            pop edi
            dec eax
            pop esi
            pop ebp
            mov dword ptr [gPed_spurt_id], eax
            pop ebx
            add esp, 0x28
            ret 8
            nop
            nop
    }
}
