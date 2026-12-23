/* Original assembly of PedPreCollisionStuff. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d6880
void C2_NAKED C2_HOOK_FASTCALL PedPreCollisionStuff(void) {
    __asm {
            sub esp, 0x10
            push esi
            call PHILGetFirstObject
            mov esi, eax
            test esi, esi
            je L004d699d
            push ebx
            mov bl, 5
    L004d6896:
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L004d698b
            cmp byte ptr [esi + 0x238], bl
            jne L004d698b
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x74]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_0058ab98]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp st(0)
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x78]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_0058ab98]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            lea edx, [esp + 0xc]
            mov ecx, esi
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fmul qword ptr [gDouble_0058ab98]
            fmul dword ptr [esi + 0x7c]
            fstp dword ptr [esp + 0x14]
            call ApplyWaterOmegaBrake
    L004d698b:
            mov ecx, esi
            call PHILGetNextObject
            mov esi, eax
            test esi, esi
            jne L004d6896
            pop ebx
    L004d699d:
            pop esi
            add esp, 0x10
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
            nop
    }
}
