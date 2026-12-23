/* Original assembly of RepulseOpponents2. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004de1f0
static int C2_NAKED C2_HOOK_FASTCALL RepulseOpponents2(tPowerup* powerup, tCar_spec* car, int pTell_net) {
    __asm {
            sub esp, 0x44
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor ebx, ebx
            mov ebp, edx
            mov dword ptr [esp + 0x28], edi
            mov dword ptr [esp + 0x1c], ebx
            call GetTotalTime
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x18], ebx
    L004de212:
            test ebx, ebx
            jne L004de220
            mov dword ptr [esp + 0x14], 1
            jmp L004de22b
    L004de220:
            mov ecx, ebx
            call GetCarCount
            mov dword ptr [esp + 0x14], eax
    L004de22b:
            mov eax, dword ptr [esp + 0x14]
            xor edx, edx
            test eax, eax
            mov dword ptr [esp + 0x24], edx
            jle L004de465
    L004de23d:
            test ebx, ebx
            jne L004de248
            mov esi, offset gProgram_state+0xac
            jmp L004de251
    L004de248:
            mov ecx, ebx
            call GetCarSpec
            mov esi, eax
    L004de251:
            cmp ebp, esi
            je L004de450
            fld dword ptr [esi + 0x50]
            fld dword ptr [esi + 0x4c]
            fsub dword ptr [ebp + 0x4c]
            fxch st(1)
            fsub dword ptr [ebp + 0x50]
            lea ebx, [esi + 0x4c]
            mov ecx, dword ptr [edi + 0x48]
            fld dword ptr [esi + 0x54]
            fsub dword ptr [ebp + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x20], eax
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [ecx + 0xc]
            fnstsw ax
            test ah, 1
            je L004de44c
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [gNet_mode]
            inc edx
            cmp eax, 3
            mov dword ptr [esp + 0x1c], edx
            je L004de431
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fdiv dword ptr [ecx + 0xc]
            fdiv dword ptr [esi + 0x4c8]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fxch st(1)
            fcomp dword ptr [gFLOAT_0058ac10]
            fnstsw ax
            test ah, 0x41
            jne L004de333
            fld dword ptr [esp + 0x10]
            fdivr qword ptr [gDOUBLE_0058ac18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
            jmp L004de349
    L004de333:
            fld dword ptr [gFLOAT_0058ac20]
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x44], 0
    L004de349:
            fld dword ptr [esp + 0x40]
            fabs
            fcomp qword ptr [gDOUBLE_0058ac80]
            fnstsw ax
            test ah, 1
            je L004de363
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x40], edx
    L004de363:
            fld st(1)
            fmul dword ptr [ecx]
            mov eax, dword ptr [esi + 8]
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [eax + 0x68]
            fstp dword ptr [eax + 0x68]
            fld dword ptr [esp + 0x44]
            mov eax, dword ptr [esi + 8]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [eax + 0x6c]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [eax + 0x6c]
            mov eax, dword ptr [esi + 8]
            fadd dword ptr [eax + 0x70]
            fstp dword ptr [eax + 0x70]
            mov eax, dword ptr [edi + 0x48]
            fld dword ptr [eax + 8]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x10]
            fstp st(0)
            push edi
            call FRandomPosNeg
            fstp dword ptr [esp + 0x48]
            push edi
            call FRandomPosNeg
            fstp dword ptr [esp + 0x4c]
            push edi
            call FRandomPosNeg
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [eax + 0x74]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fstp dword ptr [esp + 0x50]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x50]
            fxch st(1)
            fadd dword ptr [eax + 0x78]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fadd dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [esi + 8]
            mov byte ptr [ecx + 0xec], 0
            mov eax, dword ptr [gPHIL_last_physics_tick]
            mov edx, dword ptr [esi + 8]
            add eax, 0x28
            mov dword ptr [edx + 0x49c], eax
            call PDGetTotalTime
            mov edi, dword ptr [esp + 0x28]
            mov dword ptr [esi + 0x13e4], eax
            mov dword ptr [esi + 0x13ec], ebp
    L004de431:
            mov ecx, dword ptr [esp + 0x2c]
            push 0x3df5c28f
            push 0x3d75c28f
            lea eax, [ebp + 0x4c]
            push ebx
            push eax
            push esi
            mov edx, ebp
            call AddRepulseLink
    L004de44c:
            mov ebx, dword ptr [esp + 0x18]
    L004de450:
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x14]
            inc edx
            cmp edx, eax
            mov dword ptr [esp + 0x24], edx
            jl L004de23d
    L004de465:
            inc ebx
            cmp ebx, 4
            mov dword ptr [esp + 0x18], ebx
            jle L004de212
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004de4c5
            mov eax, dword ptr [esp + 0x58]
            test eax, eax
            je L004de4c5
            xor edx, edx
            mov cl, 0x23
            call NetBuildGuaranteedMessage
            mov edx, dword ptr [gLocal_net_ID]
            mov ecx, eax
            mov eax, 0x2fa0be83
            push 0
            mov dword ptr [ecx + 0x1c], edx
            mov esi, dword ptr [gPowerup_array]
            mov edx, edi
            sub edx, esi
            imul edx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [ecx + 0x20], edx
            mov edx, ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetGuaranteedSendMessageToAllPlayers
    L004de4c5:
            mov esi, dword ptr [esp + 0x1c]
            test esi, esi
            je L004de52a
            test ebp, ebp
            je L004de501
            cmp dword ptr [ebp + 0xc], 8
            jne L004de501
            mov ecx, dword ptr [gXXX_outlet]
            push 0x10000
            push 0x10000
            push 0xff
            push 1
            add ebp, 0x4c
            push offset gZero_v__car
            push ebp
            mov edx, 0x1324
            call DRS3StartSound3D
    L004de501:
            test esi, esi
            je L004de52a
            mov ebx, dword ptr [gPowerup_array]
            mov eax, 0x2fa0be83
            sub edi, ebx
            imul edi
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov eax, edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x44
            ret 4
    L004de52a:
            pop edi
            pop esi
            pop ebp
            or eax, 0xffffffff
            pop ebx
            add esp, 0x44
            ret 4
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
