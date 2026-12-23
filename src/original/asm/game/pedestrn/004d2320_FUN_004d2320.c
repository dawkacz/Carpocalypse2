/* Original assembly of FUN_004d2320. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d2320
void C2_NAKED C2_HOOK_FASTCALL FUN_004d2320(tPhysics_object* pObject1, tPhysics_object* pObject2, void* pCollision_data, float pImpact, br_vector3* pPosition) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [gPed_676914]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            mov ebx, ecx
            push edi
            cmp eax, ebp
            mov edi, edx
            mov dword ptr [esp + 0x10], ebx
            jne L004d291e
            mov eax, dword ptr [ebx + 0x23c]
            mov esi, dword ptr [eax + 0xe4]
            mov ecx, esi
            call PedProcessContact
            cmp edi, ebp
            je L004d2376
            cmp dword ptr [edi + 0x23c], ebp
            je L004d2376
            cmp byte ptr [edi + 0x238], 0x20
            jne L004d2376
            fld dword ptr [edi + 4]
            fcomp dword ptr [gMass_mutant_tail_ball]
            fnstsw ax
            test ah, 0x40
            jne L004d2386
    L004d2376:
            fld dword ptr [ebx + 0x6c]
            fcomp qword ptr [gPed_mutant_tail_speed_threshold]
            fnstsw ax
            test ah, 1
            je L004d2394
    L004d2386:
            fld dword ptr [esp + 0x20]
            fmul dword ptr [gPed_mutant_tail_impact_multiplier]
            fstp dword ptr [esp + 0x20]
    L004d2394:
            cmp dword ptr [gExploding_pedestrians], ebp
            je L004d23b3
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x28]
            mov cl, byte ptr [eax + 0x29]
            mov eax, ecx
            imul eax, dword ptr [gPed_severing_damage]
            jmp L004d23d8
    L004d23b3:
            cmp edi, ebp
            jne L004d23bf
            fld qword ptr [gPed_impact_base]
            jmp L004d23c5
    L004d23bf:
            fld qword ptr [gPed_kill_min_height]
    L004d23c5:
            fld dword ptr [esp + 0x20]
            fmul dword ptr [gPed_damage_per_force]
            fmul st(0), st(1)
            call _ftol
            fstp st(0)
    L004d23d8:
            cmp eax, ebp
            je L004d291e
            push edi
            push 0x5e
            push -1
            mov edx, eax
            mov ecx, esi
            call SetPedFall
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004d24c5
            cmp edi, ebp
            je L004d24c5
            cmp dword ptr [edi + 0x23c], ebp
            je L004d24c5
            cmp byte ptr [edi + 0x238], 1
            jne L004d24c5
            mov eax, dword ptr [gProgram_state+0xb4]
            cmp eax, edi
            jne L004d24c5
            mov ecx, dword ptr [esi + 0xc]
            cmp ecx, ebp
            je L004d24c5
            test byte ptr [ecx + 0x2e], 4
            jne L004d24c5
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gPedProximity_parallel_epsilon]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004d24c5
            mov dl, byte ptr [ecx + 0x21]
            inc dl
            mov byte ptr [ecx + 0x21], dl
            mov ecx, dword ptr [esi + 0xc]
            cmp byte ptr [ecx + 0x21], 0x50
            jb L004d24c5
            cmp ecx, ebp
            je L004d24c5
            cmp dword ptr [ecx + 0xc0], 0x75bc2c
            jne L004d24c5
            mov ax, word ptr [ecx + 0x2e]
            test al, 4
            jne L004d24c5
            or al, 4
            mov word ptr [ecx + 0x2e], ax
            mov edx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [edx*4 + gPed_points]
            call EarnCredits
            mov ecx, 4
            call DoFancyHeadup
    L004d24c5:
            fld dword ptr [esp + 0x20]
            fcomp qword ptr [gPed_impact_minimum]
            mov ebx, dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            jne L004d2598
            cmp edi, ebp
            je L004d24e8
            or byte ptr [esi + 8], 4
            jmp L004d251f
    L004d24e8:
            cmp ebx, ebp
            je L004d251f
            fld dword ptr [ebx + 0x38]
            fcomp qword ptr [gPed_smear_direction_minimum]
            mov dword ptr [esp + 0x1c], 1
            fnstsw ax
            test ah, 1
            jne L004d2508
            mov dword ptr [esp + 0x1c], ebp
    L004d2508:
            fild dword ptr [esp + 0x1c]
            fabs
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            jne L004d251f
            or byte ptr [esi + 8], 2
    L004d251f:
            mov ax, word ptr [esi + 8]
            test al, 4
            je L004d2598
            test al, 2
            je L004d2598
            test al, 8
            jne L004d2598
            push 5
            call GetTotalTime
            mov edx, 0x60
            mov ecx, esi
            push eax
            push 1
            push ebp
            push -1
            call SetPedMove
            or byte ptr [esi + 8], 8
            mov eax, dword ptr [gPed_recent_points]
            cmp eax, ebp
            je L004d2598
            cmp dword ptr [gPed_recent_ped], esi
            jne L004d2598
            mov al, byte ptr [esi + 4]
            test al, al
            jg L004d2598
            call GetTotalTime
            sub eax, dword ptr [esi + 0x30]
            cmp eax, 0x2ee
            jae L004d2598
            mov ecx, 1
            call DoFancyHeadup
            mov ecx, 0x1e
            call PratcamEvent
            mov ecx, dword ptr [gPed_recent_points]
            call EarnCredits
            mov dword ptr [gPed_recent_points], ebp
    L004d2598:
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 0x258]
            cmp eax, ebp
            je L004d25bd
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            jne L004d291e
    L004d25bd:
            cmp dword ptr [gGoreLevel], ebp
            jle L004d291e
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            movsx eax, byte ptr [eax + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov edx, dword ptr [ecx + eax*8 + 4]
            fld dword ptr [edx + 4]
            fdivr qword ptr [gPed_fall_speed_mass_scale]
            fld dword ptr [gGiblet_scrape_start]
            call _ftol
            mov ebp, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x10]
            fld st(0)
            fmulp st(1), st(0)
            fmul dword ptr [esp + 0x20]
            push eax
            push ebp
            push ecx
            mov ecx, esi
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edi
            call DoGiblets
            test edi, edi
            jne L004d291e
            mov eax, dword ptr [ebx]
            test eax, eax
            je L004d262c
            mov ecx, dword ptr [eax + 0x40]
            test ecx, ecx
            je L004d262c
            cmp byte ptr [ecx + 0x2c], 0x12
            je L004d291e
    L004d262c:
            mov cl, byte ptr [esi + 4]
            test cl, cl
            jg L004d291e
            test eax, eax
            je L004d265d
            mov edx, dword ptr [eax + 4]
            test edx, edx
            je L004d265d
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L004d265d
            cmp byte ptr [edx + 5], 0x7c
            je L004d291e
    L004d265d:
            mov ecx, dword ptr [esi + 0xc]
            test ecx, ecx
            jne L004d267b
            push offset gMatchFloat_0065e670
            call dr_dprintf
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L004d267b:
            mov eax, dword ptr [ecx + 0xc4]
            test al, 2
            jne L004d27d1
            or al, 2
            mov edx, ebp
            mov dword ptr [ecx + 0xc4], eax
            mov byte ptr [ecx + 0xca], 1
            mov esi, dword ptr [edx]
            lea eax, [ecx + 0xe4]
            mov dword ptr [ecx + 0xe4], esi
            mov esi, dword ptr [edx + 4]
            mov dword ptr [eax + 4], esi
            mov edx, dword ptr [edx + 8]
            mov dword ptr [eax + 8], edx
            lea edx, [ebx + 0x34]
            mov esi, edx
            lea eax, [ecx + 0xf0]
            mov edi, dword ptr [esi]
            mov dword ptr [eax], edi
            mov edi, dword ptr [esi + 4]
            mov dword ptr [eax + 4], edi
            mov esi, dword ptr [esi + 8]
            mov dword ptr [eax + 8], esi
            mov esi, dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fld dword ptr [esi + 0x68]
            fld st(2)
            fmulp st(3), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(3), st(0)
            fld st(0)
            fmul st(0), st(1)
            faddp st(3), st(0)
            fxch st(2)
            fsqrt
            fxch st(2)
            fstp st(0)
            fstp st(0)
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004d2728
            fdivr qword ptr [gPed_kill_min_height]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fld dword ptr [esi + 0x68]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            jmp L004d273c
    L004d2728:
            fstp st(0)
            fld dword ptr [gFLOAT_0058a9d8]
            fld dword ptr [gConst_replay_rate_zero]
            fld dword ptr [gConst_replay_rate_zero]
    L004d273c:
            fld dword ptr [ebx + 0x3c]
            fld dword ptr [ebx + 0x38]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x114]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [ebx + 0x3c]
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [ecx + 0x114]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x118]
            fld dword ptr [ebx + 0x38]
            _emit 0xd9
        _emit 0x02
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(5)
            fld dword ptr [ecx + 0x118]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp st(5)
            fld st(4)
            fstp dword ptr [ecx + 0x11c]
            fld dword ptr [ebp + 4]
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fld dword ptr [ebp + 8]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fstp dword ptr [ecx + 0x124]
            fstp dword ptr [ecx + 0x128]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L004d27d1:
            fld dword ptr [ebx + 0x34]
            fld dword ptr [ebx + 0x38]
            fld dword ptr [ecx + 0xf0]
            fld dword ptr [ecx + 0xf4]
            fld dword ptr [ebx + 0x3c]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0xf8]
            faddp st(1), st(0)
            fcomp dword ptr [gPed_smear_normal_minimum]
            fnstsw ax
            test ah, 0x41
            jne L004d291e
            fld dword ptr [ecx + 0xf0]
            fld dword ptr [ecx + 0xf4]
            fld dword ptr [ecx + 0xe4]
            fld dword ptr [ecx + 0xe8]
            fld dword ptr [ecx + 0xf8]
            fxch st(2)
            fmulp st(4), st(0)
            mov dl, byte ptr [ecx + 0xca]
            mov eax, edx
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            and eax, 0xff
            mov dword ptr [esp + 0x20], eax
            fmul dword ptr [ecx + 0xec]
            fild dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ecx + 0xf0]
            fld dword ptr [ecx + 0xf8]
            fxch st(2)
            fdivp st(3), st(0)
            fld dword ptr [ebp + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fld dword ptr [ecx + 0xf4]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fmul dword ptr [ebp + 4]
            faddp st(1), st(0)
            fsubp st(1), st(0)
            fabs
            fcomp dword ptr [gPed_smear_position_tolerance]
            fnstsw ax
            test ah, 1
            je L004d291e
            fld dword ptr [ecx + 0x114]
            fld dword ptr [ecx + 0x11c]
            fld dword ptr [ebp + 8]
            fld dword ptr [ecx + 0x118]
            fxch st(3)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebp + 4]
            fld dword ptr [ecx + 0x124]
            fxch st(1)
            faddp st(2), st(0)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004d28d0
            fst dword ptr [ecx + 0x124]
    L004d28d0:
            fcom dword ptr [ecx + 0x128]
            fnstsw ax
            test ah, 1
            je L004d28e5
            fstp dword ptr [ecx + 0x128]
            jmp L004d28e7
    L004d28e5:
            fstp st(0)
    L004d28e7:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fadd dword ptr [ecx + 0xe4]
            fld dword ptr [ecx + 0xe8]
            fld dword ptr [ecx + 0xec]
            fxch st(2)
            fstp dword ptr [ecx + 0xe4]
            inc dl
            fadd dword ptr [ebp + 4]
            fstp dword ptr [ecx + 0xe8]
            fadd dword ptr [ebp + 8]
            mov byte ptr [ecx + 0xca], dl
            fstp dword ptr [ecx + 0xec]
    L004d291e:
            pop edi
            pop esi
            pop ebp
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
    }
}
