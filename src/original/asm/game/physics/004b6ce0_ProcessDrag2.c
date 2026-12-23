/* Original assembly of ProcessDrag2. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b6ce0
void C2_NAKED C2_HOOK_FASTCALL ProcessDrag2(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, float pDrag, int pObject_info_flags, tSpecial_volume* pSpecial_volume) {
    __asm {
    L004b6ce0:
            sub esp, 0x10
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_0058a728]
            push ebx
            mov ebx, dword ptr [esp + 0x1c]
            push ebp
            mov ebp, ecx
            xor ecx, ecx
            push esi
            fstp dword ptr [esp + 0xc]
            test bl, 8
            push edi
            mov esi, edx
            je L004b6d08
            mov ecx, dword ptr [esp + 0x2c]
    L004b6d08:
            test ecx, ecx
            je L004b6d5b
            fld dword ptr [ebp + 0x14]
            _emit 0xd8
        _emit 0x1d
        _emit 0x00
        _emit 0xa7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            jne L004b6d47
            fld dword ptr [ecx + 0x8c]
            _emit 0xdc
        _emit 0x1d
        _emit 0x20
        _emit 0xa7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L004b6d47
            fld dword ptr [esi + 0x254]
            fmul dword ptr [ecx + 0x8c]
            fmul dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_0058a730]
            jmp L004b6d57
    L004b6d47:
            fld dword ptr [ecx + 0x8c]
            fmul dword ptr [esi + 0x254]
            fmul dword ptr [esp + 0x10]
    L004b6d57:
            fstp dword ptr [esp + 0x10]
    L004b6d5b:
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            lea ecx, [esi + 0x68]
            lea edx, [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fld dword ptr [esi + 4]
            fxch st(4)
            faddp st(2), st(0)
            _emit 0xd9
        _emit 0x01
            fld dword ptr [esi + 0x6c]
            fxch st(3)
            fsqrt
            fst dword ptr [esp + 0x28]
            fxch st(2)
            fmulp st(2), st(0)
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058a738]
            fxch st(5)
            fdivp st(5), st(0)
            fxch st(4)
            fstp qword ptr [esp + 0x14]
            fxch st(3)
            fmul qword ptr [esp + 0x14]
            fxch st(1)
            fmul qword ptr [esp + 0x14]
            fxch st(3)
            fmul qword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            call DRVector3Diminish
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fxch st(4)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            lea edx, [esp + 0x14]
            mov ecx, esi
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x10]
            fstp st(2)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x7c]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            call ApplyWaterOmegaBrake
            mov esi, dword ptr [esi + 0x224]
            test esi, esi
            je L004b6e78
            mov edi, dword ptr [esp + 0x24]
    L004b6e5e:
            mov eax, dword ptr [esp + 0x2c]
            mov edx, esi
            push eax
            push ebx
            push edi
            mov ecx, ebp
            call L004b6ce0
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004b6e5e
    L004b6e78:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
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
