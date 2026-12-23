/* Original assembly of GetMatrixFromOrientation. phil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049c000
void C2_NAKED C2_HOOK_FASTCALL GetMatrixFromOrientation(br_matrix34* pMatrix, const tU16* pOrientation) {
    __asm {
            sub esp, 0x1c
            xor eax, eax
            push esi
            mov ax, word ptr [edx]
            push edi
            xor edi, edi
            mov dword ptr [esp + 8], eax
            mov di, word ptr [edx + 2]
            xor eax, eax
            mov ax, word ptr [edx + 4]
            mov dword ptr [esp + 0xc], edi
            fild dword ptr [esp + 8]
            fild dword ptr [esp + 0xc]
            xor edi, edi
            mov dword ptr [esp + 0x10], eax
            mov di, word ptr [edx + 6]
            lea esi, [esp + 0x14]
            fild dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], edi
            lea edx, [esp + 0x14]
            fild dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            push esi
            push edx
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            mov esi, ecx
            call BrQuatNormalise
            add esp, 8
            lea eax, [esp + 0x14]
            push eax
            push esi
            call BrQuatToMatrix34
            add esp, 8
            pop edi
            pop esi
            add esp, 0x1c
            ret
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
