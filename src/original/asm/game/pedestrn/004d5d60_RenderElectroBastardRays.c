/* Original assembly of RenderElectroBastardRays. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d5d60
void C2_NAKED C2_HOOK_FASTCALL RenderElectroBastardRays(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world, tU32 pTime) {
    __asm {
            sub esp, 0x88
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x48], ecx
            mov dword ptr [esp + 0x44], edi
            call GetTotalTime
            mov ecx, 0x15
            mov dword ptr [esp + 0x3c], eax
            call ARStartPipingSession
            xor ebp, ebp
            mov esi, offset gProximity_rays
            mov bl, 0xff
    L004d5d94:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L004d612a
            mov ecx, dword ptr [esp + 0x3c]
            sub ecx, eax
            cmp ecx, 0x1f4
            jb L004d5db9
            mov dword ptr [esi + 8], 0
            jmp L004d612a
    L004d5db9:
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            je L004d5e56
            test edi, edi
            jne L004d5e56
            mov edx, dword ptr [gLine_actor]
            push edx
            call BrActorRemove
            mov eax, dword ptr [gLine_actor]
            mov ecx, dword ptr [gCamera]
            add esp, 4
            push eax
            push ecx
            call BrActorAdd
            mov edx, dword ptr [gLine_model]
            add esp, 8
            mov eax, dword ptr [edx + 8]
            push 0x7fff
            mov byte ptr [eax + 0x15], 0x80
            mov ecx, dword ptr [gLine_model]
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edx + 0x16], 0x80
            mov eax, dword ptr [gLine_model]
            mov ecx, dword ptr [eax + 8]
            mov byte ptr [ecx + 0x17], bl
            mov edx, dword ptr [gLine_model]
            mov eax, dword ptr [edx + 8]
            mov byte ptr [eax + 0x3d], bl
            mov ecx, dword ptr [gLine_model]
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edx + 0x3e], bl
            mov eax, dword ptr [gLine_model]
            mov ecx, dword ptr [eax + 8]
            mov byte ptr [ecx + 0x3f], bl
            mov edx, dword ptr [gLine_model]
            push edx
            call BrModelUpdate
            add esp, 8
            mov dword ptr [esp + 0x44], 1
    L004d5e56:
            mov edx, dword ptr [esi + 4]
            mov edi, dword ptr [gPedestrian_array]
            mov eax, 0x30c30c31
            sub edx, edi
            imul edx
            mov ecx, dword ptr [esi + 8]
            mov eax, edx
            mov edx, dword ptr [esi]
            push ecx
            sar eax, 4
            mov edi, eax
            mov ecx, ebp
            shr edi, 0x1f
            add eax, edi
            push eax
            call AddProxRayToPipingSession
            mov eax, dword ptr [esi]
            lea edx, [esp + 0x80]
            fld dword ptr [gConst_replay_rate_zero]
            mov ecx, dword ptr [eax + 0xe10]
            lea edi, [esp + 0x8c]
            mov ecx, dword ptr [ecx + 0x18]
            fstp dword ptr [esp + 0x80]
            fld dword ptr [ecx + 0x44]
            fsub dword ptr [ecx + 0x38]
            mov dword ptr [esp + 0x88], 0
            fmul dword ptr [gMatchFloat_0058ab88]
            fstp dword ptr [esp + 0x84]
            mov eax, dword ptr [eax + 0x10]
            add eax, 0x2c
            push eax
            push edx
            push edi
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            mov edi, dword ptr [esi + 4]
            add esp, 0xc
            lea edx, [esp + 0x58]
            fld dword ptr [eax + 0x4c]
            fadd dword ptr [esp + 0x8c]
            lea ecx, [esp + 0x20]
            push offset gCamera_to_world
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [eax + 0x50]
            fadd dword ptr [esp + 0x94]
            fstp dword ptr [esp + 0x60]
            fld dword ptr [eax + 0x54]
            fadd dword ptr [esp + 0x98]
            fstp dword ptr [esp + 0x64]
            mov eax, dword ptr [edi + 0x1c]
            mov dword ptr [esp + 0x68], eax
            mov eax, dword ptr [edi + 0x20]
            mov dword ptr [esp + 0x6c], eax
            mov eax, dword ptr [edi + 0x24]
            mov dword ptr [esp + 0x70], eax
            call DRMatrix34TApplyP
            lea edx, [esp + 0x64]
            lea ecx, [esp + 0x74]
            push offset gCamera_to_world
            call DRMatrix34TApplyP
            fld dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x74]
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x7c]
            fsub dword ptr [esp + 0x28]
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
            faddp st(1), st(0)
            fsqrt
            fld st(0)
            fxch st(1)
            fld st(1)
            fcomp dword ptr [gPed_direction_length_epsilon]
            fstp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L004d5fb6
            fdivr qword ptr [gPed_kill_min_height]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004d5fd6
    L004d5fb6:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x2c], 0x3f800000
            mov dword ptr [esp + 0x30], 0
            mov dword ptr [esp + 0x34], 0
    L004d5fd6:
            fld dword ptr [esp + 0x64]
            fadd dword ptr [esp + 0x68]
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x4c], ecx
            fadd dword ptr [esp + 0x6c]
            mov dword ptr [esp + 0x50], edx
            mov edx, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x54], eax
            fadd dword ptr [esp + 0x58]
            fadd dword ptr [esp + 0x5c]
            fadd dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x70]
            mov ecx, dword ptr [esp + 0x70]
            add edx, ecx
            push edx
            call srand
            fld dword ptr [gConst_replay_rate_zero]
            fcomp dword ptr [esp + 0x44]
            add esp, 4
            mov dword ptr [esp + 0x10], 0
            fnstsw ax
            test ah, 1
            je L004d6106
    L004d603a:
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fadd dword ptr [esp + 0x20]
            fxch st(2)
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            push 0x3dcccccd
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            call SRandomPosNeg
            fadd dword ptr [esp + 0x14]
            push 0x3dcccccd
            fstp dword ptr [esp + 0x18]
            call SRandomPosNeg
            fadd dword ptr [esp + 0x18]
            push 0x3dcccccd
            fstp dword ptr [esp + 0x1c]
            call SRandomPosNeg
            mov eax, dword ptr [gProx_ray_shade_table]
            fadd dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x48]
            push eax
            push ecx
            push edx
            lea edx, [esp + 0x58]
            fstp dword ptr [esp + 0x28]
            lea ecx, [esp + 0x20]
            call DrawLine3D
            fld dword ptr [esp + 0x10]
            fsub dword ptr [gMatchFloat_0058ab8c]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x4c], eax
            fsub dword ptr [gMatchFloat_0058ab8c]
            mov dword ptr [esp + 0x50], ecx
            mov dword ptr [esp + 0x54], edx
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 1
            jne L004d603a
    L004d6106:
            mov eax, dword ptr [gProx_ray_shade_table]
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x48]
            push eax
            push ecx
            push edx
            lea edx, [esp + 0x58]
            lea ecx, [esp + 0x80]
            call DrawLine3D
            mov edi, dword ptr [esp + 0x44]
    L004d612a:
            add esi, 0xc
            inc ebp
            cmp esi, offset gPed_animal_count
            jl L004d5d94
            call AREndPipingSession
            mov eax, dword ptr [gNo_2d_effects]
            test eax, eax
            je L004d6170
            test edi, edi
            je L004d6170
            mov eax, dword ptr [gLine_actor]
            push eax
            call BrActorRemove
            mov ecx, dword ptr [gLine_actor]
            mov edx, dword ptr [gDont_render_actor]
            add esp, 4
            push ecx
            push edx
            call BrActorAdd
            add esp, 8
    L004d6170:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x88
            ret 0xc
            nop
            nop
            nop
    }
}
