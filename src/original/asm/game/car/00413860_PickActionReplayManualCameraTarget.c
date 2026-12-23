/* Original assembly of PickActionReplayManualCameraTarget. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00413860
void C2_NAKED C2_HOOK_FASTCALL PickActionReplayManualCameraTarget(int pCursor_x, int pCursor_y, float pArg3) {
    __asm {
            mov eax, dword ptr [gCamera]
            sub esp, 0x5c
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [eax + 0x5c]
            push edi
            mov edi, dword ptr [gAction_replay_camera_mode]
            cmp edi, 3
            jne L00413cb4
            mov ebx, dword ptr [esp + 0x70]
            xor edi, edi
            cmp ebx, edi
            jne L00413cb4
            fld dword ptr [eax + 0x44]
            fld dword ptr [esi + 0xc]
            fchs
            fmulp st(1), st(0)
            mov ebx, 0xf0
            sub ebx, edx
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x48]
            fld dword ptr [esi + 0xc]
            fchs
            fmulp st(1), st(0)
            mov dword ptr [esp + 0x70], ebx
            fild dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x4c]
            fld dword ptr [esi + 0xc]
            fchs
            fmulp st(1), st(0)
            fxch st(1)
            fmul qword ptr [gManualCameraPickScreenScale]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov dx, word ptr [esi + 6]
            shr dx, 1
            and edx, 0xffff
            mov dword ptr [esp + 0x70], edx
            fild dword ptr [esp + 0x70]
            fmul qword ptr [gBrAngleToRadiansScale]
            fld dword ptr [eax + 0x38]
            fld st(1)
            fptan
            fxch st(1)
            fmul dword ptr [esi + 0xc]
            fxch st(1)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(3)
            fstp st(0)
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fstp st(2)
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x40]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x2c]
            add ecx, 0xfffffec0
            fstp dword ptr [esp + 0x2c]
            mov dx, word ptr [esi + 6]
            shr dx, 1
            and edx, 0xffff
            fstp st(0)
            mov dword ptr [esp + 0x70], edx
            lea edx, [esp + 0x18]
            fld dword ptr [esi + 0xc]
            fild dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x70], ecx
            lea ecx, [esp + 0x20]
            push edx
            lea edx, [esp + 0x74]
            fmul qword ptr [gBrAngleToRadiansScale]
            push ecx
            lea esi, [esp + 0x5c]
            push edx
            mov edx, dword ptr [gTrack_actor]
            fld st(0)
            fptan
            push esi
            push edx
            lea ecx, [eax + 0x50]
            lea edx, [esp + 0x38]
            fild dword ptr [esp + 0x84]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(3)
            fmul qword ptr [gManualCameraPickScreenScale]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x84]
            fxch st(1)
            fmulp st(1), st(0)
            fxch st(3)
            fstp st(0)
            fxch st(2)
            fstp st(1)
            fxch st(1)
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 0x30]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [eax + 0x34]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            call ActorFindFace
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00413a1d
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
    L00413a1d:
            mov ecx, dword ptr [gCamera]
            mov dword ptr [esp + 0x10], edi
            fld dword ptr [esp + 0x24]
            fadd dword ptr [ecx + 0x50]
            fld dword ptr [gFLOAT_00589440]
            fxch st(1)
            lea eax, [ecx + 0x50]
            mov dword ptr [esp + 0x14], eax
            fstp dword ptr [gAction_replay_manual_camera_target_position]
            fld dword ptr [ecx + 0x54]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [gAction_replay_manual_camera_target_position+0x4]
            fld dword ptr [ecx + 0x58]
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            mov dword ptr [gAction_replay_manual_camera_target_type], 1
            fstp dword ptr [gAction_replay_manual_camera_target_position+0x8]
    L00413a6d:
            test edi, edi
            jne L00413a78
            mov ebp, 1
            jmp L00413a81
    L00413a78:
            mov ecx, edi
            call GetCarCount
            mov ebp, eax
    L00413a81:
            xor ebx, ebx
            test ebp, ebp
            jle L00413b64
    L00413a8b:
            test edi, edi
            jne L00413a96
            mov esi, offset gProgram_state+0xac
            jmp L00413aa1
    L00413a96:
            mov edx, ebx
            mov ecx, edi
            call GetCarSpec
            mov esi, eax
    L00413aa1:
            mov eax, dword ptr [esi + 0x10]
            mov edx, dword ptr [esp + 0x14]
            add eax, 0x2c
            lea ecx, [esp + 0x30]
            push eax
            call DrMatrix34ApplyLPInverse
            mov ecx, dword ptr [esi + 0x10]
            lea edx, [esp + 0x24]
            add ecx, 0x2c
            lea eax, [esp + 0x3c]
            push ecx
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x3c]
            add esp, 0xc
            lea ecx, [esp + 0x70]
            lea edx, [esp + 0x60]
            push ecx
            push edx
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x3c]
            lea edx, [esp + 0x50]
            lea ecx, [esp + 0x38]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x58]
            mov eax, dword ptr [esi + 8]
            add eax, 0x3c
            push eax
            call LineBoxColl
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00413b5b
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x70]
            fld dword ptr [gFLOAT_00589440]
            fxch st(3)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x10], esi
    L00413b5b:
            inc ebx
            cmp ebx, ebp
            jl L00413a8b
    L00413b64:
            inc edi
            cmp edi, 5
            jl L00413a6d
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            mov dword ptr [gAction_replay_manual_camera_target_car], eax
            je L00413b85
            mov dword ptr [gAction_replay_manual_camera_target_type], 2
    L00413b85:
            mov ecx, dword ptr [gCamera]
            mov ebp, dword ptr [gPedestrian_array]
            add ecx, 0x50
            xor eax, eax
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [gPed_count]
            test ecx, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], eax
            jle L00413c98
    L00413bb0:
            test byte ptr [ebp + 8], 1
            je L00413c7a
            mov esi, dword ptr [ebp]
            mov ecx, esi
            call GetCharacterActorPtr
            mov edx, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esi]
            mov ebx, eax
            lea ecx, [esp + 0x30]
            lea edi, [ebx + 0x2c]
            push edi
            call DrMatrix34ApplyLPInverse
            lea edx, [esp + 0x24]
            lea eax, [esp + 0x48]
            push edi
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esp + 0x3c]
            add esp, 0xc
            lea ecx, [esp + 0x70]
            lea edx, [esp + 0x60]
            add esi, 0x34
            push ecx
            push edx
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esp + 0x3c]
            push esi
            lea edx, [esp + 0x48]
            lea ecx, [esp + 0x3c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x5c]
            fadd dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x50]
            call LineBoxColl
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00413c7a
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x70]
            fld dword ptr [gFLOAT_00589440]
            fxch st(3)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x18], ebx
    L00413c7a:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gPed_count]
            inc eax
            add ebp, 0x54
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L00413bb0
            mov eax, dword ptr [esp + 0x14]
    L00413c98:
            test eax, eax
            mov dword ptr [gAction_replay_manual_camera_target_pedestrian], eax
            je L00413cb4
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [gAction_replay_manual_camera_target_type], 3
            mov dword ptr [gAction_replay_manual_camera_target_character_actor], eax
    L00413cb4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x5c
            ret 4
            nop
            nop
    }
}
