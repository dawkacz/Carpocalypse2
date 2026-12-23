/* Original assembly of InterpolateSingleObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c2670
void C2_NAKED C2_HOOK_FAKE_THISCALL InterpolateSingleObject(tPhysics_object* pObject, float pDt) {
    __asm {
            sub esp, 0x1c
            push esi
            mov esi, ecx
            mov al, byte ptr [esi + 0xec]
            test al, al
            jne L004c27b7
            fld dword ptr [esi + 0x1c0]
            fld dword ptr [esi + 0x1c4]
            fld dword ptr [esi + 0x1c8]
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
            fld dword ptr [esi + 0x1c0]
            fld dword ptr [esi + 0x1c4]
            fxch st(4)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x1c8]
            fxch st(2)
            fsqrt
            fst dword ptr [esp + 4]
            fstp dword ptr [esp + 4]
            fdiv dword ptr [esp + 4]
            fxch st(3)
            fdiv dword ptr [esp + 4]
            fxch st(1)
            fdiv dword ptr [esp + 4]
            fld dword ptr [esp + 4]
            fmul dword ptr [esp + 0x24]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fabs
            fst dword ptr [esp + 4]
            _emit 0xdc
        _emit 0x1d
        _emit 0x70
        _emit 0xa8
        _emit 0x58
        _emit 0x00
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004c27b7
            mov eax, dword ptr [esi]
            push edi
            add eax, 0x2c
            lea edi, [esi + 0x14]
            push eax
            lea ecx, [esp + 0x10]
            push edi
            push ecx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            fld dword ptr [esp + 0xc]
            fadd dword ptr [eax + 0x50]
            lea edx, [esp + 0x18]
            push edx
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            fld dword ptr [esp + 0x2c]
            fmul qword ptr [gDOUBLE_0058a770]
            call _ftol
            push eax
            mov eax, dword ptr [esi]
            add eax, 0x2c
            push eax
            call BrMatrix34PreRotate
            mov ecx, dword ptr [esi]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0xc]
            push ecx
            push edi
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            fld dword ptr [eax + 0x50]
            fsub dword ptr [esp + 0xc]
            pop edi
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esp + 0xc]
            fstp dword ptr [eax + 0x54]
            mov esi, dword ptr [esi]
            fld dword ptr [esi + 0x58]
            fsub dword ptr [esp + 0x10]
            fstp dword ptr [esi + 0x58]
    L004c27b7:
            pop esi
            add esp, 0x1c
            ret 4
            nop
            nop
    }
}
