/* Original assembly of TestAutoSpecialVolume. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ff5d0
void C2_NAKED C2_HOOK_FASTCALL TestAutoSpecialVolume(tPhysics_object* pObject) {
    __asm {
            sub esp, 0x3c
            _emit 0xd9
        _emit 0x05
        _emit 0x44
        _emit 0xb1
        _emit 0x58
        _emit 0x00
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov edi, 3
            lea ebx, [esi + 0x8c]
            lea ebp, [esi + 0x3c]
            mov edx, ebp
            lea ecx, [ebx + 4]
            mov eax, ecx
    L004ff5f4:
            _emit 0xd9
        _emit 0x00
            fld dword ptr [esi + 0x248]
            fld dword ptr [eax - 4]
            fld dword ptr [esi + 0x244]
            fld dword ptr [eax + 4]
            fxch st(3)
            fmulp st(4), st(0)
            add eax, 0xc
            add edx, 4
            fmulp st(1), st(0)
            dec edi
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x24c]
            faddp st(1), st(0)
            fmul dword ptr [edx - 4]
            faddp st(1), st(0)
            jne L004ff5f4
            fld dword ptr [ebx + 0x2c]
            fld dword ptr [esi + 0x24c]
            fld dword ptr [ebx + 0x28]
            fld dword ptr [esi + 0x248]
            fld dword ptr [ebx + 0x24]
            fxch st(3)
            fmulp st(4), st(0)
            mov edx, ebp
            mov edi, 3
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x244]
            faddp st(1), st(0)
            faddp st(1), st(0)
            fld st(0)
    L004ff656:
            fld dword ptr [ecx - 4]
            fld dword ptr [esi + 0x244]
            fld dword ptr [ecx + 4]
            fld dword ptr [esi + 0x24c]
            _emit 0xd9
        _emit 0x01
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x248]
            fld dword ptr [edx + 0xc]
            _emit 0xd8
        _emit 0x22
            fxch st(1)
            faddp st(2), st(0)
            fmulp st(1), st(0)
            fst dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0x44
        _emit 0xb1
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L004ff69a
            fadd dword ptr [esp + 0x10]
            jmp L004ff6a0
    L004ff69a:
            fld dword ptr [esp + 0x10]
            faddp st(2), st(0)
    L004ff6a0:
            add edx, 4
            add ecx, 0xc
            dec edi
            jne L004ff656
            fcom dword ptr [esi + 0x250]
            fnstsw ax
            test ah, 1
            jne L004ff6d6
            fstp st(0)
            fstp st(0)
            mov dword ptr [esi + 0x25c], 0
            mov dword ptr [esi + 0x254], 0x3f800000
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
    L004ff6d6:
            fld st(1)
            fsub qword ptr [gMatchDouble_0058b160]
            fld dword ptr [esi + 0x250]
            fcompp
            fnstsw ax
            test ah, 1
            je L004ff707
            fld dword ptr [esi + 0x250]
            fsub st(0), st(1)
            fxch st(2)
            fsub st(0), st(1)
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esi + 0x254]
            fstp st(0)
            jmp L004ff715
    L004ff707:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esi + 0x254], 0x3f800000
    L004ff715:
            mov eax, dword ptr [esi + 0x25c]
            test eax, eax
            jne L004ff8c5
            mov eax, dword ptr [gDefault_water_spec_vol_real]
            test eax, eax
            mov dword ptr [esp + 0x18], eax
            je L004ff8b1
            push ebx
            lea eax, [esp + 0x2c]
            push ebp
            push eax
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x3c]
            fst dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x44], ecx
            mov dword ptr [esp + 0x48], edx
            add esp, 0xc
            lea ecx, [ebx + 8]
            mov edx, ebp
            mov edi, 3
    L004ff765:
            fld dword ptr [edx + 0xc]
            _emit 0xd8
        _emit 0x22
            fld dword ptr [ecx - 8]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx - 4]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x24c]
            fxch st(4)
            fmul st(0), st(5)
            fld dword ptr [esi + 0x248]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x1d
        _emit 0x44
        _emit 0xb1
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004ff7f3
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fadd dword ptr [esp + 0x20]
            fxch st(2)
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
            jmp L004ff821
    L004ff7f3:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fadd dword ptr [esp + 0x20]
            fxch st(2)
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
    L004ff821:
            add edx, 4
            add ecx, 0xc
            dec edi
            jne L004ff765
            fst dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fsub st(0), st(1)
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            fld dword ptr [esp + 0x2c]
            fsub dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x30]
            fsub dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x48]
            call DisablePlingMaterials
            lea eax, [esp + 0x10]
            lea ecx, [esp + 0x1c]
            push esi
            push eax
            push ecx
            lea edx, [esp + 0x4c]
            lea ecx, [esp + 0x40]
            call RayCastInBox
            call EnablePlingMaterials
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x1c]
            push esi
            push edx
            push eax
            lea edx, [esp + 0x4c]
            lea ecx, [esp + 0x40]
            call RayCastInBox
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            je L004ff8b1
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [esi + 0x25c], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
    L004ff8b1:
            mov dword ptr [esi + 0x254], 0x3f800000
            mov dword ptr [esi + 0x25c], 0
    L004ff8c5:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
            nop
            nop
            nop
    }
}
