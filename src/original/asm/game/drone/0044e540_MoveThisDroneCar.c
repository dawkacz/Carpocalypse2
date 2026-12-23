/* Original assembly of MoveThisDroneCar. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044e540
void C2_NAKED C2_HOOK_FASTCALL MoveThisDroneCar(tDrone_spec* pDrone) {
    __asm {
            sub esp, 0x3c
            push ebx
            push ebp
            push esi
            push edi
            mov esi, ecx
            push offset gMatchFloat_00594cac
            call DoNotDprintf
            mov eax, dword ptr [gDrone_delta_time]
            add esp, 4
            mov dword ptr [esp + 0x10], eax
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x41
            jne L0044eb62
            mov bl, 0x10
    L0044e576:
            mov eax, dword ptr [esi + 0xdc]
            xor ebp, ebp
            sub eax, ebp
            je L0044ea86
            dec eax
            je L0044e7de
            dec eax
            jne L0044eae8
            fld dword ptr [esi + 0x68]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x41
            jne L0044e7c7
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esi + 0x48]
            mov al, byte ptr [esi + 0xd8]
            mov edi, ebp
            test al, al
            fdiv dword ptr [esi + 0x68]
            je L0044e5f6
            fadd dword ptr [esi + 0x60]
            fcom dword ptr [esi + 0x64]
            fnstsw ax
            test ah, 1
            jne L0044e5ea
            fstp st(0)
            fld dword ptr [esi + 0x64]
            fsub dword ptr [esi + 0x60]
            fmul dword ptr [esi + 0x68]
            mov ecx, dword ptr [esi + 0x64]
            mov edi, 1
            fdiv dword ptr [esi + 0x48]
            mov dword ptr [esi + 0x60], ecx
            fstp dword ptr [esp + 0x18]
            jmp L0044e62f
    L0044e5ea:
            mov edx, dword ptr [gDrone_delta_time]
            mov dword ptr [esp + 0x18], edx
            jmp L0044e62c
    L0044e5f6:
            fsubr dword ptr [esi + 0x60]
            fcom dword ptr [esi + 0x64]
            fnstsw ax
            test ah, 0x41
            je L0044e622
            fstp st(0)
            fld dword ptr [esi + 0x60]
            fsub dword ptr [esi + 0x64]
            fmul dword ptr [esi + 0x68]
            mov eax, dword ptr [esi + 0x64]
            mov edi, 1
            fdiv dword ptr [esi + 0x48]
            mov dword ptr [esi + 0x60], eax
            fstp dword ptr [esp + 0x18]
            jmp L0044e62f
    L0044e622:
            mov ecx, dword ptr [gDrone_delta_time]
            mov dword ptr [esp + 0x18], ecx
    L0044e62c:
            fstp dword ptr [esi + 0x60]
    L0044e62f:
            fld dword ptr [esi + 0x60]
            fcos
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [esi + 0xa8]
            lea eax, [esp + 0x40]
            push edx
            add ecx, 0x50
            push eax
            push ecx
            mov dword ptr [esp + 0x50], 0
            fmul dword ptr [esi + 0x68]
            fadd dword ptr [esi + 0x54]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esi + 0x60]
            fsin
            fmul dword ptr [esi + 0x68]
            fadd dword ptr [esi + 0x58]
            fstp dword ptr [esp + 0x54]
            call BrMatrix34ApplyV
            movsx eax, word ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0xec]
            add esp, 0xc
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4]
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [ecx + 0x50]
            movsx eax, word ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 4]
            fadd dword ptr [ecx + 0x54]
            fstp dword ptr [ecx + 0x54]
            movsx eax, word ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 8]
            fadd dword ptr [ecx + 0x58]
            fstp dword ptr [ecx + 0x58]
            fld dword ptr [esi + 0x60]
            fsub dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x64]
            fsub dword ptr [esi + 0x5c]
            mov eax, dword ptr [esi + 0x14]
            mov ecx, dword ptr [esi + 0x10]
            fdivp st(1), st(0)
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esi + 0xe0]
            fstp dword ptr [esi + 0x74]
            fld dword ptr [eax + 0x10]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [gMatchFloat_00589dc8]
            fsub dword ptr [esp + 0x14]
            fxch st(4)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x18]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            mov eax, dword ptr [esi + 4]
            fadd dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            test byte ptr [eax + 0x2c], bl
            fstp st(0)
            je L0044e78e
            mov dword ptr [esp + 0x2c], 0
    L0044e78e:
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [esp + 0x28]
            call PointActorAlongThisBloodyVector
            fld dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0x18]
            cmp edi, ebp
            fstp dword ptr [esp + 0x10]
            je L0044e7d0
            mov ecx, dword ptr [esi + 0x6c]
            mov edx, dword ptr [esi + 0x48]
            mov dword ptr [esi + 0x4c], ecx
            mov dword ptr [esi + 0xdc], ebp
            mov dword ptr [esi + 0xe4], edx
            jmp L0044eae8
    L0044e7c7:
            mov dword ptr [esi + 0x4c], ebp
            mov dword ptr [esi + 0xdc], ebp
    L0044e7d0:
            mov edx, dword ptr [esi + 0x48]
            mov dword ptr [esi + 0xe4], edx
            jmp L0044eae8
    L0044e7de:
            mov edx, dword ptr [esi + 4]
            fld dword ptr [edx + 0x18]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 1
            jne L0044e7fa
            fld dword ptr [edx + 0x18]
            fst dword ptr [esi + 0x48]
            fstp dword ptr [esi + 0x50]
    L0044e7fa:
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [ecx + 0x1c]
            fsub dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x4c]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esi + 0x48]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x14]
            fadd dword ptr [esi + 0x4c]
            fnstsw ax
            test ah, 1
            fstp dword ptr [esp + 0x24]
            jne L0044e851
            fld dword ptr [gDrone_render_zero]
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esi + 0x50]
            mov dword ptr [esi + 0xdc], 2
            fnstsw ax
            test ah, 0x41
            jne L0044e9b7
            mov eax, dword ptr [esi + 0x50]
            mov dword ptr [esi + 0x48], eax
            jmp L0044e9b7
    L0044e851:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x41
            jne L0044e882
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esi + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L0044e9b3
            fld dword ptr [esi + 0x48]
            fsub dword ptr [esi + 0x50]
            mov edx, dword ptr [esi + 0x50]
            mov dword ptr [esi + 0x48], edx
            jmp L0044e9b7
    L0044e882:
            fld dword ptr [edx + 0x18]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 1
            je L0044e9b3
            fld dword ptr [esi + 0x50]
            fld dword ptr [esi + 0x48]
            fst dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x48]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fcomp dword ptr [esi + 0x50]
            fxch st(1)
            fsubp st(1), st(0)
            fnstsw ax
            fstp dword ptr [esp + 0x20]
            test ah, 0x41
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fmul dword ptr [gMatchFloat_00589dd0]
            fsubr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x1c]
            jne L0044e935
            fld dword ptr [esi + 0x4c]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            jne L0044e935
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esi + 0x4c]
            fld dword ptr [esi + 0x48]
            fsub dword ptr [esi + 0x50]
            fxch st(1)
            fadd st(0), st(0)
            fdivr dword ptr [esp + 0x20]
            fchs
            fst dword ptr [esp + 0x20]
            fchs
            fdivp st(1), st(0)
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L0044e91a
            mov eax, dword ptr [esi + 0x50]
            mov dword ptr [esi + 0x48], eax
            jmp L0044e9b7
    L0044e91a:
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esi + 0x48]
            fstp dword ptr [esi + 0x48]
            jmp L0044e9b7
    L0044e935:
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esi + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L0044e951
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 0x41
            je L0044e9b3
    L0044e951:
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esi + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L0044e98e
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [edx + 0x24]
            fld dword ptr [esi + 0x48]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589dd0]
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esi + 0x4c]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 0x41
            je L0044e9b3
    L0044e98e:
            fld dword ptr [edx + 0x24]
            fmul dword ptr [esp + 0x10]
            fadd dword ptr [esi + 0x48]
            fst dword ptr [esi + 0x48]
            fcomp dword ptr [edx + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L0044e9ab
            mov edx, dword ptr [edx + 0x20]
            mov dword ptr [esi + 0x48], edx
    L0044e9ab:
            fld dword ptr [gDrone_delta_time]
            jmp L0044e9b7
    L0044e9b3:
            fld dword ptr [esp + 0x10]
    L0044e9b7:
            cmp dword ptr [esi + 0xdc], 2
            jne L0044e9c8
            fld dword ptr [ecx + 0x1c]
            fsub dword ptr [esi + 0x6c]
            jmp L0044e9d0
    L0044e9c8:
            fld st(0)
            fmul dword ptr [esi + 0x48]
            fadd dword ptr [esi + 0x4c]
    L0044e9d0:
            fst dword ptr [esi + 0x4c]
            fld dword ptr [ecx + 0x10]
            mov eax, dword ptr [esi + 0xec]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x50]
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 0xec]
            fstp st(0)
            fld dword ptr [ecx + 0x14]
            fmul dword ptr [esi + 0x4c]
            fstp dword ptr [edx + 0x54]
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 0xec]
            fld dword ptr [eax + 0x18]
            fmul dword ptr [esi + 0x4c]
            fstp dword ptr [ecx + 0x58]
            movsx eax, word ptr [esi + 0xa]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4]
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [ecx + 0x50]
            movsx eax, word ptr [esi + 0xa]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 4]
            fadd dword ptr [ecx + 0x54]
            fstp dword ptr [ecx + 0x54]
            movsx eax, word ptr [esi + 0xa]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 8]
            fadd dword ptr [ecx + 0x58]
            fstp dword ptr [ecx + 0x58]
            fld dword ptr [esp + 0x10]
            mov eax, dword ptr [esi + 0x48]
            fsub st(0), st(1)
            mov dword ptr [esi + 0xe4], eax
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            jmp L0044eae8
    L0044ea86:
            push offset gMatchFloat_005949f4
            call DoNotDprintf
            add esp, 4
            mov ecx, esi
            call AdvanceDroneSection
            test eax, eax
            je L0044eb05
            mov ecx, esi
            call CalculateDrivingInfo
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x28], ecx
            mov edx, dword ptr [eax + 8]
            mov ecx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x2c], edx
            mov eax, dword ptr [eax + 0xc]
            mov dword ptr [esp + 0x30], eax
            mov al, byte ptr [ecx + 0x2c]
            test al, bl
            je L0044eacf
            mov dword ptr [esp + 0x2c], 0
    L0044eacf:
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [esp + 0x28]
            call PointActorAlongThisBloodyVector
            mov dword ptr [esi + 0xdc], 1
    L0044eae8:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x41
            je L0044e576
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
    L0044eb05:
            mov edx, dword ptr [esi + 0x38]
            mov eax, dword ptr [esi]
            push 4
            push edx
            push eax
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x38]
            add esp, 0x10
            cmp eax, 4
            je L0044eb62
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            cmp eax, ebp
            je L0044eb37
            mov edx, 4
            mov ecx, esi
            call eax
    L0044eb37:
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov edx, dword ptr [esi + 0x3c]
            mov eax, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x30], ecx
            mov dword ptr [esi + 0x40], edx
            mov dword ptr [esi + 0x3c], eax
            mov dword ptr [esi + 0x38], 4
            mov eax, dword ptr [gDrone_state_functions+0x10]
            cmp eax, ebp
            je L0044eb62
            xor edx, edx
            mov ecx, esi
            call eax
    L0044eb62:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
