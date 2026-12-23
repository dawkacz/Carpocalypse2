/* Original assembly of CalculateDrivingInfo. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044dac0
static void C2_NAKED C2_HOOK_FASTCALL CalculateDrivingInfo(tDrone_spec* pDrone) {
    __asm {
            sub esp, 0x68
            push ebx
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x20], esi
            mov ecx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x1c], ecx
            mov eax, dword ptr [ecx + 0x10]
            dec eax
            je L0044daeb
            mov dword ptr [esp + 0x14], 0x3ca3d70a
            mov dword ptr [esp + 0xc], 0x3f000000
            jmp L0044dafb
    L0044daeb:
            mov dword ptr [esp + 0x14], 0x3dcccccd
            mov dword ptr [esp + 0xc], 0x40400000
    L0044dafb:
            mov edx, dword ptr [esi + 0x14]
            xor eax, eax
            cmp edx, eax
            mov dword ptr [esi + 0xe0], eax
            mov dword ptr [esi + 0x74], eax
            je L0044e36d
            test byte ptr [ecx + 0x2c], 1
            je L0044e36d
            movsx eax, word ptr [esi + 0xa]
            movsx ecx, word ptr [esi + 0xc]
            mov edi, dword ptr [gDrone_path_nodes]
            lea edx, [eax + eax*8]
            lea esi, [ecx + ecx*8]
            mov dword ptr [esp + 0x28], ecx
            lea edx, [eax + edx*2]
            lea esi, [ecx + esi*2]
            lea eax, [eax + edx*4]
            lea ecx, [ecx + esi*4]
            mov esi, dword ptr [esp + 0x20]
            fld dword ptr [edi + eax*4]
            fsub dword ptr [edi + ecx*4]
            lea edx, [edi + eax*4]
            lea eax, [edi + ecx*4]
            movsx ecx, word ptr [esi + 0xe]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [edx + 4]
            fsub dword ptr [eax + 4]
            lea ebx, [ecx + ecx*8]
            fstp dword ptr [esp + 0x48]
            fld dword ptr [edx + 8]
            fsub dword ptr [eax + 8]
            lea edx, [ecx + ebx*2]
            lea ecx, [ecx + edx*4]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [edi + ecx*4]
            _emit 0xd8
        _emit 0x20
            lea ecx, [edi + ecx*4]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [ecx + 4]
            fsub dword ptr [eax + 4]
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            fstp dword ptr [esp + 0x54]
            fld dword ptr [ecx + 8]
            fsub dword ptr [eax + 8]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x58]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fsubp st(2), st(0)
            fxch st(3)
            fsubp st(3), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fld st(2)
            fcomp dword ptr [gDrone_render_zero]
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            fnstsw ax
            test ah, 1
            fsubp st(1), st(0)
            je L0044dbf1
            fxch st(2)
            fchs
            fxch st(2)
            fxch st(1)
            fchs
            fxch st(1)
            fchs
    L0044dbf1:
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589de4]
            fnstsw ax
            test ah, 0x41
            jne L0044dc3a
            fdivr qword ptr [gMatchDouble_00589de8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            fstp st(2)
            fstp st(0)
            jmp L0044dc56
    L0044dc3a:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gMatchFloat_00589dc8]
            fld dword ptr [gDrone_render_zero]
            mov dword ptr [esp + 0x6c], 0
    L0044dc56:
            fld dword ptr [gDrone_render_zero]
            fld dword ptr [gDrone_render_zero]
            fxch st(3)
            fxch st(2)
            fsubr st(0), st(3)
            fxch st(2)
            fsub st(0), st(3)
            fxch st(2)
            fstp st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            fxch st(2)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589de4]
            fnstsw ax
            test ah, 0x41
            jne L0044dcc9
            fdivr qword ptr [gMatchDouble_00589de8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            fstp st(0)
            jmp L0044dce7
    L0044dcc9:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x38], 0x3f800000
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
    L0044dce7:
            fld dword ptr [esp + 0x6c]
            call _CIacos
            fmul qword ptr [gMatchDouble_00589df0]
            call _ftol
            mov ecx, eax
            mov edx, ecx
            and edx, 0xffff
            mov dword ptr [esp + 0x28], edx
            fild dword ptr [esp + 0x28]
            fmul qword ptr [gMatchDouble_00589df8]
            fcom qword ptr [gMatchDouble_00589e00]
            fst dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 0x41
            jne L0044dd2c
            fstp st(0)
            fld dword ptr [gDrone_render_zero]
    L0044dd2c:
            fcom qword ptr [gMatchDouble_00589e08]
            fnstsw ax
            test ah, 0x41
            jne L0044dd3f
            fsubr qword ptr [gMatchDouble_00589e00]
    L0044dd3f:
            mov eax, dword ptr [esp + 0x1c]
            mov eax, dword ptr [eax + 0x10]
            cmp eax, 1
            je L0044dd74
            cmp eax, 3
            je L0044dd74
            fmul qword ptr [gMatchDouble_00589e10]
            fld dword ptr [esp + 0xc]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fsubr qword ptr [gMatchDouble_00589de8]
            fxch st(1)
            fmulp st(1), st(0)
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0xc]
            jmp L0044dd7e
    L0044dd74:
            mov edx, dword ptr [esp + 0xc]
            fstp st(0)
            mov dword ptr [esp + 0xc], edx
    L0044dd7e:
            lea eax, [esp + 0x38]
            lea edi, [esi + 0x78]
            push eax
            push ecx
            push edi
            call BrMatrix34Rotate
            add esp, 0xc
            lea ecx, [esi + 0xa8]
            push edi
            push ecx
            call BrMatrix34LPInverse
            add esp, 8
            lea edx, [esp + 0x44]
            lea eax, [esp + 0x5c]
            push edi
            push edx
            push eax
            call BrMatrix34ApplyV
            add esp, 0xc
            lea ecx, [esp + 0x50]
            lea edx, [esp + 0x68]
            push edi
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esp + 0x68]
            mov ecx, dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x30], ecx
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x74]
            mov eax, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], edx
            mov dword ptr [esp + 0x40], eax
            faddp st(1), st(0)
            add esp, 0xc
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x40
            jne L0044e35d
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x40
            jne L0044e35d
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x30]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(4)
            fchs
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589de4]
            fnstsw ax
            test ah, 0x41
            jne L0044dea1
            fdivr qword ptr [gMatchDouble_00589de8]
            fld st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L0044deb3
    L0044dea1:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gMatchFloat_00589dc8]
            fld dword ptr [gDrone_render_zero]
    L0044deb3:
            fcom dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x41
            jne L0044dec7
            mov ebx, 1
            jmp L0044decb
    L0044dec7:
            xor ebx, ebx
            fchs
    L0044decb:
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fcomp dword ptr [gMatchFloat_00589e18]
            fnstsw ax
            fadd dword ptr [esp + 0xc]
            test ah, 1
            jne L0044e357
            fxch st(2)
            fsub dword ptr [gMatchFloat_00589e1c]
            fld st(2)
            fdiv st(0), st(2)
            fxch st(1)
            fdivr st(0), st(2)
            fxch st(3)
            fxch st(1)
            fld st(3)
            fmul st(0), st(4)
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fmul st(0), st(4)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589e20]
            fld st(4)
            fxch st(1)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fsub dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fsqrt
            fst dword ptr [esp + 0xc]
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esp + 0x20]
            fstp st(2)
            fstp st(0)
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_00589e24]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 0x41
            jne L0044df69
            fld dword ptr [esp + 0x1c]
            fsqrt
            fmul dword ptr [gMatchFloat_00589e28]
            fstp dword ptr [esi + 0x6c]
    L0044df69:
            fld dword ptr [esi + 0x6c]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_00589e24]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0044df92
            fld dword ptr [esp + 0x14]
            fsqrt
            fmul dword ptr [gMatchFloat_00589e28]
            fstp dword ptr [esi + 0x6c]
    L0044df92:
            fmul dword ptr [esi + 0x6c]
            fst dword ptr [esi + 0x68]
            fld dword ptr [esp + 0x30]
            test ebx, ebx
            je L0044dfcd
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esi + 0x6c]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esi + 0x54]
            fxch st(1)
            fmul dword ptr [esi + 0x6c]
            fxch st(1)
            fmul dword ptr [esi + 0x68]
            faddp st(1), st(0)
            fstp dword ptr [esi + 0x58]
            jmp L0044dffa
    L0044dfcd:
            fld dword ptr [esp + 0x34]
            fmul st(0), st(2)
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esi + 0x6c]
            faddp st(1), st(0)
            fstp dword ptr [esi + 0x54]
            fld dword ptr [esi + 0x68]
            fxch st(1)
            fmul dword ptr [esi + 0x6c]
            fxch st(1)
            fchs
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esi + 0x58]
            fstp st(0)
    L0044dffa:
            fld dword ptr [esp + 0x14]
            fsqrt
            fld dword ptr [esi + 0x58]
            fld dword ptr [esi + 0x54]
            fdiv st(0), st(2)
            fxch st(1)
            fdiv st(0), st(2)
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x64]
            fxch st(3)
            fstp dword ptr [esi + 0x54]
            fxch st(1)
            fstp dword ptr [esi + 0x58]
            fld dword ptr [esi + 0x54]
            fld dword ptr [esi + 0x58]
            fxch st(2)
            fsub dword ptr [esi + 0x54]
            fxch st(3)
            fsub dword ptr [esi + 0x58]
            fxch st(1)
            fchs
            fxch st(2)
            fchs
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [esp + 0x34]
            fld dword ptr [esi + 0x54]
            fld dword ptr [esi + 0x58]
            fxch st(3)
            fstp st(4)
            fld st(3)
            fld st(2)
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul st(0), st(6)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fxch st(5)
            fst dword ptr [esp + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fsin
            mov byte ptr [esi + 0xd8], bl
            fxch st(5)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(1), st(0)
            fxch st(2)
            fsqrt
            fxch st(2)
            fsqrt
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [gMatchFloat_00589e2c]
            fxch st(3)
            fst dword ptr [esp + 0x2c]
            fxch st(3)
            fsubr dword ptr [gMatchFloat_00589dc8]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchFloat_00589de4]
            fld dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x70]
            fxch st(2)
            fmulp st(4), st(0)
            fnstsw ax
            fsub dword ptr [esi + 0x54]
            fxch st(1)
            fsub dword ptr [esi + 0x58]
            fld dword ptr [esi + 0x68]
            fxch st(4)
            fst dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esi + 0xe8]
            test ah, 0x41
            fstp dword ptr [esi + 0x70]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            jne L0044e125
            fld dword ptr [esp + 0x20]
            fdivr qword ptr [gMatchDouble_00589de8]
            fld st(0)
            fmulp st(3), st(0)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            jmp L0044e137
    L0044e125:
            fstp st(0)
            fstp st(0)
            fld dword ptr [gMatchFloat_00589dc8]
            mov dword ptr [esp + 0x24], 0
    L0044e137:
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fadd dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x6c]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0xc]
            fld qword ptr [gMatchDouble_00589e30]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x1c], ecx
            fdiv dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp st(3)
            fld st(2)
            fxch st(1)
            fcompp
            fadd dword ptr [esp + 0x34]
            fnstsw ax
            test ah, 0x41
            fstp dword ptr [esp + 0x24]
            jne L0044e199
            fld qword ptr [gMatchDouble_00589e30]
            jmp L0044e19b
    L0044e199:
            fld st(0)
    L0044e19b:
            fld qword ptr [gMatchDouble_00589de8]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0044e1b6
            fstp st(0)
            fld qword ptr [gMatchDouble_00589de8]
            jmp L0044e1cd
    L0044e1b6:
            fld st(0)
            fcomp qword ptr [gMatchDouble_00589e30]
            fnstsw ax
            test ah, 1
            je L0044e1cd
            fstp st(0)
            fld qword ptr [gMatchDouble_00589e30]
    L0044e1cd:
            fst dword ptr [esp + 0x2c]
            call _CIacos
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            fld st(0)
            test ah, 1
            fstp dword ptr [esi + 0x5c]
            je L0044e1f7
            fsubr qword ptr [gMatchDouble_00589e38]
            fstp dword ptr [esi + 0x5c]
            jmp L0044e1f9
    L0044e1f7:
            fstp st(0)
    L0044e1f9:
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [esp + 0x34]
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589de4]
            fnstsw ax
            test ah, 0x41
            jne L0044e23c
            fdivr qword ptr [gMatchDouble_00589de8]
            fld st(0)
            fmulp st(3), st(0)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            jmp L0044e250
    L0044e23c:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gMatchFloat_00589dc8]
            mov dword ptr [esp + 0x24], 0
    L0044e250:
            fmul dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x6c]
            fxch st(1)
            fadd dword ptr [esp + 0x30]
            fld qword ptr [gMatchDouble_00589e30]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x1c], edx
            fdiv dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fld st(2)
            fxch st(1)
            fcompp
            fadd dword ptr [esp + 0x34]
            fnstsw ax
            test ah, 0x41
            fstp dword ptr [esp + 0x24]
            jne L0044e2a1
            fld qword ptr [gMatchDouble_00589e30]
            jmp L0044e2a3
    L0044e2a1:
            fld st(0)
    L0044e2a3:
            fld qword ptr [gMatchDouble_00589de8]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0044e2be
            fstp st(0)
            fld qword ptr [gMatchDouble_00589de8]
            jmp L0044e2d5
    L0044e2be:
            fld st(0)
            fcomp qword ptr [gMatchDouble_00589e30]
            fnstsw ax
            test ah, 1
            je L0044e2d5
            fstp st(0)
            fld qword ptr [gMatchDouble_00589e30]
    L0044e2d5:
            fst dword ptr [esp + 0x2c]
            call _CIacos
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            fld st(0)
            test ah, 1
            fstp dword ptr [esi + 0x64]
            je L0044e2ff
            fsubr qword ptr [gMatchDouble_00589e38]
            fstp dword ptr [esi + 0x64]
            jmp L0044e301
    L0044e2ff:
            fstp st(0)
    L0044e301:
            fld dword ptr [esi + 0x64]
            fcomp dword ptr [esi + 0x5c]
            test ebx, ebx
            fnstsw ax
            je L0044e32a
            test ah, 1
            je L0044e345
            fld dword ptr [esi + 0x64]
    L0044e315:
            fsub qword ptr [gMatchDouble_00589e40]
            fcom dword ptr [esi + 0x5c]
            fnstsw ax
            test ah, 1
            jne L0044e315
            fstp dword ptr [esi + 0x64]
            jmp L0044e345
    L0044e32a:
            test ah, 0x41
            jne L0044e345
    L0044e32f:
            fld dword ptr [esi + 0x5c]
            fsub qword ptr [gMatchDouble_00589e40]
            fcom dword ptr [esi + 0x64]
            fstp dword ptr [esi + 0x5c]
            fnstsw ax
            test ah, 1
            jne L0044e32f
    L0044e345:
            mov eax, dword ptr [esi + 0x5c]
            mov dword ptr [esi + 0xdc], 1
            mov dword ptr [esi + 0x60], eax
            jmp L0044e377
    L0044e357:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L0044e35d:
            mov dword ptr [esi + 0x68], 0x447a0000
            mov dword ptr [esi + 0x6c], 0
            jmp L0044e377
    L0044e36d:
            mov dword ptr [esi + 0x68], 0x447a0000
            mov dword ptr [esi + 0x6c], eax
    L0044e377:
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 0x18]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 1
            je L0044e3d7
            fld dword ptr [esi + 0x68]
            fmul dword ptr [gMatchFloat_00589dd0]
            fst dword ptr [esi + 0x50]
            fld dword ptr [ecx + 0x1c]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0044e3a7
            fld dword ptr [ecx + 0x1c]
            jmp L0044e3a9
    L0044e3a7:
            fld st(0)
    L0044e3a9:
            fld dword ptr [ecx + 0x20]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0044e3c1
            fstp st(0)
            fld dword ptr [ecx + 0x20]
            fstp dword ptr [esi + 0x50]
            jmp L0044e3dd
    L0044e3c1:
            fld dword ptr [ecx + 0x1c]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0044e3d2
            fstp st(0)
            fld dword ptr [ecx + 0x1c]
    L0044e3d2:
            fstp dword ptr [esi + 0x50]
            jmp L0044e3dd
    L0044e3d7:
            mov ecx, dword ptr [ecx + 0x18]
            mov dword ptr [esi + 0x50], ecx
    L0044e3dd:
            mov edx, dword ptr [esi + 0x10]
            fld dword ptr [esi + 0x68]
            movsx eax, word ptr [esi + 0xc]
            push edx
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push eax
            push offset gMatchFloat_00594c58
            call DoNotDprintf
            add esp, 0x14
            pop edi
            pop esi
            pop ebx
            add esp, 0x68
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
            nop
            nop
    }
}
