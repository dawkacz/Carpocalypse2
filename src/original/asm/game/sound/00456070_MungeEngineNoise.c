/* Original assembly of MungeEngineNoise. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00456070
void C2_NAKED C2_HOOK_FASTCALL MungeEngineNoise(void) {
    __asm {
            mov eax, dword ptr [gSound_available]
            sub esp, 0x14
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            je L0045651d
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L0045651d
            fld dword ptr [gCamera_to_world]
            fld dword ptr [gCamera_to_world+0x4]
            fld dword ptr [gCamera_to_world+0x8]
            fld dword ptr [gCamera_to_world+0x24]
            fld dword ptr [gCamera_to_world+0x28]
            fld dword ptr [gCamera_to_world+0x2c]
            fxch st(5)
            fmul dword ptr [gMatchFloat_00589e90]
            mov eax, dword ptr [gCamera_to_world+0x24]
            mov ecx, dword ptr [gCamera_to_world+0x28]
            mov edx, dword ptr [gCamera_to_world+0x2c]
            mov dword ptr [gCamera_position], eax
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [gCamera_position+0x4], ecx
            fstp dword ptr [gCamera_left]
            fxch st(3)
            fmul dword ptr [gMatchFloat_00589e90]
            fxch st(1)
            fsub dword ptr [gOld_camera_position]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589e90]
            fxch st(3)
            fsub dword ptr [gOld_camera_position+0x4]
            fxch st(4)
            fsub dword ptr [gOld_camera_position+0x8]
            fxch st(1)
            fstp dword ptr [gCamera_left+0x4]
            fxch st(2)
            fstp dword ptr [gCamera_left+0x8]
            test eax, eax
            fxch st(2)
            fxch st(1)
            mov dword ptr [gCamera_position+0x8], edx
            je L0045616c
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x20], 0
            fild qword ptr [esp + 0x1c]
            fmul qword ptr [gMatchDouble_00589e98]
            fld st(1)
            fxch st(4)
            fdiv st(0), st(1)
            fxch st(3)
            fdiv st(0), st(1)
            fxch st(4)
            fdiv st(0), st(1)
            fxch st(3)
            fstp dword ptr [gCamera_velocity]
            fxch st(3)
            fstp dword ptr [gCamera_velocity+0x4]
            fxch st(1)
            fstp dword ptr [gCamera_velocity+0x8]
            fstp st(0)
            fstp st(0)
            jmp L00456190
    L0045616c:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [gCamera_velocity], 0
            mov dword ptr [gCamera_velocity+0x4], 0
            mov dword ptr [gCamera_velocity+0x8], 0
    L00456190:
            mov eax, dword ptr [gCamera_to_world+0x24]
            mov ecx, dword ptr [gCamera_to_world+0x28]
            mov edx, dword ptr [gCamera_to_world+0x2c]
            mov dword ptr [gOld_camera_position], eax
            mov eax, dword ptr [gPed_676914]
            mov dword ptr [gOld_camera_position+0x4], ecx
            test eax, eax
            mov dword ptr [gOld_camera_position+0x8], edx
            je L004561d6
            call ARGetReplayRate
            fabs
            fcomp qword ptr [gDOUBLE_00589ea8]
            fnstsw ax
            test ah, 0x41
            je L004561d6
            call ARGetReplayRate
            fstp st(0)
    L004561d6:
            mov ebp, 3
    L004561db:
            test ebp, ebp
            jne L004561e9
            mov dword ptr [esp + 0x14], 1
            jmp L004561f4
    L004561e9:
            mov ecx, ebp
            call GetCarCount
            mov dword ptr [esp + 0x14], eax
    L004561f4:
            mov eax, dword ptr [esp + 0x14]
            xor esi, esi
            test eax, eax
            mov dword ptr [esp + 0x18], esi
            jle L004563ee
    L00456206:
            test ebp, ebp
            jne L00456211
            mov edi, offset gProgram_state+0xac
            jmp L0045621c
    L00456211:
            mov edx, esi
            mov ecx, ebp
            call GetCarSpec
            mov edi, eax
    L0045621c:
            test edi, edi
            je L00456226
            cmp dword ptr [edi + 0xc], 8
            je L00456238
    L00456226:
            cmp dword ptr [gSound_detail_level], 3
            jge L00456238
            cmp ebp, 3
            jne L004563dd
    L00456238:
            mov eax, dword ptr [edi + 8]
            cmp ebp, 3
            mov ecx, dword ptr [eax + 0x68]
            mov dword ptr [edi + 0x13cc], ecx
            mov edx, dword ptr [eax + 0x6c]
            mov dword ptr [edi + 0x13d0], edx
            mov ecx, dword ptr [eax + 0x70]
            mov dword ptr [edi + 0x13d4], ecx
            jne L00456274
            fld dword ptr [gMatchFloat_00589eb0]
            mov esi, dword ptr [gPed_676914]
            mov dword ptr [esp + 0x10], 0x47800000
            jmp L00456363
    L00456274:
            mov eax, dword ptr [eax + 0x258]
            test eax, eax
            je L00456286
            mov ebx, dword ptr [eax + 0xa8]
            jmp L00456288
    L00456286:
            xor ebx, ebx
    L00456288:
            fld dword ptr [edi + 0x1340]
            fmul qword ptr [gMatchDouble_00589eb8]
            mov esi, dword ptr [gPed_676914]
            test esi, esi
            fsubr qword ptr [gMatchDouble_00589ec0]
            fstp dword ptr [esp + 0x10]
            je L004562ca
            call ARGetReplayRate
            fabs
            fmul dword ptr [esp + 0x10]
            call _ftol
            mov esi, dword ptr [gPed_676914]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
    L004562ca:
            cmp ebx, 1
            jne L004562db
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589ec8]
            jmp L004562ea
    L004562db:
            cmp ebx, 2
            jne L004562ee
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589ed0]
    L004562ea:
            fstp dword ptr [esp + 0x10]
    L004562ee:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_00589ed8]
            fnstsw ax
            test ah, 1
            je L00456307
            mov dword ptr [esp + 0x10], 0x45800000
    L00456307:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_00589edc]
            fnstsw ax
            test ah, 0x41
            jne L00456320
            mov dword ptr [esp + 0x10], 0x48000000
    L00456320:
            fld dword ptr [edi + 0x1340]
            fmul qword ptr [gMatchDouble_00589ee0]
            cmp ebx, 1
            fsubr qword ptr [gMatchDouble_00589ee8]
            jne L0045633f
            fmul qword ptr [gMatchDouble_00589ef0]
            jmp L0045634e
    L0045633f:
            cmp ebx, 2
            jne L00456348
            fadd st(0), st(0)
            jmp L0045634e
    L00456348:
            fmul qword ptr [gMatchDouble_00589f00]
    L0045634e:
            fcom dword ptr [gMatchFloat_00589eb0]
            fnstsw ax
            test ah, 1
            jne L00456363
            fstp st(0)
            fld dword ptr [gMatchFloat_00589eb0]
    L00456363:
            fld dword ptr [edi + 0x4d4]
            fcomp qword ptr [gDOUBLE_00589ea8]
            fnstsw ax
            test ah, 0x41
            jne L00456392
            fld dword ptr [edi + 0x4d4]
            fsub dword ptr [gMatchFloat_00589f08]
            fmul dword ptr [gMatchFloat_00589f0c]
            fsubr qword ptr [gDOUBLE_00589ea8]
            fxch st(1)
            fmulp st(1), st(0)
    L00456392:
            fld dword ptr [esp + 0x10]
            push 0x10000
            call _ftol
            push eax
            call _ftol
            neg esi
            sbb esi, esi
            mov edx, dword ptr [edi + 0x1370]
            and esi, 0x32
            push eax
            add esi, 0xfa
            push 0
            mov dword ptr [esp + 0x2c], esi
            push 0
            fild dword ptr [esp + 0x30]
            push ecx
            mov ecx, dword ptr [gEngine_outlet]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            or edx, 0xffffffff
            call S3UpdateSoundSource
            mov esi, dword ptr [esp + 0x18]
    L004563dd:
            mov eax, dword ptr [esp + 0x14]
            inc esi
            cmp esi, eax
            mov dword ptr [esp + 0x18], esi
            jl L00456206
    L004563ee:
            dec ebp
            jns L004561db
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L0045651d
            mov eax, dword ptr [gServicing_sound]
            test eax, eax
            jne L0045651d
            mov dword ptr [gServicing_sound], 1
            call PDGetTotalTime
            mov dword ptr [gLast_sound_service], eax
            mov eax, dword ptr [gCDA_started_playing]
            test eax, eax
            je L004564e5
            call PDGetTotalTime
            mov esi, eax
            mov eax, dword ptr [gNext_track_finished_check]
            cmp esi, eax
            jbe L004564e5
            call S3IsCDAPlaying
            test eax, eax
            jne L004564e5
            mov eax, dword ptr [gNext_track_finished_check]
            push eax
            push esi
            push 0x595da4
            call dr_dprintf
            mov eax, dword ptr [gCD_fully_installed]
            add esp, 0xc
            test eax, eax
            je L0045649a
            mov eax, dword ptr [gMusic_available]
            test eax, eax
            je L0045649a
            mov ecx, dword ptr [gINT_00684568]
            test ecx, ecx
            je L0045649a
            call S3StopSound
            mov dword ptr [gINT_00684554], 0
            mov dword ptr [gINT_00684568], 0
    L0045649a:
            mov eax, dword ptr [gINT_00595c44]
            test eax, eax
            je L004564af
            cmp dword ptr [gProgram_state+0x70], 0x80
            jl L004564e5
    L004564af:
            call S3IsCDAPlaying
            test eax, eax
            jne L004564e5
            call PDGetTotalTime
            add eax, 0x2710
            push eax
            push 0x595d08
            mov dword ptr [gNext_track_finished_check], eax
            call dr_dprintf
            mov ecx, dword ptr [gINT_00595c20]
            add esp, 8
            call DRS3StartCDA
            mov dword ptr [gINT_00684568], eax
    L004564e5:
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L00456513
            mov eax, dword ptr [gProgram_state+0x4c]
            test eax, eax
            je L00456507
            mov eax, dword ptr [gProgram_state+0x50]
            test eax, eax
            jl L00456507
            mov ecx, 1
            jmp L00456509
    L00456507:
            xor ecx, ecx
    L00456509:
            mov edx, 1
            call S3Service
    L00456513:
            mov dword ptr [gServicing_sound], 0
    L0045651d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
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
