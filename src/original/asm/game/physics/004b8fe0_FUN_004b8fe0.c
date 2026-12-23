/* Original assembly of FUN_004b8fe0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b8fe0
void C2_NAKED C2_HOOK_FAKE_THISCALL FUN_004b8fe0(tPhysics_object* pObject, float pDelta_time) {
    __asm {
            sub esp, 0x28
            push esi
            mov esi, ecx
            mov eax, dword ptr [esi + 0x18c]
            cmp dword ptr [eax], 5
            jne L004b91b9
            lea ecx, [esi + 0x8c]
            add eax, 0x38
            push ecx
            lea edx, [esp + 0x18]
            push eax
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x18c]
            add esp, 0xc
            add ecx, 8
            fld dword ptr [eax + 0x58]
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x50]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            add eax, 0x2c
            lea edx, [esp + 8]
            push eax
            push ecx
            push edx
            fstp dword ptr [esp + 0x10]
            call BrMatrix34ApplyP
            fld dword ptr [esi + 0x17c]
            fsub dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x184]
            fld dword ptr [esi + 0x180]
            fsub dword ptr [esp + 0x18]
            fxch st(1)
            fsub dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            mov eax, dword ptr [esi]
            add esp, 0xc
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0xc]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov eax, dword ptr [esi]
            fld dword ptr [eax + 0x58]
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x50]
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsubr dword ptr [esp + 4]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 8]
            fadd dword ptr [eax + 0x50]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0xc]
            fadd dword ptr [eax + 0x54]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            fld dword ptr [esi + 0x70]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            mov eax, dword ptr [esi]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            mov ecx, dword ptr [esp + 0x30]
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            fxch st(1)
            fstp dword ptr [esi + 0x70]
            fxch st(2)
            mov dword ptr [esi + 0x68], ecx
            fadd dword ptr [eax + 0x50]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fmul dword ptr [esp + 4]
            fxch st(1)
            fadd dword ptr [eax + 0x54]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [eax + 0x54]
            mov esi, dword ptr [esi]
            fadd dword ptr [esi + 0x58]
            fstp dword ptr [esi + 0x58]
            pop esi
            add esp, 0x28
            ret 4
    L004b91b9:
            mov edx, dword ptr [esi]
            add eax, 8
            add edx, 0x2c
            lea ecx, [esp + 8]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esi + 0x17c]
            fsub dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x184]
            fld dword ptr [esi + 0x180]
            fsub dword ptr [esp + 0x18]
            fxch st(1)
            fsub dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            mov eax, dword ptr [esi]
            add esp, 0xc
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0xc]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov esi, dword ptr [esi]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esi + 0x58]
            fstp dword ptr [esi + 0x58]
            pop esi
            add esp, 0x28
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
