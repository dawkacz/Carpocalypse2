/* Original assembly of DoGiblets. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ccff0
void C2_NAKED C2_HOOK_FASTCALL DoGiblets(tPedestrian* pPed, tPhysics_object* pObject, tPhysics_object* pOptional_speed_object, float pForce, br_vector3* pInitial_velocity, int pStarting_size) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [gGoreLevel]
            push ebx
            push esi
            mov esi, edx
            test eax, eax
            mov dword ptr [esp + 8], esi
            mov ebx, ecx
            jle L004cd14d
            push edi
            push ebp
            call GetTotalTime
            fld dword ptr [esp + 0x28]
            fcomp qword ptr [gPed_kill_relative_speed_ratio]
            mov ebp, eax
            fnstsw ax
            test ah, 0x41
            jne L004cd03e
            mov ecx, dword ptr [ebx]
            add esi, 0x14
            push esi
            mov eax, dword ptr [ecx]
            add eax, 0x34
            push eax
            call GetCharacterActorPtr
            mov edx, eax
            mov ecx, offset gPed_large_blood_cloud
            jmp L004cd092
    L004cd03e:
            fld dword ptr [esp + 0x28]
            fcomp qword ptr [gPed_medium_blood_cloud_force_threshold]
            fnstsw ax
            test ah, 0x41
            jne L004cd069
            mov ecx, dword ptr [ebx]
            add esi, 0x14
            push esi
            mov edx, dword ptr [ecx]
            add edx, 0x34
            push edx
            call GetCharacterActorPtr
            mov edx, eax
            mov ecx, offset gPed_medium_blood_cloud
            jmp L004cd092
    L004cd069:
            fld dword ptr [esp + 0x28]
            fcomp qword ptr [gPed_small_blood_cloud_force_threshold]
            fnstsw ax
            test ah, 0x41
            jne L004cd097
            mov ecx, dword ptr [ebx]
            add esi, 0x14
            push esi
            mov eax, dword ptr [ecx]
            add eax, 0x34
            push eax
            call GetCharacterActorPtr
            mov edx, eax
            mov ecx, offset gPed_explosion_small_blood_cloud
    L004cd092:
            call Explode
    L004cd097:
            mov edi, dword ptr [esp + 0x2c]
            fld dword ptr [edi + 8]
            call _ftol
            fld dword ptr [edi + 4]
            mov esi, eax
            call _ftol
            mov ecx, dword ptr [esp + 0x24]
            xor esi, eax
            fld dword ptr [edi]
            xor esi, ebp
            xor esi, ecx
            xor esi, ebx
            call _ftol
            xor esi, eax
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            jne L004cd0ce
            mov eax, dword ptr [esp + 0x10]
    L004cd0ce:
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fmul qword ptr [gPed_spurt_seed_scale]
            fxch st(1)
            fmul qword ptr [gPed_spurt_seed_scale]
            fxch st(2)
            fmul qword ptr [gPed_spurt_seed_scale]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x28]
            lea ecx, [esp + 0x14]
            add ebx, 0x1c
            push ecx
            mov ecx, dword ptr [gPed_giblet_owner_id]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            push edi
            push ebx
            fstp dword ptr [esp + 0x28]
            push edx
            push eax
            push esi
            mov edx, ebp
            call DoGibShower
            lea ecx, [esp + 0x14]
            mov edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x28]
            push ecx
            mov ecx, dword ptr [gPed_giblet_owner_id]
            push edi
            push ebx
            push edx
            push eax
            push esi
            mov edx, ebp
            call PipeSingleGibShower
            mov eax, dword ptr [gPed_giblet_owner_id]
            dec eax
            pop ebp
            mov dword ptr [gPed_giblet_owner_id], eax
            pop edi
    L004cd14d:
            pop esi
            pop ebx
            add esp, 0x10
            ret 0x10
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
