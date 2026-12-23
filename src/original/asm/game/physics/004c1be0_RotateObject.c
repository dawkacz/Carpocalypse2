/* Original assembly of RotateObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c1be0
void C2_NAKED C2_HOOK_FAKE_THISCALL RotateObject(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time) {
    __asm {
            sub esp, 0x6c
            push ebx
            push esi
            mov esi, ecx
            push edi
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x7c]
            fxch st(4)
            faddp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x7c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            mov eax, dword ptr [esi + 0x74]
            mov ecx, dword ptr [esi + 0x78]
            mov edx, dword ptr [esi + 0x7c]
            mov dword ptr [esi + 0x1c0], eax
            fmulp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            mov dword ptr [esi + 0x1c4], ecx
            mov dword ptr [esi + 0x1c8], edx
            fstp st(0)
            fld dword ptr [esp + 0xc]
            fcomp qword ptr [gDOUBLE_0058a860]
            fnstsw ax
            test ah, 1
            jne L004c1efe
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [gFLOAT_0058a868]
            fnstsw ax
            test ah, 0x41
            jne L004c1e9d
            fld dword ptr [esp + 0xc]
            fmul dword ptr [gFLOAT_0058a86c]
            fsqrt
            call _ftol
            mov ebx, eax
            xor edi, edi
            inc ebx
            mov dword ptr [esp + 0xc], ebx
            fild dword ptr [esp + 0xc]
            test ebx, ebx
            fdivr dword ptr [esp + 0x7c]
            fstp dword ptr [esp + 0x7c]
            jle L004c1ea9
    L004c1c9e:
            cmp edi, 0x190
            jge L004c1ea9
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fxch st(4)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fsqrt
            lea eax, [esp + 0x24]
            push eax
            fst dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fxch st(3)
            fdiv dword ptr [esp + 0x10]
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x80]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fxch st(6)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fmul dword ptr [esi + 8]
            fxch st(5)
            fmul dword ptr [esi + 0xc]
            fxch st(3)
            fmul dword ptr [esi + 0x7c]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fmul qword ptr [gDOUBLE_0058a770]
            fxch st(4)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            call _ftol
            shr ax, 1
            lea ecx, [esp + 0x4c]
            push eax
            push ecx
            fstp st(0)
            call BrMatrix34Rotate
            add esp, 0xc
            lea edx, [esp + 0x48]
            lea eax, [esp + 0x3c]
            lea ecx, [esp + 0x30]
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fdiv dword ptr [esi + 8]
            fxch st(1)
            add esp, 0xc
            lea edx, [esp + 0x24]
            push edx
            fdiv dword ptr [esi + 0xc]
            fxch st(2)
            fdiv dword ptr [esi + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld st(0)
            fmul st(0), st(1)
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x80]
            fmul qword ptr [gDOUBLE_0058a770]
            call _ftol
            push eax
            lea eax, [esp + 0x50]
            push eax
            call BrMatrix34Rotate
            fld dword ptr [esi + 0x1c]
            add esp, 0xc
            fchs
            push ecx
            fstp dword ptr [esp]
            fld dword ptr [esi + 0x18]
            push ecx
            fchs
            fstp dword ptr [esp]
            fld dword ptr [esi + 0x14]
            push ecx
            lea ecx, [esp + 0x54]
            fchs
            fstp dword ptr [esp]
            push ecx
            call BrMatrix34PreTranslate
            mov edx, dword ptr [esi + 0x1c]
            mov eax, dword ptr [esi + 0x18]
            mov ecx, dword ptr [esi + 0x14]
            add esp, 0x10
            push edx
            push eax
            lea edx, [esp + 0x50]
            push ecx
            push edx
            call BrMatrix34PostTranslate
            mov ecx, dword ptr [esi]
            add esp, 0x10
            lea eax, [esp + 0x48]
            add ecx, 0x2c
            push eax
            push ecx
            call BrMatrix34Pre
            add esp, 8
            lea edx, [esp + 0x48]
            lea eax, [esp + 0x3c]
            push edx
            lea ecx, [esp + 0x34]
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x3c]
            fdiv dword ptr [esi + 8]
            add esp, 0xc
            inc edi
            cmp edi, ebx
            fstp dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x34]
            fdiv dword ptr [esi + 0xc]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x38]
            fdiv dword ptr [esi + 0x10]
            fstp dword ptr [esi + 0x7c]
            jl L004c1c9e
            jmp L004c1ea9
    L004c1e9d:
            mov edx, dword ptr [esp + 0x7c]
            mov ecx, esi
            push edx
            call RotateObjectFirstOrderRigid
    L004c1ea9:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004c1efe
            mov edx, dword ptr [esi]
            lea ecx, [esp + 0x10]
            add edx, 0x2c
            call GetOrientationFromMatrix
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x50]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [esp + 0x30], ecx
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x38], ecx
            lea edx, [esp + 0x10]
            lea ecx, [eax + 0x2c]
            call GetMatrixFromOrientation
            mov edx, dword ptr [esi]
            mov eax, dword ptr [esp + 0x30]
            mov dword ptr [edx + 0x50], eax
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esp + 0x34]
            mov dword ptr [ecx + 0x54], edx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x38]
            mov dword ptr [eax + 0x58], ecx
    L004c1efe:
            pop edi
            pop esi
            pop ebx
            add esp, 0x6c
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
