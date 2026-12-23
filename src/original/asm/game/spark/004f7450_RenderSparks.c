/* Original assembly of RenderSparks. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f7450
void C2_NAKED C2_HOOK_FASTCALL RenderSparks(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world, tU32 pTime) {
    __asm {
            sub esp, 0x100
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x110]
            mov ebx, ecx
            push edi
            mov eax, dword ptr [esi + 0x5c]
            push ecx
            mov dword ptr [gSpark_cam], eax
            mov ebp, edx
            fld dword ptr [eax + 0xc]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [eax + 8]
            mov dx, word ptr [eax + 6]
            push ecx
            mov ecx, dword ptr [eax + 0x10]
            lea eax, [esp + 0xd8]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            push edx
            push eax
            mov dword ptr [esp + 0x78], ebp
            mov dword ptr [esp + 0x7c], ebx
            call BrMatrix4Perspective
            mov cx, word ptr [ebx + 0x36]
            mov dx, word ptr [ebx + 0x34]
            shr cx, 1
            and ecx, 0xffff
            add esp, 0x14
            mov dword ptr [esp + 0x20], ecx
            lea eax, [esp + 0x90]
            fild dword ptr [esp + 0x20]
            push 0x3f800000
            push ecx
            shr dx, 1
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            and edx, 0xffff
            push ecx
            mov dword ptr [esp + 0x2c], edx
            fild dword ptr [esp + 0x2c]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            call BrMatrix4Scale
            add esp, 0x10
            lea ecx, [esp + 0x90]
            lea edx, [esp + 0xd0]
            push ecx
            push edx
            push offset gCameraToScreen
            call BrMatrix4Mul
            mov eax, dword ptr [gSpark_flags]
            xor edi, edi
            add esp, 0xc
            cmp eax, edi
            je L004f7c99
            cmp dword ptr [gNo_2d_effects], edi
            je L004f7539
            mov eax, dword ptr [gLine_actor]
            push eax
            call BrActorRemove
            mov ecx, dword ptr [gLine_actor]
            add esp, 4
            push ecx
            push esi
            call BrActorAdd
            add esp, 8
    L004f7539:
            cmp dword ptr [gPed_676914], edi
            je L004f7776
            mov esi, offset gSparks+0x38
    L004f754a:
            mov eax, dword ptr [gSpark_flags]
            mov edx, 1
            mov ecx, edi
            shl edx, cl
            test edx, eax
            je L004f7738
            mov eax, dword ptr [esi]
            test eax, eax
            je L004f75b3
            mov ecx, dword ptr [eax + 0x10]
            lea edx, [esp + 0x3c]
            add ecx, 0x2c
            lea eax, [esp + 0x24]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x48], ecx
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x4c], edx
            mov dword ptr [esp + 0x50], eax
            add esp, 0xc
            mov edx, dword ptr [ecx + 0x10]
            lea eax, [esi - 0x34]
            add edx, 0x2c
            lea ecx, [esp + 0x30]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L004f75c8
    L004f75b3:
            mov edx, dword ptr [esi - 0x34]
            mov eax, dword ptr [esi - 0x30]
            mov ecx, dword ptr [esi - 0x2c]
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], eax
            mov dword ptr [esp + 0x38], ecx
    L004f75c8:
            fld dword ptr [esi - 0x1c]
            fld dword ptr [esi - 0x18]
            fld dword ptr [esi - 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x30]
            fxch st(1)
            fadd dword ptr [esp + 0x34]
            fxch st(2)
            fadd dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            mov eax, dword ptr [gRendering_mirror]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            test eax, eax
            je L004f767e
            fsub dword ptr [gRearview_camera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gRearview_camera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gRearview_camera_to_world+0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            lea edx, [esp + 0x24]
            push offset gRearview_camera_to_world
            fstp dword ptr [esp + 0x30]
            lea eax, [esp + 0x58]
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            fsub dword ptr [gRearview_camera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gRearview_camera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gRearview_camera_to_world+0x2c]
            fxch st(1)
            add esp, 0xc
            lea ecx, [esp + 0x24]
            lea edx, [esp + 0x6c]
            push offset gRearview_camera_to_world
            push ecx
            push edx
            jmp L004f76f0
    L004f767e:
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            lea eax, [esp + 0x24]
            push offset gCamera_to_world
            fstp dword ptr [esp + 0x30]
            lea ecx, [esp + 0x58]
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(1)
            add esp, 0xc
            lea edx, [esp + 0x24]
            lea eax, [esp + 0x6c]
            push offset gCamera_to_world
            push edx
            push eax
    L004f76f0:
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            call BrMatrix34TApplyV
            mov eax, dword ptr [gNo_2d_effects]
            add esp, 0xc
            test eax, eax
            je L004f7717
            mov cl, byte ptr [esi + 4]
            call SetLineModelCols
    L004f7717:
            mov al, byte ptr [esi + 4]
            test al, al
            mov eax, dword ptr [gFog_shade_table]
            jne L004f7728
            mov eax, dword ptr [gAcid_shade_table]
    L004f7728:
            push eax
            push ebp
            push ebx
            lea edx, [esp + 0x60]
            lea ecx, [esp + 0x78]
            call DrawLine3D
    L004f7738:
            add esi, 0x40
            inc edi
            cmp esi, offset gReplay_splashes+0x30
            jl L004f754a
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            je L004f7c99
            mov ecx, dword ptr [gLine_actor]
            push ecx
            call BrActorRemove
            mov edx, dword ptr [gLine_actor]
            mov eax, dword ptr [gDont_render_actor]
            add esp, 4
            push edx
            push eax
            jmp L004f7c91
    L004f7776:
            mov ecx, 0xa
            call ARStartPipingSession
            mov ebx, dword ptr [esp + 0x11c]
            xor ecx, ecx
            mov dword ptr [esp + 0x60], ecx
            mov esi, offset gSparks+0x34
    L004f7792:
            mov eax, 1
            shl eax, cl
            test dword ptr [gSpark_flags], eax
            je L004f7c50
            cmp dword ptr [esi - 0x34], edi
            jg L004f77bd
            mov ecx, dword ptr [gSpark_flags]
            mov dword ptr [esi - 0x34], edi
            not eax
            and ecx, eax
            mov dword ptr [gSpark_flags], ecx
    L004f77bd:
            fld dword ptr [esi - 0x24]
            fld dword ptr [esi - 0x1c]
            fld dword ptr [esi - 0xc]
            fld dword ptr [esi - 4]
            fld dword ptr [esi - 0x20]
            fld dword ptr [esi - 8]
            fxch st(2)
            fmulp st(4), st(0)
            fxch st(2)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fld dword ptr [esi - 0xc]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esi - 8]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [esi - 4]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(1)
            fld dword ptr [esi - 0x24]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esi - 0x24]
            fstp st(0)
            fld dword ptr [esi - 0x20]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [esi - 0x20]
            fld dword ptr [esi - 0x1c]
            fsub dword ptr [esp + 0x1c]
            fst dword ptr [esi - 0x1c]
            mov eax, dword ptr [esi]
            fstp dword ptr [esp + 0x10]
            cmp eax, edi
            je L004f7870
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], edi
            fild qword ptr [esp + 0x3c]
            fld dword ptr [esi - 0x24]
            fld dword ptr [esi - 0x20]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058afe8]
            mov ecx, dword ptr [esi - 0x34]
            sub eax, ebx
            fld st(0)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp st(1)
            add ecx, eax
            mov dword ptr [esi - 0x34], ecx
            mov dword ptr [esi], edi
            fxch st(2)
            jmp L004f78a8
    L004f7870:
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x34], edi
            fild qword ptr [esp + 0x30]
            fld dword ptr [esi - 0x24]
            fld dword ptr [esi - 0x20]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058afe8]
            mov eax, dword ptr [esi - 0x34]
            fld st(0)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp st(1)
            sub eax, ebx
            fxch st(2)
            mov dword ptr [esi - 0x34], eax
    L004f78a8:
            lea ebp, [esi - 0x30]
            mov eax, 0x3e8
            fxch st(2)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fadd dword ptr [esi - 0x2c]
            fstp dword ptr [esi - 0x2c]
            fadd dword ptr [esi - 0x28]
            fstp dword ptr [esi - 0x28]
            sub eax, dword ptr [esi - 0x34]
            cmp eax, 0x96
            jle L004f78d3
            mov eax, 0x96
    L004f78d3:
            neg eax
            mov dword ptr [esp + 0x20], eax
            mov al, byte ptr [esi + 8]
            fild dword ptr [esp + 0x20]
            test al, al
            fmul dword ptr [gMatchFloat_0058afe8]
            je L004f78f0
            fmul dword ptr [gFLOAT_0058afec]
    L004f78f0:
            fld dword ptr [esi - 0x24]
            fmul st(0), st(1)
            lea edi, [esi - 0x18]
            mov dword ptr [esp + 0x24], ebx
            mov dword ptr [esp + 0x28], 0
            _emit 0xd9
        _emit 0x1f
            fild qword ptr [esp + 0x24]
            fld dword ptr [esi - 0x20]
            fmul st(0), st(2)
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esi - 0x14]
            fld dword ptr [esi - 0x1c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058aff0]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058aff8]
            fxch st(1)
            fstp dword ptr [esi - 0x10]
            mov eax, dword ptr [esi + 4]
            test eax, eax
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            je L004f79c1
            mov ecx, dword ptr [eax + 0x10]
            lea edx, [esp + 0x14]
            add ecx, 0x2c
            push ecx
            push edi
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            _emit 0xd9
        _emit 0x1f
            add esp, 0xc
            lea ecx, [esp + 0x48]
            fstp dword ptr [esi - 0x14]
            fstp dword ptr [esi - 0x10]
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [eax + 0x10]
            add edx, 0x2c
            push edx
            push ebp
            push ecx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            mov ecx, dword ptr [eax + 0x10]
            fld dword ptr [ecx + 0x30]
            fmul dword ptr [esp + 0x10]
            fsubr dword ptr [esi - 0x24]
            fstp dword ptr [esi - 0x24]
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 0x10]
            fld dword ptr [eax + 0x3c]
            fmul dword ptr [esp + 0x10]
            fsubr dword ptr [esi - 0x20]
            fstp dword ptr [esi - 0x20]
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [ecx + 0x10]
            fld dword ptr [edx + 0x48]
            fmul dword ptr [esp + 0x10]
            fsubr dword ptr [esi - 0x1c]
            fstp dword ptr [esi - 0x1c]
            jmp L004f79e0
    L004f79c1:
            fld dword ptr [esi - 0x20]
            fsub dword ptr [esp + 0x10]
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [esi - 0x2c]
            mov edx, dword ptr [esi - 0x28]
            mov dword ptr [esp + 0x48], eax
            mov dword ptr [esp + 0x4c], ecx
            mov dword ptr [esp + 0x50], edx
            fstp dword ptr [esi - 0x20]
    L004f79e0:
            mov ebp, dword ptr [esp + 0x60]
            xor ecx, ecx
            mov cl, byte ptr [esi + 8]
            push edi
            shl ecx, 8
            lea edx, [esp + 0x4c]
            add ecx, ebp
            call AddSparkToPipingSession
            fld dword ptr [esp + 0x48]
            _emit 0xd8
        _emit 0x07
            mov eax, dword ptr [gRendering_mirror]
            test eax, eax
            fstp dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esi - 0x14]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x50]
            fadd dword ptr [esi - 0x10]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            je L004f7aa6
            fsub dword ptr [gRearview_camera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gRearview_camera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gRearview_camera_to_world+0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            lea eax, [esp + 0x14]
            push offset gRearview_camera_to_world
            fstp dword ptr [esp + 0x20]
            lea ecx, [esp + 0x88]
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fxch st(2)
            fsub dword ptr [gRearview_camera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gRearview_camera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gRearview_camera_to_world+0x2c]
            fxch st(1)
            add esp, 0xc
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x78]
            push offset gRearview_camera_to_world
            push edx
            push eax
            jmp L004f7b1b
    L004f7aa6:
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            lea ecx, [esp + 0x14]
            push offset gCamera_to_world
            fstp dword ptr [esp + 0x20]
            lea edx, [esp + 0x88]
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fxch st(2)
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fxch st(2)
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(1)
            add esp, 0xc
            lea eax, [esp + 0x14]
            lea ecx, [esp + 0x78]
            push offset gCamera_to_world
            push eax
            push ecx
    L004f7b1b:
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            call BrMatrix34TApplyV
            add esp, 0xc
            push 0x3dcccccd
            push 0xbdcccccd
            call FRandomBetween
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0x3dcccccd
            push 0xbdcccccd
            call FRandomBetween
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0x3dcccccd
            push 0xbdcccccd
            call FRandomBetween
            lea edx, [esp + 0x1c]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call BrVector3SetFloat
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi - 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esi - 0x24]
            add esp, 0x10
            fadd dword ptr [esi - 0x20]
            fstp dword ptr [esi - 0x20]
            fadd dword ptr [esi - 0x1c]
            fst dword ptr [esi - 0x1c]
            fld dword ptr [esi - 0x20]
            fld dword ptr [esi - 0x24]
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fmul dword ptr [gMatchFloat_0058b000]
            fmul dword ptr [esp + 0x20]
            fmul dword ptr [gMatchFloat_0058afe8]
            fsubr dword ptr [gFLOAT_0058afdc]
            fcom dword ptr [gMatchFloat_0058b004]
            fnstsw ax
            test ah, 1
            je L004f7bf4
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b004]
    L004f7bf4:
            fld dword ptr [esi - 0x24]
            fmul st(0), st(1)
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            fstp dword ptr [esi - 0x24]
            fld dword ptr [esi - 0x20]
            fmul st(0), st(1)
            fstp dword ptr [esi - 0x20]
            fld dword ptr [esi - 0x1c]
            fmul st(0), st(1)
            fstp dword ptr [esi - 0x1c]
            fstp st(0)
            je L004f7c1f
            mov cl, byte ptr [esi + 8]
            call SetLineModelCols
    L004f7c1f:
            mov al, byte ptr [esi + 8]
            test al, al
            mov eax, dword ptr [gFog_shade_table]
            jne L004f7c30
            mov eax, dword ptr [gAcid_shade_table]
    L004f7c30:
            mov ecx, dword ptr [esp + 0x68]
            push eax
            mov eax, dword ptr [esp + 0x68]
            lea edx, [esp + 0x88]
            push eax
            push ecx
            lea ecx, [esp + 0x84]
            call DrawLine3D
            xor edi, edi
    L004f7c50:
            mov ecx, dword ptr [esp + 0x60]
            add esi, 0x40
            inc ecx
            cmp esi, offset gReplay_splashes+0x2c
            mov dword ptr [esp + 0x60], ecx
            jl L004f7792
            call AREndPipingSession
            cmp dword ptr [gNo_2d_effects], edi
            je L004f7c99
            mov edx, dword ptr [gLine_actor]
            push edx
            call BrActorRemove
            mov eax, dword ptr [gLine_actor]
            mov ecx, dword ptr [gDont_render_actor]
            add esp, 4
            push eax
            push ecx
    L004f7c91:
            call BrActorAdd
            add esp, 8
    L004f7c99:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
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
    }
}
