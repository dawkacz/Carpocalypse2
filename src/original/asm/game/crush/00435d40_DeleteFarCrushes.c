/* Original assembly of DeleteFarCrushes. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00435d40
void C2_NAKED C2_HOOK_FASTCALL DeleteFarCrushes(tCar_spec* pCar) {
    __asm {
            sub esp, 0x1c
            push esi
            push edi
            mov edi, ecx
            push 0x40c90fdb
            push 0
            mov esi, dword ptr [edi + 8]
            add esi, 0x24
            call FRandomBetween
            fld st(0)
            fsin
            xor edx, edx
            lea eax, [esp + 0x14]
            mov dword ptr [esp + 0x10], edx
            lea ecx, [esp + 8]
            push eax
            push 0
            push ecx
            mov ecx, edi
            fxch st(1)
            fcos
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0xc]
            fadd dword ptr [esi]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            call SplitCheck
            test eax, eax
            je L00435dc6
            push 0
            lea edx, [esp + 0x18]
            mov ecx, edi
            call FUN_0042e2e0
    L00435dc6:
            pop edi
            pop esi
            add esp, 0x1c
            ret
            nop
            nop
            nop
            nop
    }
}
