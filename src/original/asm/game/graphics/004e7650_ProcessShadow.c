/* Original assembly of ProcessShadow. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e7650
void C2_NAKED C2_HOOK_FASTCALL ProcessShadow(tCar_spec* pCar, br_actor* pWorld, tTrack_spec* pTrack_spec, br_actor* pCamera, br_matrix34* pCamera_to_world_transform, br_scalar pDistance_factor) {
    __asm {
            mov eax, 0x2a94
            call _chkstk
            push ebx
            mov ebx, ecx
            push ebp
            xor ebp, ebp
            mov edx, dword ptr [ebx + 0xe0c]
            push esi
            push edi
            mov dword ptr [esp + 0x84], ebx
            mov eax, dword ptr [edx + 0x60]
            lea ecx, [esp + 0x2c]
            mov dword ptr [esp + 0x70], ebp
            mov eax, dword ptr [eax]
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x44]
            mov edx, dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x48]
            mov dword ptr [esp + 0x60], edx
            fld dword ptr [esp + 0x60]
            fxch st(5)
            fst dword ptr [esp + 0x38]
            fxch st(4)
            fst dword ptr [esp + 0x6c]
            fxch st(3)
            fst dword ptr [esp + 0x64]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            fxch st(3)
            fstp dword ptr [gShadow_points]
            mov eax, dword ptr [esp + 0x5c]
            mov edx, dword ptr [esp + 0x38]
            fstp dword ptr [gShadow_points+0x4]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x60]
            fxch st(4)
            fstp dword ptr [gShadow_points+0x14]
            fld dword ptr [esp + 0x64]
            fxch st(5)
            fstp dword ptr [gShadow_points+0x18]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fstp dword ptr [gShadow_points+0x1c]
            fld dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [gShadow_points+0x20]
            fld dword ptr [esp + 0x5c]
            fxch st(4)
            fstp dword ptr [gShadow_points+0x24]
            fld dword ptr [esp + 0x38]
            fxch st(5)
            fstp dword ptr [gShadow_points+0x28]
            fld dword ptr [esp + 0x6c]
            fxch st(2)
            fstp dword ptr [gShadow_points+0x2c]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [gShadow_points+0x30]
            fld dword ptr [esp + 0x60]
            fxch st(3)
            fstp dword ptr [gShadow_points+0x34]
            fld dword ptr [esp + 0x6c]
            fxch st(4)
            fstp dword ptr [gShadow_points+0x38]
            fld dword ptr [esp + 0x1c]
            fxch st(5)
            fstp dword ptr [gShadow_points+0x3c]
            fld dword ptr [esp + 0x60]
            fxch st(2)
            fstp dword ptr [gShadow_points+0x40]
            fld dword ptr [esp + 0x6c]
            fxch st(1)
            mov dword ptr [gShadow_points+0x8], eax
            mov eax, dword ptr [esp + 0x64]
            mov dword ptr [gShadow_points+0xc], edx
            mov dword ptr [gShadow_points+0x10], eax
            fstp dword ptr [gShadow_points+0x44]
            fld dword ptr [esp + 0x5c]
            fxch st(3)
            fstp dword ptr [gShadow_points+0x48]
            fxch st(3)
            fstp dword ptr [gShadow_points+0x4c]
            fxch st(3)
            fstp dword ptr [gShadow_points+0x50]
            fxch st(2)
            fstp dword ptr [gShadow_points+0x54]
            mov dword ptr [gShadow_clip_plane_count], ebp
            fstp dword ptr [gShadow_points+0x58]
            fstp dword ptr [gShadow_points+0x5c]
            mov edx, dword ptr [ebx + 0x10]
            add edx, 0x2c
            push edx
            push offset gShadow_light_ray
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x44]
            fadd dword ptr [esp + 0x6c]
            add esp, 0xc
            mov esi, 6
            fmul dword ptr [gMatchFloat_0058adfc]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x64]
            fadd dword ptr [esp + 0x6c]
            fxch st(1)
            fadd dword ptr [esp + 0x1c]
            fld st(2)
            fcomp dword ptr [gMatchData_0058ae00]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058adfc]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058adfc]
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            fnstsw ax
            fstp dword ptr [esp + 0x58]
            test ah, 1
            jne L004e7858
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e787c
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e785a
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e787c
            jmp L004e785a
    L004e7858:
            fstp st(0)
    L004e785a:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e787c
            lea eax, [esp + 0x50]
            mov edx, ebx
            push eax
            push offset gShadow_points+0x24
            push offset gShadow_points
            lea ecx, [esp + 0x38]
            call MungeClipPlane
    L004e787c:
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gMatchFloat_0058ae04]
            fld st(0)
            fmul dword ptr [esp + 0x30]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e78c6
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e78ee
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e78ca
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e78f0
            jmp L004e78ca
    L004e78c6:
            fstp st(0)
            fstp st(0)
    L004e78ca:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e78f0
            lea ecx, [esp + 0x50]
            mov edx, ebx
            push ecx
            push offset gShadow_points+0x18
            push offset gShadow_points+0xc
            lea ecx, [esp + 0x38]
            call MungeClipPlane
            jmp L004e78f0
    L004e78ee:
            fstp st(0)
    L004e78f0:
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gMatchFloat_0058ae04]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058ae04]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul st(0), st(1)
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e7948
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e7970
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e794c
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e7972
            jmp L004e794c
    L004e7948:
            fstp st(0)
            fstp st(0)
    L004e794c:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e7972
            lea edx, [esp + 0x50]
            lea ecx, [esp + 0x2c]
            push edx
            push offset gShadow_points+0x3c
            push offset gShadow_points+0x48
            mov edx, ebx
            call MungeClipPlane
            jmp L004e7972
    L004e7970:
            fstp st(0)
    L004e7972:
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gMatchFloat_0058ae04]
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x34]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e79c2
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e79e6
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e79c4
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e79e6
            jmp L004e79c4
    L004e79c2:
            fstp st(0)
    L004e79c4:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e79e6
            lea eax, [esp + 0x50]
            mov edx, ebx
            push eax
            push offset gShadow_points+0x30
            push offset gShadow_points+0x54
            lea ecx, [esp + 0x38]
            call MungeClipPlane
    L004e79e6:
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x2c]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e7a2c
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e7a50
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e7a2e
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e7a50
            jmp L004e7a2e
    L004e7a2c:
            fstp st(0)
    L004e7a2e:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e7a50
            lea ecx, [esp + 0x50]
            mov edx, ebx
            push ecx
            push offset gShadow_points
            push offset gShadow_points+0xc
            lea ecx, [esp + 0x38]
            call MungeClipPlane
    L004e7a50:
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [gMatchFloat_0058ae04]
            fld st(0)
            fmul dword ptr [esp + 0x30]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e7aa2
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e7d73
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e7aa6
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e7d75
            jmp L004e7aa6
    L004e7aa2:
            fstp st(0)
            fstp st(0)
    L004e7aa6:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e7d75
            mov edx, dword ptr [ebx + 0x10]
            lea eax, [esp + 0x3c]
            add edx, 0x2c
            push edx
            push offset gShadow_points+0x18
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [ebx + 0x10]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0x74]
            push ecx
            push offset gShadow_points+0x24
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [gShadow_points+0x2c]
            fld dword ptr [gShadow_points+0x28]
            fsub dword ptr [gShadow_points+0x1c]
            fxch st(1)
            fsub dword ptr [gShadow_points+0x20]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gShadow_points+0x24]
            fsub dword ptr [gShadow_points+0x18]
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fld st(3)
            fld dword ptr [esp + 0x30]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fxch st(5)
            fabs
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fcomp qword ptr [gMatchDouble_0058ae08]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            add esp, 0xc
            test ah, 1
            fstp st(0)
            je L004e7ba9
            fld dword ptr [esp + 0x14]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            je L004e7ba9
            fld dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            jne L004e7d75
    L004e7ba9:
            fld dword ptr [gShadow_points+0x1c]
            fld dword ptr [gShadow_points+0x18]
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fld dword ptr [gShadow_points+0x20]
            fsub dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e7c20
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004e7c20:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058ae10]
            fnstsw ax
            test ah, 0x41
            jne L004e7c81
            fdivr qword ptr [gMatchDouble_0058ae18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            jmp L004e7c9b
    L004e7c81:
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L004e7c9b:
            mov eax, dword ptr [ebx + 0x10]
            lea ecx, [esp + 0x20]
            add eax, 0x2c
            lea edx, [esp + 0x10]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x50]
            mov eax, dword ptr [gShadow_clip_plane_count]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub dword ptr [esp + 0x7c]
            fxch st(2)
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            _emit 0xd9
        _emit 0x1a
            mov eax, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            fstp dword ptr [edx + 4]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            fstp dword ptr [edx + 8]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [gShadow_clip_plane_count]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            faddp st(2), st(0)
            mov edx, dword ptr [ecx + 0x5c]
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fchs
            fstp dword ptr [edx + 0xc]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fstp dword ptr [eax*8 + gShadow_clip_planes+0x4]
            inc eax
            fstp st(0)
            mov dword ptr [gShadow_clip_plane_count], eax
            jmp L004e7d75
    L004e7d73:
            fstp st(0)
    L004e7d75:
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gMatchFloat_0058ae04]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058ae04]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul st(0), st(1)
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e7dd5
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e80aa
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e7dd9
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e80ac
            jmp L004e7dd9
    L004e7dd5:
            fstp st(0)
            fstp st(0)
    L004e7dd9:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e80ac
            mov eax, dword ptr [ebx + 0x10]
            lea ecx, [esp + 0x3c]
            add eax, 0x2c
            push eax
            push offset gShadow_points+0x54
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [ebx + 0x10]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [esp + 0x74]
            push edx
            push offset gShadow_points+0x48
            push eax
            call BrMatrix34ApplyP
            fld dword ptr [gShadow_points+0x50]
            fld dword ptr [gShadow_points+0x4c]
            fsub dword ptr [gShadow_points+0x58]
            fxch st(1)
            fsub dword ptr [gShadow_points+0x5c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gShadow_points+0x48]
            fsub dword ptr [gShadow_points+0x54]
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fld st(3)
            fld dword ptr [esp + 0x30]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fxch st(5)
            fabs
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fcomp qword ptr [gMatchDouble_0058ae08]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            add esp, 0xc
            test ah, 1
            fstp st(0)
            je L004e7edc
            fld dword ptr [esp + 0x14]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            je L004e7edc
            fld dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            jne L004e80ac
    L004e7edc:
            fld dword ptr [gShadow_points+0x58]
            fld dword ptr [gShadow_points+0x54]
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fld dword ptr [gShadow_points+0x5c]
            fsub dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e7f53
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004e7f53:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058ae10]
            fnstsw ax
            test ah, 0x41
            jne L004e7fb4
            fdivr qword ptr [gMatchDouble_0058ae18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            jmp L004e7fce
    L004e7fb4:
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L004e7fce:
            mov ecx, dword ptr [ebx + 0x10]
            lea edx, [esp + 0x20]
            add ecx, 0x2c
            lea eax, [esp + 0x10]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x50]
            mov ecx, dword ptr [gShadow_clip_plane_count]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub dword ptr [esp + 0x7c]
            fxch st(2)
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            mov eax, dword ptr [edx + 0x5c]
            _emit 0xd9
        _emit 0x18
            mov ecx, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x14]
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            mov eax, dword ptr [edx + 0x5c]
            fstp dword ptr [eax + 4]
            mov ecx, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            mov eax, dword ptr [edx + 0x5c]
            fstp dword ptr [eax + 8]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            mov ecx, dword ptr [gShadow_clip_plane_count]
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            faddp st(2), st(0)
            mov eax, dword ptr [edx + 0x5c]
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fchs
            fstp dword ptr [eax + 0xc]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fstp dword ptr [eax*8 + gShadow_clip_planes+0x4]
            inc eax
            fstp st(0)
            mov dword ptr [gShadow_clip_plane_count], eax
            jmp L004e80ac
    L004e80aa:
            fstp st(0)
    L004e80ac:
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gMatchFloat_0058ae04]
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x2c]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e80fc
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e8120
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e80fe
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e8120
            jmp L004e80fe
    L004e80fc:
            fstp st(0)
    L004e80fe:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e8120
            lea ecx, [esp + 0x50]
            mov edx, ebx
            push ecx
            push offset gShadow_points+0x3c
            push offset gShadow_points+0x30
            lea ecx, [esp + 0x38]
            call MungeClipPlane
    L004e8120:
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x2c]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e816e
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e843b
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e8170
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e843b
            jmp L004e8170
    L004e816e:
            fstp st(0)
    L004e8170:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e843b
            mov edx, dword ptr [ebx + 0x10]
            lea eax, [esp + 0x3c]
            add edx, 0x2c
            push edx
            push offset gShadow_points+0x30
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [ebx + 0x10]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0x74]
            push ecx
            push offset gShadow_points
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [gShadow_points+0x8]
            fld dword ptr [gShadow_points+0x4]
            fsub dword ptr [gShadow_points+0x34]
            fxch st(1)
            fsub dword ptr [gShadow_points+0x38]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gShadow_points]
            fsub dword ptr [gShadow_points+0x30]
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fld st(3)
            fld dword ptr [esp + 0x30]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fxch st(5)
            fabs
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fcomp qword ptr [gMatchDouble_0058ae08]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            add esp, 0xc
            test ah, 1
            fstp st(0)
            je L004e8273
            fld dword ptr [esp + 0x14]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            je L004e8273
            fld dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            jne L004e843b
    L004e8273:
            fld dword ptr [gShadow_points+0x34]
            fld dword ptr [gShadow_points+0x30]
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fld dword ptr [gShadow_points+0x38]
            fsub dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e82ea
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004e82ea:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058ae10]
            fnstsw ax
            test ah, 0x41
            jne L004e834b
            fdivr qword ptr [gMatchDouble_0058ae18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            jmp L004e8365
    L004e834b:
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L004e8365:
            mov eax, dword ptr [ebx + 0x10]
            lea ecx, [esp + 0x20]
            add eax, 0x2c
            lea edx, [esp + 0x10]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x50]
            mov eax, dword ptr [gShadow_clip_plane_count]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub dword ptr [esp + 0x7c]
            fxch st(2)
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            _emit 0xd9
        _emit 0x1a
            mov eax, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            fstp dword ptr [edx + 4]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            fstp dword ptr [edx + 8]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [gShadow_clip_plane_count]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            faddp st(2), st(0)
            mov edx, dword ptr [ecx + 0x5c]
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fchs
            fstp dword ptr [edx + 0xc]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fstp dword ptr [eax*8 + gShadow_clip_planes+0x4]
            inc eax
            fstp st(0)
            mov dword ptr [gShadow_clip_plane_count], eax
    L004e843b:
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [gMatchFloat_0058ae04]
            fld st(0)
            fmul dword ptr [esp + 0x34]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e848d
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e8762
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e8491
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e8764
            jmp L004e8491
    L004e848d:
            fstp st(0)
            fstp st(0)
    L004e8491:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e8764
            mov eax, dword ptr [ebx + 0x10]
            lea ecx, [esp + 0x3c]
            add eax, 0x2c
            push eax
            push offset gShadow_points+0x24
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [ebx + 0x10]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [esp + 0x74]
            push edx
            push offset gShadow_points+0x54
            push eax
            call BrMatrix34ApplyP
            fld dword ptr [gShadow_points+0x5c]
            fld dword ptr [gShadow_points+0x58]
            fsub dword ptr [gShadow_points+0x28]
            fxch st(1)
            fsub dword ptr [gShadow_points+0x2c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gShadow_points+0x54]
            fsub dword ptr [gShadow_points+0x24]
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fld st(3)
            fld dword ptr [esp + 0x30]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fxch st(5)
            fabs
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fcomp qword ptr [gMatchDouble_0058ae08]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            add esp, 0xc
            test ah, 1
            fstp st(0)
            je L004e8594
            fld dword ptr [esp + 0x14]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            je L004e8594
            fld dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            jne L004e8764
    L004e8594:
            fld dword ptr [gShadow_points+0x28]
            fld dword ptr [gShadow_points+0x24]
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fld dword ptr [gShadow_points+0x2c]
            fsub dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e860b
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004e860b:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058ae10]
            fnstsw ax
            test ah, 0x41
            jne L004e866c
            fdivr qword ptr [gMatchDouble_0058ae18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            jmp L004e8686
    L004e866c:
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L004e8686:
            mov ecx, dword ptr [ebx + 0x10]
            lea edx, [esp + 0x20]
            add ecx, 0x2c
            lea eax, [esp + 0x10]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x50]
            mov ecx, dword ptr [gShadow_clip_plane_count]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub dword ptr [esp + 0x7c]
            fxch st(2)
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            mov eax, dword ptr [edx + 0x5c]
            _emit 0xd9
        _emit 0x18
            mov ecx, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x14]
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            mov eax, dword ptr [edx + 0x5c]
            fstp dword ptr [eax + 4]
            mov ecx, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            mov eax, dword ptr [edx + 0x5c]
            fstp dword ptr [eax + 8]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            mov ecx, dword ptr [gShadow_clip_plane_count]
            mov edx, dword ptr [ecx*8 + gShadow_clip_planes]
            faddp st(2), st(0)
            mov eax, dword ptr [edx + 0x5c]
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fchs
            fstp dword ptr [eax + 0xc]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fstp dword ptr [eax*8 + gShadow_clip_planes+0x4]
            inc eax
            fstp st(0)
            mov dword ptr [gShadow_clip_plane_count], eax
            jmp L004e8764
    L004e8762:
            fstp st(0)
    L004e8764:
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gMatchFloat_0058ae04]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058ae04]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul st(0), st(1)
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e87c4
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e8a99
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e87c8
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e8a9b
            jmp L004e87c8
    L004e87c4:
            fstp st(0)
            fstp st(0)
    L004e87c8:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e8a9b
            mov ecx, dword ptr [ebx + 0x10]
            lea edx, [esp + 0x3c]
            add ecx, 0x2c
            push ecx
            push offset gShadow_points+0x18
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [ebx + 0x10]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x74]
            push eax
            push offset gShadow_points+0x48
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [gShadow_points+0x50]
            fld dword ptr [gShadow_points+0x4c]
            fsub dword ptr [gShadow_points+0x1c]
            fxch st(1)
            fsub dword ptr [gShadow_points+0x20]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gShadow_points+0x48]
            fsub dword ptr [gShadow_points+0x18]
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fld st(3)
            fld dword ptr [esp + 0x30]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fxch st(5)
            fabs
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fcomp qword ptr [gMatchDouble_0058ae08]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            add esp, 0xc
            test ah, 1
            fstp st(0)
            je L004e88cb
            fld dword ptr [esp + 0x14]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            je L004e88cb
            fld dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            jne L004e8a9b
    L004e88cb:
            fld dword ptr [gShadow_points+0x1c]
            fld dword ptr [gShadow_points+0x18]
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fld dword ptr [gShadow_points+0x20]
            fsub dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e8942
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004e8942:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058ae10]
            fnstsw ax
            test ah, 0x41
            jne L004e89a3
            fdivr qword ptr [gMatchDouble_0058ae18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            jmp L004e89bd
    L004e89a3:
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L004e89bd:
            mov edx, dword ptr [ebx + 0x10]
            lea eax, [esp + 0x20]
            add edx, 0x2c
            lea ecx, [esp + 0x10]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x50]
            mov edx, dword ptr [gShadow_clip_plane_count]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub dword ptr [esp + 0x7c]
            fxch st(2)
            mov eax, dword ptr [edx*8 + gShadow_clip_planes]
            mov ecx, dword ptr [eax + 0x5c]
            _emit 0xd9
        _emit 0x19
            mov edx, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x14]
            mov eax, dword ptr [edx*8 + gShadow_clip_planes]
            mov ecx, dword ptr [eax + 0x5c]
            fstp dword ptr [ecx + 4]
            mov edx, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x18]
            mov eax, dword ptr [edx*8 + gShadow_clip_planes]
            mov ecx, dword ptr [eax + 0x5c]
            fstp dword ptr [ecx + 8]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            mov edx, dword ptr [gShadow_clip_plane_count]
            mov eax, dword ptr [edx*8 + gShadow_clip_planes]
            faddp st(2), st(0)
            mov ecx, dword ptr [eax + 0x5c]
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fchs
            fstp dword ptr [ecx + 0xc]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fstp dword ptr [eax*8 + gShadow_clip_planes+0x4]
            inc eax
            fstp st(0)
            mov dword ptr [gShadow_clip_plane_count], eax
            jmp L004e8a9b
    L004e8a99:
            fstp st(0)
    L004e8a9b:
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gMatchFloat_0058ae04]
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x2c]
            fcom dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e8af3
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x40
            je L004e8dc0
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            je L004e8af5
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            jne L004e8dc0
            jmp L004e8af5
    L004e8af3:
            fstp st(0)
    L004e8af5:
            cmp dword ptr [gShadow_clip_plane_count], esi
            jge L004e8dc0
            mov edx, dword ptr [ebx + 0x10]
            lea eax, [esp + 0x3c]
            add edx, 0x2c
            push edx
            push offset gShadow_points+0x3c
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [ebx + 0x10]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0x74]
            push ecx
            push offset gShadow_points+0xc
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [gShadow_points+0x14]
            fld dword ptr [gShadow_points+0x10]
            fsub dword ptr [gShadow_points+0x40]
            fxch st(1)
            fsub dword ptr [gShadow_points+0x44]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [gShadow_points+0xc]
            fsub dword ptr [gShadow_points+0x3c]
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fld st(3)
            fld dword ptr [esp + 0x30]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fxch st(5)
            fabs
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fcomp qword ptr [gMatchDouble_0058ae08]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            add esp, 0xc
            test ah, 1
            fstp st(0)
            je L004e8bf8
            fld dword ptr [esp + 0x14]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            je L004e8bf8
            fld dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            jne L004e8dc0
    L004e8bf8:
            fld dword ptr [gShadow_points+0x40]
            fld dword ptr [gShadow_points+0x3c]
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fld dword ptr [gShadow_points+0x44]
            fsub dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e8c6f
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004e8c6f:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058ae10]
            fnstsw ax
            test ah, 0x41
            jne L004e8cd0
            fdivr qword ptr [gMatchDouble_0058ae18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            jmp L004e8cea
    L004e8cd0:
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L004e8cea:
            mov eax, dword ptr [ebx + 0x10]
            lea ecx, [esp + 0x20]
            add eax, 0x2c
            lea edx, [esp + 0x10]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x50]
            mov eax, dword ptr [gShadow_clip_plane_count]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub dword ptr [esp + 0x7c]
            fxch st(2)
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            _emit 0xd9
        _emit 0x1a
            mov eax, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            fstp dword ptr [edx + 4]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fld dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            mov edx, dword ptr [ecx + 0x5c]
            fstp dword ptr [edx + 8]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [gShadow_clip_plane_count]
            mov ecx, dword ptr [eax*8 + gShadow_clip_planes]
            faddp st(2), st(0)
            mov edx, dword ptr [ecx + 0x5c]
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fchs
            fstp dword ptr [edx + 0xc]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fstp dword ptr [eax*8 + gShadow_clip_planes+0x4]
            inc eax
            fstp st(0)
            mov dword ptr [gShadow_clip_plane_count], eax
    L004e8dc0:
            mov eax, dword ptr [gShadow_clip_plane_count]
            xor esi, esi
            cmp eax, ebp
            jle L004e8de8
            mov edi, offset gShadow_clip_planes
    L004e8dd0:
            mov eax, dword ptr [edi]
            push eax
            call BrClipPlaneEnable
            mov eax, dword ptr [gShadow_clip_plane_count]
            add esp, 4
            inc esi
            add edi, 8
            cmp esi, eax
            jl L004e8dd0
    L004e8de8:
            cmp dword ptr [gPed_676914], ebp
            jne L004e8e1e
            cmp dword ptr [ebx + 0x12e8], 3
            jl L004e8e1e
            lea edx, [esp + 0x80]
            mov ecx, ebx
            call GetPrecalculatedFacesUnderCar
            mov edx, eax
            cmp edx, ebp
            mov dword ptr [esp + 0x48], edx
            je L004e8e1e
            mov dword ptr [esp + 0x38], 0
            jmp L004e9009
    L004e8e1e:
            mov dword ptr [esp + 0x9c], 0x447a0000
            mov dword ptr [esp + 0xa0], 0x447a0000
            mov dword ptr [esp + 0xa4], 0x447a0000
            mov dword ptr [esp + 0xa8], 0xc47a0000
            mov dword ptr [esp + 0xac], 0xc47a0000
            mov dword ptr [esp + 0xb0], 0xc47a0000
            xor edi, edi
    L004e8e62:
            mov ecx, dword ptr [ebx + 0x10]
            lea edx, [edi + gShadow_points]
            add ecx, 0x2c
            lea esi, [esp + edi + 0xec]
            push ecx
            push edx
            push esi
            call BrMatrix34ApplyP
            _emit 0xd9
        _emit 0x06
            fcomp dword ptr [esp + 0xa8]
            add esp, 0xc
            fnstsw ax
            test ah, 1
            je L004e8e9b
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x9c], eax
            jmp L004e8eb4
    L004e8e9b:
            _emit 0xd9
        _emit 0x06
            fcomp dword ptr [esp + 0xa8]
            fnstsw ax
            test ah, 0x41
            jne L004e8eb4
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0xa8], ecx
    L004e8eb4:
            fld dword ptr [esp + edi + 0xf0]
            fcomp dword ptr [esp + 0xa0]
            fnstsw ax
            test ah, 1
            je L004e8ed9
            mov edx, dword ptr [esp + edi + 0xf0]
            mov dword ptr [esp + 0xa0], edx
            jmp L004e8efc
    L004e8ed9:
            fld dword ptr [esp + edi + 0xf0]
            fcomp dword ptr [esp + 0xac]
            fnstsw ax
            test ah, 0x41
            jne L004e8efc
            mov eax, dword ptr [esp + edi + 0xf0]
            mov dword ptr [esp + 0xac], eax
    L004e8efc:
            fld dword ptr [esp + edi + 0xf4]
            fcomp dword ptr [esp + 0xa4]
            fnstsw ax
            test ah, 1
            je L004e8f21
            mov ecx, dword ptr [esp + edi + 0xf4]
            mov dword ptr [esp + 0xa4], ecx
            jmp L004e8f44
    L004e8f21:
            fld dword ptr [esp + edi + 0xf4]
            fcomp dword ptr [esp + 0xb0]
            fnstsw ax
            test ah, 0x41
            jne L004e8f44
            mov edx, dword ptr [esp + edi + 0xf4]
            mov dword ptr [esp + 0xb0], edx
    L004e8f44:
            add edi, 0xc
            cmp edi, 0x60
            jl L004e8e62
            fld dword ptr [esp + 0xa0]
            fsub dword ptr [gMatchFloat_0058ae2c]
            push ebp
            push 0x64
            lea edx, [esp + 0xb6c]
            lea ecx, [esp + 0xa0]
            mov dword ptr [esp + 0xa0], 0x655e00
            fstp dword ptr [esp + 0xa8]
            call FindFacesInBox
            fld dword ptr [esp + 0xac]
            fsub dword ptr [esp + 0xa0]
            fld dword ptr [gMatchData_0058ae00]
            fld dword ptr [gMatchData_0058ae00]
            fxch st(2)
            fst dword ptr [esp + 0x5c]
            mov ecx, dword ptr [ebx + 0x10]
            lea edx, [esp + 0xb64]
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0xdc]
            fstp dword ptr [esp + 0xe0]
            mov dword ptr [esp + 0x80], edx
            mov dword ptr [esp + 0x38], 0x447a0000
            fstp dword ptr [esp + 0xe4]
            mov edx, dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0xac]
            mov dword ptr [esp + 0x8c], edx
            mov edx, dword ptr [ecx + 0x54]
            mov dword ptr [esp + 0x90], edx
            mov ecx, dword ptr [ecx + 0x58]
            fstp dword ptr [esp + 0x90]
            mov edx, eax
            mov dword ptr [esp + 0x94], ecx
            mov dword ptr [esp + 0x48], edx
    L004e9009:
            cmp edx, ebp
            je L004e9633
            cmp edx, ebp
            mov dword ptr [esp + 0x1c], 0xc47a0000
            jle L004e9168
            mov eax, dword ptr [esp + 0x80]
            mov esi, edx
            mov edi, 0x1000
            lea ecx, [eax + 0xc]
    L004e9032:
            fld dword ptr [ecx + 0x2c]
            fcomp qword ptr [gMatchDouble_0058ae30]
            fnstsw ax
            test ah, 1
            je L004e90f3
            mov eax, dword ptr [ecx - 0xc]
            cmp eax, ebp
            je L004e9056
            test dword ptr [eax + 0x20], edi
            jne L004e90f3
    L004e9056:
            fld dword ptr [ecx + 0x14]
            fadd dword ptr [ecx - 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 0xc]
            fxch st(2)
            fadd dword ptr [ecx + 8]
            fxch st(1)
            fadd dword ptr [ecx - 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x01
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058ae38]
            fxch st(2)
            fadd dword ptr [ecx + 0x10]
            fxch st(1)
            fadd dword ptr [ecx + 0x18]
            fld st(2)
            fcomp dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058ae38]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058ae38]
            fnstsw ax
            test ah, 0x41
            jne L004e90eb
            mov eax, dword ptr [ebx + 0x10]
            fld st(2)
            fxch st(2)
            fsub dword ptr [eax + 0x50]
            fxch st(2)
            fsub dword ptr [eax + 0x54]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [ecx + 0x2c]
            fld st(3)
            fsub dword ptr [eax + 0x58]
            fxch st(2)
            fmulp st(5), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(3), st(0)
            fmul dword ptr [ecx + 0x30]
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e90ef
            fstp dword ptr [esp + 0x1c]
            jmp L004e9152
    L004e90eb:
            fstp st(0)
            fstp st(0)
    L004e90ef:
            fstp st(0)
            jmp L004e9152
    L004e90f3:
            fld dword ptr [ecx + 0x2c]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            jne L004e9152
            mov eax, dword ptr [ecx - 0xc]
            cmp eax, ebp
            je L004e911b
            mov eax, dword ptr [eax + 4]
            cmp eax, ebp
            je L004e911b
            mov al, byte ptr [eax]
            cmp al, 0x21
            je L004e9152
            cmp al, 0x3e
            je L004e9152
    L004e911b:
            fld dword ptr [ecx - 4]
            fcomp dword ptr [ebx + 0x50]
            fnstsw ax
            test ah, 0x41
            je L004e9142
            fld dword ptr [ecx + 8]
            fcomp dword ptr [ebx + 0x50]
            fnstsw ax
            test ah, 0x41
            je L004e9142
            fld dword ptr [ecx + 0x14]
            fcomp dword ptr [ebx + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L004e915e
    L004e9142:
            fld dword ptr [ecx + 0x2c]
            fcomp qword ptr [gMatchDouble_0058ae40]
            fnstsw ax
            test ah, 1
            je L004e915e
    L004e9152:
            fld dword ptr [ecx + 0x38]
            fsub dword ptr [gMatchFloat_0058ae3c]
            fstp dword ptr [ecx + 0x38]
    L004e915e:
            add ecx, 0x50
            dec esi
            jne L004e9032
    L004e9168:
            cmp edx, ebp
            mov dword ptr [esp + 0x60], ebp
            jle L004e9351
            mov ecx, dword ptr [esp + 0x80]
            lea edi, [esp + 0x3e8]
            lea ebp, [esp + 0x16c]
            lea esi, [ecx + 0x44]
    L004e918c:
            _emit 0xd9
        _emit 0x06
            fcomp dword ptr [gMatchFloat_0058ae48]
            fnstsw ax
            test ah, 1
            jne L004e91aa
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [gMatchFloat_0058ae4c]
            _emit 0xd9
        _emit 0x1e
            jmp L004e9339
    L004e91aa:
            fld dword ptr [esi - 0x3c]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            je L004e91d8
            fld dword ptr [esi - 0x30]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            je L004e91d8
            fld dword ptr [esi - 0x24]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            jne L004e9339
    L004e91d8:
            mov eax, dword ptr [gFancy_shadow]
            test eax, eax
            jne L004e91ec
            mov edx, dword ptr [gShadow_material]
            mov dword ptr [ebp], edx
            jmp L004e923d
    L004e91ec:
            mov eax, dword ptr [esi - 0x44]
            mov dword ptr [ebp], eax
            mov eax, dword ptr [gShadow_workaround]
            test eax, eax
            je L004e9215
            fld dword ptr [gLighting_data+0xc]
            fmul qword ptr [gMatchDouble_0058ae50]
            mov ecx, dword ptr [esi - 0x44]
            push 4
            fstp dword ptr [ecx + 0x10]
            mov edx, dword ptr [esi - 0x44]
            push edx
            jmp L004e9235
    L004e9215:
            mov ecx, dword ptr [esi - 0x44]
            test ecx, ecx
            je L004e923d
            mov eax, dword ptr [ecx + 0x40]
            test eax, eax
            je L004e923d
            mov eax, dword ptr [ecx + 0x20]
            test al, 1
            jne L004e923d
            or al, 5
            push 2
            mov dword ptr [ecx + 0x20], eax
            mov eax, dword ptr [esi - 0x44]
            push eax
    L004e9235:
            call BrMaterialUpdate
            add esp, 8
    L004e923d:
            mov ecx, dword ptr [esi - 0x40]
            add ebp, 0x28
            mov dword ptr [edi - 4], ecx
            mov edx, dword ptr [esi - 0x3c]
            mov dword ptr [edi], edx
            mov eax, dword ptr [esi - 0x38]
            mov dword ptr [edi + 4], eax
            mov ecx, dword ptr [esi - 0x34]
            mov dword ptr [edi + 0x24], ecx
            mov edx, dword ptr [esi - 0x30]
            mov dword ptr [edi + 0x28], edx
            mov eax, dword ptr [esi - 0x2c]
            mov dword ptr [edi + 0x2c], eax
            mov ecx, dword ptr [esi - 0x28]
            mov dword ptr [edi + 0x4c], ecx
            mov edx, dword ptr [esi - 0x24]
            mov dword ptr [edi + 0x50], edx
            mov eax, dword ptr [esi - 0x20]
            mov dword ptr [edi + 0x54], eax
            mov ecx, dword ptr [esi - 0x1c]
            fld dword ptr [esp + 0x38]
            mov edx, dword ptr [ecx]
            mov dword ptr [edi + 8], edx
            mov eax, dword ptr [esi - 0x1c]
            fcomp dword ptr [gMatchData_0058ae00]
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [edi + 0xc], ecx
            mov edx, dword ptr [esi - 0x18]
            add edi, 0x78
            mov eax, dword ptr [edx]
            mov dword ptr [edi - 0x48], eax
            mov ecx, dword ptr [esi - 0x18]
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [edi - 0x44], edx
            mov eax, dword ptr [esi - 0x14]
            mov ecx, dword ptr [eax]
            mov dword ptr [edi - 0x20], ecx
            mov edx, dword ptr [esi - 0x14]
            mov ecx, dword ptr [esp + 0x70]
            mov eax, dword ptr [edx + 4]
            mov dword ptr [edi - 0x1c], eax
            lea eax, [ecx + ecx*2]
            mov word ptr [ebp - 0x30], ax
            lea edx, [eax + 1]
            add eax, 2
            mov word ptr [ebp - 0x2e], dx
            mov word ptr [ebp - 0x2c], ax
            fnstsw ax
            inc ecx
            test ah, 0x41
            mov dword ptr [esp + 0x70], ecx
            jne L004e9332
            lea eax, [esp + 0x158]
            lea ecx, [esp + 0x68]
            push eax
            lea edx, [esp + 0x150]
            push ecx
            lea eax, [esp + 0xe4]
            push edx
            push eax
            lea edx, [esp + 0x9c]
            lea ecx, [esi - 0x44]
            call CheckSingleFace
            fld dword ptr [esp + 0x68]
            fcomp dword ptr [gMatchFloat_0058ae20]
            fnstsw ax
            test ah, 1
            je L004e9332
            fld dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x68]
            fcom dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 1
            je L004e9330
            fstp dword ptr [esp + 0x38]
            jmp L004e9332
    L004e9330:
            fstp st(0)
    L004e9332:
            cmp dword ptr [esp + 0x70], 0x10
            jge L004e9351
    L004e9339:
            mov eax, dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x48]
            inc eax
            add esi, 0x50
            cmp eax, ecx
            mov dword ptr [esp + 0x60], eax
            jl L004e918c
    L004e9351:
            fld dword ptr [esp + 0x64]
            fsub dword ptr [esp + 0x6c]
            fsubr dword ptr [esp + 0x38]
            fst dword ptr [esp + 0x38]
            fcomp qword ptr [gMatchDouble_0058ae58]
            fnstsw ax
            test ah, 0x41
            jne L004e9378
            mov dword ptr [esp + 0x38], 0x400ccccd
            jmp L004e9391
    L004e9378:
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 1
            je L004e9391
            mov dword ptr [esp + 0x38], 0
    L004e9391:
            mov eax, dword ptr [gFancy_shadow]
            test eax, eax
            je L004e9416
            fld dword ptr [esp + 0x38]
            fsubr qword ptr [gMatchDouble_0058ae58]
            fmul qword ptr [gMatchDouble_0058ae68]
            fmul qword ptr [gMatchDouble_0058ae70]
            fsubr qword ptr [gMatchDouble_0058ae78]
            call _ftol
            mov ecx, dword ptr [gSaved_table_count]
            mov dword ptr [gShadow_dim_amount], eax
            test ecx, ecx
            mov edi, 0
            jle L004e9416
            mov esi, offset gSaved_shade_tables
            mov ebp, 1
    L004e93d9:
            mov ecx, dword ptr [esi]
            push 0x7fff
            mov word ptr [ecx + 0x36], bp
            mov eax, dword ptr [gDepth_shade_table]
            movsx edx, word ptr [eax + 0x28]
            imul edx, dword ptr [gShadow_dim_amount]
            mov ecx, dword ptr [eax + 8]
            mov eax, dword ptr [esi]
            add edx, ecx
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [esi]
            push ecx
            call BrTableUpdate
            mov eax, dword ptr [gSaved_table_count]
            add esp, 8
            inc edi
            add esi, 8
            cmp edi, eax
            jl L004e93d9
    L004e9416:
            fld dword ptr [esp + 0x38]
            fsubr qword ptr [gMatchDouble_0058ae58]
            mov eax, dword ptr [gShadow_clip_plane_count]
            mov ebp, 0
            test eax, eax
            fmul qword ptr [gMatchDouble_0058ae80]
            fmul qword ptr [gMatchDouble_0058ae70]
            fsubr qword ptr [gMatchDouble_0058ae88]
            jle L004e94b4
            fsubr qword ptr [gMatchDouble_0058ae18]
            mov edi, offset gShadow_clip_planes
            fstp qword ptr [esp + 0x48]
    L004e944f:
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [ebx + 0x10]
            add ecx, 0x50
            mov esi, dword ptr [edx + 0x5c]
            mov eax, dword ptr [esi + 0xc]
            mov edx, dword ptr [esi + 8]
            mov ebx, dword ptr [esi]
            push eax
            mov eax, dword ptr [esi + 4]
            push edx
            push eax
            push ebx
            call DistanceFromPlane
            mov ecx, dword ptr [edi]
            inc ebp
            fst dword ptr [esp + 0x68]
            fmul qword ptr [esp + 0x48]
            mov ebx, dword ptr [esp + 0x84]
            add edi, 8
            _emit 0xd8
        _emit 0x0e
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x68]
            fmul qword ptr [esp + 0x48]
            mov edx, dword ptr [edi - 8]
            fmul dword ptr [esi + 4]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x68]
            fmul qword ptr [esp + 0x48]
            mov eax, dword ptr [edi - 8]
            fmul dword ptr [esi + 8]
            fstp dword ptr [eax + 0x58]
            cmp ebp, dword ptr [gShadow_clip_plane_count]
            jl L004e944f
            jmp L004e94b6
    L004e94b4:
            fstp st(0)
    L004e94b6:
            mov esi, dword ptr [esp + 0x70]
            test esi, esi
            je L004e9633
            call DisableLights
            mov ecx, dword ptr [gDepth_buffer]
            mov edx, dword ptr [gRender_screen]
            mov eax, dword ptr [gCamera]
            push ecx
            mov ecx, dword ptr [gUniverse_actor]
            push edx
            push eax
            push ecx
            call BrZbsSceneRenderBegin
            add esp, 0x10
            call EnableLights
            push 2
            call BrSetScreenZOffset
            mov eax, dword ptr [gShadow_model]
            lea edx, [esp + 0x3e8]
            lea ecx, [esp + 0x168]
            add esp, 4
            mov dword ptr [eax + 8], edx
            mov edx, dword ptr [gShadow_model]
            mov dword ptr [edx + 0xc], ecx
            mov eax, dword ptr [gShadow_model]
            lea ecx, [esi + esi*2]
            mov word ptr [eax + 0x12], si
            mov edx, dword ptr [gShadow_model]
            mov word ptr [edx + 0x10], cx
            mov eax, dword ptr [gShadow_actor]
            mov byte ptr [eax + 0x20], 4
            mov ecx, dword ptr [gShadow_model]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gShadow_actor]
            add esp, 4
            push edx
            call BrZbsSceneRenderAdd
            mov eax, dword ptr [gShadow_model]
            add esp, 4
            push eax
            call BrModelRemove
            mov eax, dword ptr [ebx + 0x1594]
            add esp, 4
            test eax, eax
            je L004e95c8
            call GetOilSpillCount
            mov edi, eax
            xor esi, esi
            test edi, edi
            jle L004e95c8
    L004e957a:
            mov eax, dword ptr [ebx + 0x1594]
            mov edx, 1
            mov ecx, esi
            shl edx, cl
            test edx, eax
            je L004e95c3
            lea eax, [esp + 0xe8]
            lea edx, [esp + 0x88]
            push eax
            call GetOilSpillDetails
            mov eax, dword ptr [esp + 0x88]
            test eax, eax
            je L004e95c3
            mov ecx, esi
            call MungeIndexedOilsHeightAboveGround
            mov ecx, dword ptr [esp + 0x88]
            push ecx
            call BrZbsSceneRenderAdd
            add esp, 4
    L004e95c3:
            inc esi
            cmp esi, edi
            jl L004e957a
    L004e95c8:
            push 0
            call BrSetScreenZOffset
            add esp, 4
            call BrZbsSceneRenderEnd
            mov esi, dword ptr [esp + 0x70]
            test esi, esi
            jle L004e9633
            mov edi, dword ptr [esp + 0x70]
            xor esi, esi
    L004e95e5:
            mov eax, dword ptr [gFancy_shadow]
            test eax, eax
            je L004e962d
            mov edx, dword ptr [gShadow_model]
            mov eax, dword ptr [edx + 0xc]
            mov ecx, dword ptr [eax + esi + 8]
            mov eax, dword ptr [gShadow_workaround]
            test eax, eax
            je L004e960b
            call SmoothificateWorldMaterial
            jmp L004e962d
    L004e960b:
            test ecx, ecx
            je L004e962d
            mov eax, dword ptr [ecx + 0x40]
            test eax, eax
            je L004e962d
            mov eax, dword ptr [ecx + 0x20]
            test al, 1
            je L004e962d
            and al, 0xf8
            push 2
            push ecx
            mov dword ptr [ecx + 0x20], eax
            call BrMaterialUpdate
            add esp, 8
    L004e962d:
            add esi, 0x28
            dec edi
            jne L004e95e5
    L004e9633:
            mov ecx, dword ptr [gShadow_actor]
            xor esi, esi
            mov byte ptr [ecx + 0x20], 1
            mov eax, dword ptr [gShadow_clip_plane_count]
            test eax, eax
            jle L004e9665
            mov edi, offset gShadow_clip_planes
    L004e964d:
            mov edx, dword ptr [edi]
            push edx
            call BrClipPlaneDisable
            mov eax, dword ptr [gShadow_clip_plane_count]
            add esp, 4
            inc esi
            add edi, 8
            cmp esi, eax
            jl L004e964d
    L004e9665:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2a94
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
            nop
            nop
            nop
    }
}
