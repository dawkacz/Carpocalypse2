/* Original assembly of RenderSmoke. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fa910
void C2_NAKED C2_HOOK_FASTCALL RenderSmoke(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world, tU32 pTime) {
    __asm {
            sub esp, 0x2c
            mov eax, dword ptr [gNo_2d_effects]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            cmp eax, ebp
            push edi
            mov dword ptr [esp + 0x10], ebp
            je L004fa95b
            mov eax, dword ptr [gBlend_actor]
            mov byte ptr [eax + 0x20], 4
            mov eax, dword ptr [gBlend_actor]
            cmp dword ptr [eax + 0xc], ebp
            je L004fa947
            push eax
            call BrActorRemove
            mov eax, dword ptr [gBlend_actor]
            add esp, 4
    L004fa947:
            mov ecx, dword ptr [esp + 0x40]
            push eax
            push ecx
            call BrActorAdd
            add esp, 8
            mov dword ptr [gN_BR_smoke_structs], ebp
    L004fa95b:
            cmp dword ptr [gColumn_flags], ebp
            je L004faac2
            call rand
            mov dword ptr [esp + 0x14], eax
            call GetTotalTime
            push eax
            call srand
            add esp, 4
            mov esi, offset gSmoke_column+0x14
            mov ebx, 0x3d8f5c29
    L004fa988:
            mov eax, dword ptr [gColumn_flags]
            mov edx, 1
            mov ecx, ebp
            shl edx, cl
            test eax, edx
            je L004faaa3
            cmp dword ptr [esi + 8], 1
            jg L004faaa3
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x40], 0x3f000000
            cmp eax, 0xfa0
            jae L004fa9d9
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esp + 0x2c], 0
            fild qword ptr [esp + 0x28]
            fmul dword ptr [gFLOAT_0058afec]
            fmul dword ptr [gMatchFloat_0058b074]
            fstp dword ptr [esp + 0x40]
    L004fa9d9:
            fld dword ptr [esi + 0x24]
            fsub qword ptr [gMatchDouble_0058b078]
            mov eax, dword ptr [esi + 0x20]
            mov ecx, dword ptr [esi + 0x28]
            mov edi, dword ptr [gShade_list+0x1c]
            push 0x3f7d70a4
            push 0x3f000000
            mov dword ptr [esp + 0x38], eax
            fstp dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x40], ecx
            call SRandomBetween
            mov eax, dword ptr [gNo_2d_effects]
            fstp dword ptr [esp + 0x18]
            test eax, eax
            je L004faaa3
            mov eax, dword ptr [gRendering_mirror]
            test eax, eax
            mov eax, offset gRearview_camera_to_world
            jne L004faa2d
            mov eax, offset gCamera_to_world
    L004faa2d:
            push eax
            mov eax, dword ptr [gN_BR_smoke_structs]
            lea edx, [esp + 0x34]
            lea eax, [eax + eax*8]
            lea ecx, [eax*4 + gBR_smoke_structs]
            call DRMatrix34TApplyP
            mov ecx, dword ptr [gN_BR_smoke_structs]
            mov edx, dword ptr [esp + 0x40]
            lea eax, [ecx + ecx*8]
            shl eax, 2
            mov dword ptr [eax + gBR_smoke_structs+0xc], ebx
            mov dword ptr [eax + gBR_smoke_structs+0x10], edx
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [eax + gBR_smoke_structs+0x14], edi
            mov dword ptr [eax + gBR_smoke_structs+0x18], edx
            lea eax, [eax + gBR_smoke_structs]
            mov dword ptr [ecx*4 + gBR_smoke_pointers], eax
            mov ecx, dword ptr [gShade_list+0x1c]
            cmp edi, ecx
            jne L004faa94
            mov ecx, dword ptr [gBlend_model2]
            mov dword ptr [eax + 0x20], ecx
            jmp L004faa9d
    L004faa94:
            mov edx, dword ptr [gBlend_model]
            mov dword ptr [eax + 0x20], edx
    L004faa9d:
            inc dword ptr [gN_BR_smoke_structs]
    L004faaa3:
            add esi, 0x7c
            inc ebp
            cmp esi, offset gSparks+0x14
            jl L004fa988
            mov eax, dword ptr [esp + 0x14]
            push eax
            call srand
            add esp, 4
            xor ebp, ebp
    L004faac2:
            cmp dword ptr [gSmoke_flags], ebp
            jne L004fab0c
            cmp dword ptr [gNo_2d_effects], ebp
            je L004fb1a3
            mov eax, dword ptr [gBlend_actor]
            cmp dword ptr [eax + 0xc], ebp
            je L004fad12
            push eax
            call BrActorRemove
            mov eax, dword ptr [gBlend_actor]
            mov ecx, dword ptr [gDont_render_actor]
            add esp, 4
            push eax
            push ecx
            call BrActorAdd
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret 0xc
    L004fab0c:
            call rand
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [gPed_676914]
            cmp eax, ebp
            je L004fad2c
            mov edi, dword ptr [gN_BR_smoke_structs]
            xor ebx, ebx
            mov esi, offset gSmoke+0x28
    L004fab2f:
            mov eax, dword ptr [gSmoke_flags]
            mov edx, 1
            mov ecx, ebx
            shl edx, cl
            test eax, edx
            je L004facc9
            fld dword ptr [esi - 0xc]
            fsub dword ptr [gMatchFloat_0058b080]
            mov al, byte ptr [esi]
            test al, 0x10
            fmul dword ptr [gMatchFloat_0058b084]
            fmul qword ptr [gMatchDouble_0058b088]
            fsubr qword ptr [gDOUBLE_0058b010]
            fstp dword ptr [esp + 0x48]
            je L004fac16
            fld dword ptr [esi - 0xc]
            fdiv dword ptr [esp + 0x48]
            and eax, 0xf
            mov ebp, dword ptr [eax*4 + gShade_list]
            mov eax, dword ptr [esi - 8]
            mov dword ptr [esp + 0x40], eax
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            fstp dword ptr [esp + 0x48]
            je L004facc9
            mov eax, dword ptr [gRendering_mirror]
            test eax, eax
            mov eax, offset gRearview_camera_to_world
            jne L004fabaa
            mov eax, offset gCamera_to_world
    L004fabaa:
            lea ecx, [edi + edi*8]
            push eax
            lea edx, [esi - 0x24]
            lea ecx, [ecx*4 + gBR_smoke_structs]
            call DRMatrix34TApplyP
            mov ecx, dword ptr [gN_BR_smoke_structs]
            mov edx, dword ptr [esp + 0x48]
            lea eax, [ecx + ecx*8]
            shl eax, 2
            mov dword ptr [eax + gBR_smoke_structs+0xc], edx
            mov edx, dword ptr [esp + 0x40]
            mov dword ptr [eax + gBR_smoke_structs+0x10], edx
            mov dword ptr [eax + gBR_smoke_structs+0x14], ebp
            mov dword ptr [eax + gBR_smoke_structs+0x18], 0x3f800000
            lea eax, [eax + gBR_smoke_structs]
            mov dword ptr [ecx*4 + gBR_smoke_pointers], eax
            mov ecx, dword ptr [gShade_list+0x1c]
            cmp ebp, ecx
            jne L004facb3
            mov ecx, dword ptr [gBlend_model2]
            mov dword ptr [eax + 0x20], ecx
            jmp L004facbc
    L004fac16:
            and eax, 0xf
            mov ecx, dword ptr [esi - 0xc]
            mov dword ptr [esp + 0x14], ecx
            mov ebp, dword ptr [eax*4 + gShade_list]
            mov eax, dword ptr [esi - 8]
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            je L004facc9
            mov eax, dword ptr [gRendering_mirror]
            test eax, eax
            mov eax, offset gRearview_camera_to_world
            jne L004fac4e
            mov eax, offset gCamera_to_world
    L004fac4e:
            push eax
            lea eax, [edi + edi*8]
            lea edx, [esi - 0x24]
            lea ecx, [eax*4 + gBR_smoke_structs]
            call DRMatrix34TApplyP
            mov ecx, dword ptr [gN_BR_smoke_structs]
            mov edx, dword ptr [esp + 0x14]
            lea eax, [ecx + ecx*8]
            shl eax, 2
            mov dword ptr [eax + gBR_smoke_structs+0xc], edx
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [eax + gBR_smoke_structs+0x10], edx
            mov edx, dword ptr [esp + 0x48]
            mov dword ptr [eax + gBR_smoke_structs+0x14], ebp
            mov dword ptr [eax + gBR_smoke_structs+0x18], edx
            lea eax, [eax + gBR_smoke_structs]
            mov dword ptr [ecx*4 + gBR_smoke_pointers], eax
            mov ecx, dword ptr [gShade_list+0x1c]
            cmp ebp, ecx
            jne L004facb3
            mov ecx, dword ptr [gBlend_model2]
            mov dword ptr [eax + 0x20], ecx
            jmp L004facbc
    L004facb3:
            mov edx, dword ptr [gBlend_model]
            mov dword ptr [eax + 0x20], edx
    L004facbc:
            mov edi, dword ptr [gN_BR_smoke_structs]
            inc edi
            mov dword ptr [gN_BR_smoke_structs], edi
    L004facc9:
            add esi, 0x2c
            inc ebx
            cmp esi, offset gSplash_material+0x24
            jl L004fab2f
            mov eax, dword ptr [esp + 0x18]
            push eax
            call srand
            mov eax, dword ptr [gNo_2d_effects]
            add esp, 4
            test eax, eax
            je L004fb1a3
            call RenderRecordedSmokeCircles
            mov eax, dword ptr [gBlend_actor]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004fad12
            push eax
            call BrActorRemove
            mov eax, dword ptr [gBlend_actor]
            add esp, 4
    L004fad12:
            mov ecx, dword ptr [gDont_render_actor]
            push eax
            push ecx
            call BrActorAdd
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret 0xc
    L004fad2c:
            mov ecx, 0xf
            call ARStartPipingSession
            mov ebx, dword ptr [esp + 0x48]
            mov edi, dword ptr [gSmoke_flags]
            xor ecx, ecx
            mov edx, offset gSmoke
    L004fad47:
            mov esi, 1
            shl esi, cl
            test edi, esi
            je L004fade8
            fld dword ptr [edx + 0x20]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x41
            je L004fad6c
            not esi
            and edi, esi
            jmp L004fade8
    L004fad6c:
            mov eax, dword ptr [edx]
            cmp eax, ebp
            je L004fada5
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esp + 0x2c], ebp
            fild qword ptr [esp + 0x28]
            fld dword ptr [edx + 0x10]
            fld dword ptr [edx + 0x14]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058afe8]
            fld dword ptr [edx + 0x18]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fstp st(1)
            fxch st(2)
            mov dword ptr [edx], ebp
            jmp L004fadd4
    L004fada5:
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x24], ebp
            fild qword ptr [esp + 0x20]
            fld dword ptr [edx + 0x10]
            fld dword ptr [edx + 0x14]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058afe8]
            fld dword ptr [edx + 0x18]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fstp st(1)
            fxch st(2)
    L004fadd4:
            fxch st(2)
            fadd dword ptr [edx + 4]
            fstp dword ptr [edx + 4]
            fadd dword ptr [edx + 8]
            fstp dword ptr [edx + 8]
            fadd dword ptr [edx + 0xc]
            fstp dword ptr [edx + 0xc]
    L004fade8:
            add edx, 0x2c
            inc ecx
            cmp edx, offset gMatchData_006a912c
            jl L004fad47
            mov dword ptr [esp + 0x40], ebp
            mov ebp, dword ptr [gN_BR_smoke_structs]
            mov dword ptr [gSmoke_flags], edi
            mov esi, offset gSmoke+0x1c
            jmp L004fae15
    L004fae0f:
            mov edi, dword ptr [gSmoke_flags]
    L004fae15:
            mov ecx, dword ptr [esp + 0x40]
            mov ebx, 1
            shl ebx, cl
            test edi, ebx
            je L004fb141
            mov dl, byte ptr [esi + 0xc]
            mov eax, dword ptr [esp + 0x10]
            and dl, 0xf
            cmp dl, 7
            jne L004fae3b
            or eax, ebx
            jmp L004fae97
    L004fae3b:
            test eax, ebx
            jne L004fae9b
            mov eax, dword ptr [esp + 0x40]
            lea ecx, [eax + 1]
            cmp ecx, 0x19
            jge L004fae9b
            mov edi, dword ptr [gSmoke_flags]
            lea edx, [esi + 0x2c]
    L004fae54:
            mov eax, 1
            shl eax, cl
            test eax, edi
            je L004fae7a
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x02
            fld dword ptr [gFLOAT_0058b008]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004fae88
    L004fae7a:
            add edx, 0x2c
            inc ecx
            cmp edx, offset gSplash_material+0x18
            jl L004fae54
            jmp L004fae9b
    L004fae88:
            mov eax, dword ptr [esp + 0x10]
            mov edx, 1
            shl edx, cl
            or edx, ebx
            or eax, edx
    L004fae97:
            mov dword ptr [esp + 0x10], eax
    L004fae9b:
            test dword ptr [esp + 0x10], ebx
            jne L004faead
            fld dword ptr [esi + 4]
            fmul dword ptr [gFLOAT_0058afec]
            fstp dword ptr [esi + 4]
    L004faead:
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [gMatchFloat_0058b080]
            mov al, byte ptr [esi + 0xc]
            test al, 0x10
            fmul dword ptr [gMatchFloat_0058b084]
            fmul qword ptr [gMatchDouble_0058b088]
            fsubr qword ptr [gDOUBLE_0058b010]
            fstp dword ptr [esp + 0x14]
            je L004faf7e
            _emit 0xd9
        _emit 0x06
            fdiv dword ptr [esp + 0x14]
            and eax, 0xf
            mov edi, dword ptr [eax*4 + gShade_list]
            mov eax, dword ptr [esi + 4]
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            fstp dword ptr [esp + 0x14]
            je L004fb031
            mov eax, dword ptr [gRendering_mirror]
            test eax, eax
            mov eax, offset gRearview_camera_to_world
            jne L004faf11
            mov eax, offset gCamera_to_world
    L004faf11:
            lea ecx, [ebp + ebp*8]
            push eax
            lea edx, [esi - 0x18]
            lea ecx, [ecx*4 + gBR_smoke_structs]
            call DRMatrix34TApplyP
            mov ecx, dword ptr [gN_BR_smoke_structs]
            mov edx, dword ptr [esp + 0x14]
            lea eax, [ecx + ecx*8]
            shl eax, 2
            mov dword ptr [eax + gBR_smoke_structs+0xc], edx
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [eax + gBR_smoke_structs+0x10], edx
            mov dword ptr [eax + gBR_smoke_structs+0x14], edi
            mov dword ptr [eax + gBR_smoke_structs+0x18], 0x3f800000
            lea eax, [eax + gBR_smoke_structs]
            mov dword ptr [ecx*4 + gBR_smoke_pointers], eax
            mov ecx, dword ptr [gShade_list+0x1c]
            cmp edi, ecx
            jne L004fb01b
            mov ecx, dword ptr [gBlend_model2]
            mov dword ptr [eax + 0x20], ecx
            jmp L004fb024
    L004faf7e:
            and eax, 0xf
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x20], ecx
            mov edi, dword ptr [eax*4 + gShade_list]
            mov eax, dword ptr [esi + 4]
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            je L004fb031
            mov eax, dword ptr [gRendering_mirror]
            test eax, eax
            mov eax, offset gRearview_camera_to_world
            jne L004fafb5
            mov eax, offset gCamera_to_world
    L004fafb5:
            push eax
            lea eax, [ebp + ebp*8]
            lea edx, [esi - 0x18]
            lea ecx, [eax*4 + gBR_smoke_structs]
            call DRMatrix34TApplyP
            mov ecx, dword ptr [gN_BR_smoke_structs]
            mov edx, dword ptr [esp + 0x20]
            lea eax, [ecx + ecx*8]
            shl eax, 2
            mov dword ptr [eax + gBR_smoke_structs+0xc], edx
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [eax + gBR_smoke_structs+0x10], edx
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [eax + gBR_smoke_structs+0x14], edi
            mov dword ptr [eax + gBR_smoke_structs+0x18], edx
            lea eax, [eax + gBR_smoke_structs]
            mov dword ptr [ecx*4 + gBR_smoke_pointers], eax
            mov ecx, dword ptr [gShade_list+0x1c]
            cmp edi, ecx
            jne L004fb01b
            mov ecx, dword ptr [gBlend_model2]
            mov dword ptr [eax + 0x20], ecx
            jmp L004fb024
    L004fb01b:
            mov edx, dword ptr [gBlend_model]
            mov dword ptr [eax + 0x20], edx
    L004fb024:
            mov ebp, dword ptr [gN_BR_smoke_structs]
            inc ebp
            mov dword ptr [gN_BR_smoke_structs], ebp
    L004fb031:
            mov al, byte ptr [esi + 0xd]
            lea edi, [esi - 0x18]
            test al, al
            je L004fb055
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [esi]
            mov dl, byte ptr [esi + 0xc]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x48]
            push edi
            call AddSmokeToPipingSession
            mov ebp, dword ptr [gN_BR_smoke_structs]
    L004fb055:
            mov edx, dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x30], edx
            fild qword ptr [esp + 0x30]
            fld st(0)
            fmul dword ptr [gMatchFloat_0058afe8]
            fmul dword ptr [esi + 4]
            fmul qword ptr [gMatchDouble_0058b090]
            _emit 0xd8
        _emit 0x06
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [edi + 0x20]
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_0058afe8]
            fsubr dword ptr [esi + 4]
            fstp dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            fcomp dword ptr [gFLOAT_0058b034]
            fnstsw ax
            test ah, 0x41
            jne L004fb0a4
            mov dword ptr [esi], 0x3e99999a
    L004fb0a4:
            fld dword ptr [esi + 4]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x41
            je L004fb0c6
            mov eax, dword ptr [gSmoke_flags]
            not ebx
            and eax, ebx
            fstp st(0)
            mov dword ptr [gSmoke_flags], eax
            jmp L004fb141
    L004fb0c6:
            fmul dword ptr [gMatchFloat_0058b098]
            fsubr dword ptr [gFLOAT_0058afdc]
            fcom dword ptr [gFLOAT_0058afec]
            fnstsw ax
            test ah, 1
            je L004fb0e7
            fstp st(0)
            fld dword ptr [gFLOAT_0058afec]
    L004fb0e7:
            fld dword ptr [esi - 0xc]
            fmul st(0), st(1)
            fstp dword ptr [esi - 0xc]
            fld dword ptr [esi - 8]
            fmul st(0), st(1)
            fstp dword ptr [esi - 8]
            fld dword ptr [esi - 4]
            fmul st(0), st(1)
            fstp dword ptr [esi - 4]
            fstp st(0)
            fld dword ptr [esi - 8]
            fabs
            fcomp dword ptr [gMatchFloat_0058b09c]
            fnstsw ax
            test ah, 1
            je L004fb141
            mov al, byte ptr [esi + 0xc]
            and al, 0xf
            cmp al, 7
            jae L004fb141
            fld dword ptr [esi - 8]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004fb13a
            fld dword ptr [esi - 8]
            fsub dword ptr [gMatchFloat_0058b0a0]
            fstp dword ptr [esi - 8]
            jmp L004fb141
    L004fb13a:
            mov dword ptr [esi - 8], 0x3ede9bd3
    L004fb141:
            mov edx, dword ptr [esp + 0x40]
            add esi, 0x2c
            inc edx
            cmp esi, offset gSplash_material+0x18
            mov dword ptr [esp + 0x40], edx
            jl L004fae0f
            call AREndPipingSession
            mov ecx, dword ptr [esp + 0x18]
            push ecx
            call srand
            mov eax, dword ptr [gNo_2d_effects]
            add esp, 4
            test eax, eax
            je L004fb1a3
            call RenderRecordedSmokeCircles
            mov eax, dword ptr [gBlend_actor]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004fb193
            push eax
            call BrActorRemove
            mov eax, dword ptr [gBlend_actor]
            add esp, 4
    L004fb193:
            mov edx, dword ptr [gDont_render_actor]
            push eax
            push edx
            call BrActorAdd
            add esp, 8
    L004fb1a3:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret 0xc
            nop
            nop
            nop
    }
}
