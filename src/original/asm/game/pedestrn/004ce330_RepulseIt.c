/* Original assembly of RepulseIt. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ce330
void C2_NAKED C2_HOOK_FASTCALL RepulseIt(tPedestrian* pPed, tCar_spec* pCar, float pDist_sq, tU32 pNow, void* pData) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov ebx, edx
            push 0
            push 0x5b
            mov eax, dword ptr [edi + 0xc]
            push 0x5b
            mov edx, 0xc8
            mov ecx, 0x4b
            mov dword ptr [eax + 0xc0], ebx
            call IRandomBetween
            mov edx, eax
            mov ecx, edi
            call SetPedFall
            mov eax, dword ptr [edi]
            test byte ptr [eax + 0x14], 4
            jne L004ce375
            push 5
            push eax
            call SetCharacterPhysicsLevelAR
            add esp, 8
    L004ce375:
            fld dword ptr [edi + 0x20]
            fld dword ptr [edi + 0x1c]
            fsub dword ptr [ebx + 0x4c]
            fxch st(1)
            fsub dword ptr [ebx + 0x50]
            fld dword ptr [edi + 0x24]
            fsub dword ptr [ebx + 0x54]
            mov ebp, dword ptr [esp + 0x28]
            mov ecx, dword ptr [edi]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ebp + 0xc]
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [edx + 0x28]
            movsx edx, byte ptr [ecx + 5]
            mov eax, dword ptr [eax + 0x38]
            mov esi, dword ptr [eax + edx*8 + 4]
            fxch st(1)
            fdiv dword ptr [ebp + 0xc]
            fmul qword ptr [gPed_fall_speed_mass_scale]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fdiv dword ptr [esi + 4]
            fld dword ptr [esp + 0x28]
            fcom dword ptr [gPed_direction_length_epsilon]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 0x41
            jne L004ce407
            fdivr qword ptr [gPed_kill_min_height]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x18]
            fstp st(0)
            jmp L004ce423
    L004ce407:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058a9d8]
            fld dword ptr [gConst_replay_rate_zero]
            mov dword ptr [esp + 0x18], 0
    L004ce423:
            fld st(0)
            fabs
            fcomp qword ptr [gPed_repulse_y_epsilon]
            fnstsw ax
            test ah, 1
            je L004ce439
            fstp st(0)
            fld dword ptr [ebp + 8]
    L004ce439:
            fld dword ptr [esp + 0x28]
            fmul dword ptr [ebp]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            mov al, byte ptr [ecx + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            test al, 1
            fstp st(0)
            jne L004ce470
            call GetRootObject
            mov esi, eax
    L004ce470:
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [esi + 0x68]
            fxch st(1)
            fadd dword ptr [esi + 0x6c]
            fxch st(2)
            fadd dword ptr [esi + 0x70]
            fxch st(1)
            fstp dword ptr [esi + 0x68]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x70]
            fld dword ptr [ebp + 4]
            fmul dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            mov ebp, dword ptr [esp + 0x28]
            push ebp
            call FRandomPosNeg
            fstp dword ptr [esp + 0x10]
            push ebp
            call FRandomPosNeg
            fstp dword ptr [esp + 0x14]
            push ebp
            call FRandomPosNeg
            mov byte ptr [esi + 0xec], 0
            lea eax, [edi + 0x1c]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [esi + 0x74]
            fxch st(2)
            fadd dword ptr [esi + 0x78]
            fxch st(1)
            fadd dword ptr [esi + 0x7c]
            fxch st(2)
            fstp dword ptr [esi + 0x74]
            mov ebp, dword ptr [esp + 0x24]
            push 0x3d4ccccd
            fstp dword ptr [esi + 0x78]
            push 0x3cf5c28f
            push eax
            fstp dword ptr [esi + 0x7c]
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            lea eax, [ebx + 0x4c]
            add ecx, 0x28
            push eax
            mov dword ptr [esp + 0x38], ecx
            push 0
            mov eax, dword ptr [esp + 0x3c]
            mov edx, ebx
            mov ecx, ebp
            mov dword ptr [esi + 0x49c], eax
            call AddRepulseLink
            mov ecx, dword ptr [edi + 0xc]
            test ebx, ebx
            mov dword ptr [ecx + 0x8c], ebp
            je L004ce547
            cmp dword ptr [ebx + 0xc], 8
            jne L004ce547
            mov edx, dword ptr [ebx + 8]
            mov ecx, edi
            mov edx, dword ptr [edx]
            call PipeSinglePedIncident
    L004ce547:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0xc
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
    }
}
