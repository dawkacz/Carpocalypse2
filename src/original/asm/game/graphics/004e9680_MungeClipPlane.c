/* Original assembly of MungeClipPlane. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e9680
void C2_NAKED C2_HOOK_FASTCALL MungeClipPlane(br_vector3* pLight, tCar_spec* pCar, br_vector3* p1, br_vector3* p2, br_vector3* pOffset) {
    __asm {
            sub esp, 0x30
            push ebx
            push ebp
            mov ebp, edx
            push esi
            push edi
            mov edi, dword ptr [esp + 0x44]
            mov edx, dword ptr [ebp + 0x10]
            lea eax, [esp + 0x28]
            add edx, 0x2c
            mov esi, ecx
            push edx
            push edi
            push eax
            call BrMatrix34ApplyP
            mov eax, dword ptr [ebp + 0x10]
            mov ebx, dword ptr [esp + 0x54]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x34]
            push eax
            push ebx
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [ebx + 8]
            fld dword ptr [ebx + 4]
            fsub dword ptr [edi + 4]
            fxch st(1)
            fsub dword ptr [edi + 8]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x03
            _emit 0xd8
        _emit 0x27
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fld st(3)
            fld dword ptr [esp + 0x2c]
            fxch st(4)
            fstp dword ptr [esp + 0x28]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            _emit 0xd8
        _emit 0x0e
            fxch st(5)
            fabs
            fxch st(3)
            _emit 0xd8
        _emit 0x0e
            fxch st(3)
            fcomp qword ptr [gMatchDouble_0058ae08]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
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
            je L004e9766
            fld dword ptr [esp + 0x14]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            je L004e9766
            fld dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gMatchDouble_0058ae08]
            fnstsw ax
            test ah, 1
            jne L004e9928
    L004e9766:
            fld dword ptr [edi + 4]
            mov eax, dword ptr [esp + 0x4c]
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [edi + 8]
            fsub dword ptr [eax + 8]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058ae00]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004e97d3
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004e97d3:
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
            jne L004e9834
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
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            jmp L004e984e
    L004e9834:
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0x3f800000
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L004e984e:
            mov edx, dword ptr [ebp + 0x10]
            lea eax, [esp + 0x1c]
            add edx, 0x2c
            lea ecx, [esp + 0x10]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x3c]
            mov edx, dword ptr [gShadow_clip_plane_count]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [esp + 0x3c]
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
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(2), st(0)
            mov edx, dword ptr [gShadow_clip_plane_count]
            mov eax, dword ptr [edx*8 + gShadow_clip_planes]
            faddp st(2), st(0)
            mov ecx, dword ptr [eax + 0x5c]
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fchs
            fstp dword ptr [ecx + 0xc]
            mov eax, dword ptr [gShadow_clip_plane_count]
            fstp dword ptr [eax*8 + gShadow_clip_planes+0x4]
            inc eax
            fstp st(0)
            mov dword ptr [gShadow_clip_plane_count], eax
    L004e9928:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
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
            nop
    }
}
