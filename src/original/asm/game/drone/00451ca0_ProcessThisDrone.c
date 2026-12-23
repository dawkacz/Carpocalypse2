/* Original assembly of ProcessThisDrone. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00451ca0
void C2_NAKED C2_HOOK_FASTCALL ProcessThisDrone(int pIndex) {
    __asm {
            push ecx
            mov eax, ecx
            mov edx, dword ptr [gDrone_specs]
            shl eax, 5
            sub eax, ecx
            push esi
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [edx + ecx*8 + 0xec]
            lea esi, [edx + ecx*8]
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esi + 0x24], ecx
            mov edx, dword ptr [eax + 0x54]
            mov ecx, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x28], edx
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esi + 0x2c], eax
            mov eax, dword ptr [ecx*4 + gDrone_state_functions]
            test eax, eax
            je L00451ce8
            mov edx, 1
            mov ecx, esi
            call eax
    L00451ce8:
            mov al, byte ptr [esi + 0x45]
            test al, al
            je L00451cf6
            mov ecx, esi
            call DoDroneFunkyGroovyThings
    L00451cf6:
            mov ecx, dword ptr [esi + 0xec]
            mov al, byte ptr [esi + 0x44]
            test al, al
            fld dword ptr [ecx + 0x50]
            fsub dword ptr [esi + 0x24]
            fstp dword ptr [esi + 0x18]
            fld dword ptr [ecx + 0x54]
            fsub dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x1c]
            fld dword ptr [ecx + 0x58]
            fsub dword ptr [esi + 0x2c]
            fstp dword ptr [esp + 4]
            mov edx, dword ptr [esp + 4]
            mov dword ptr [esi + 0x20], edx
            je L00451dc6
            fld dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x30]
            fld dword ptr [esi + 0x18c]
            fld dword ptr [ecx + 0x2c]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 0x34]
            fxch st(1)
            fmul dword ptr [esi + 0x184]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589e64]
            fnstsw ax
            test ah, 1
            jne L00451e0b
            fld dword ptr [esi + 0x190]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [esi + 0x194]
            fld dword ptr [ecx + 0x3c]
            fld dword ptr [esi + 0x198]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x40]
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589e64]
            fnstsw ax
            test ah, 1
            jne L00451e0b
            fld dword ptr [esi + 0x19c]
            fld dword ptr [ecx + 0x44]
            fld dword ptr [esi + 0x1a0]
            fld dword ptr [ecx + 0x48]
            fld dword ptr [esi + 0x1a4]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x4c]
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589e64]
            fnstsw ax
            test ah, 1
            jne L00451e0b
    L00451dc6:
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esp + 4]
            fxch st(2)
            fst dword ptr [esp + 4]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fst dword ptr [esp + 4]
            fcomp qword ptr [gMatchDouble_00589de8]
            fnstsw ax
            test ah, 0x41
            jne L00451e42
    L00451e0b:
            add ecx, 0x2c
            lea eax, [esi + 0x184]
            push ecx
            push eax
            call BrMatrix34Copy
            mov ecx, dword ptr [esi + 0x38]
            mov edx, dword ptr [esi]
            mov eax, dword ptr [gFrame]
            add esp, 8
            fld dword ptr [esp + 4]
            push ecx
            push edx
            push eax
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_0059517c
            call DoNotDprintf
            add esp, 0x18
    L00451e42:
            fld dword ptr [esi + 0x18]
            fdiv dword ptr [gDrone_delta_time]
            fstp dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fdiv dword ptr [gDrone_delta_time]
            fstp dword ptr [esi + 0x1c]
            fld dword ptr [esi + 0x20]
            fdiv dword ptr [gDrone_delta_time]
            fstp dword ptr [esi + 0x20]
            pop esi
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
