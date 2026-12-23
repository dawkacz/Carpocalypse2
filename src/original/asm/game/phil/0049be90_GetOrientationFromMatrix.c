/* Original assembly of GetOrientationFromMatrix. phil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049be90
void C2_NAKED C2_HOOK_FASTCALL GetOrientationFromMatrix(tU16* pOrientation, const br_matrix34* pMatrix) {
    __asm {
            sub esp, 0x10
            lea eax, [esp]
            push esi
            push edx
            mov esi, ecx
            push eax
            call BrMatrix34ToQuat
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [gFLOAT_0058a3f8]
            add esp, 8
            fnstsw ax
            test ah, 0x41
            jne L0049bec1
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049bec1:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049bed6
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049bed6:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            fld dword ptr [esp + 8]
            fcomp dword ptr [gFLOAT_0058a3f8]
            fld dword ptr [esp + 8]
            mov word ptr [esi], ax
            fnstsw ax
            test ah, 0x41
            jne L0049bf13
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049bf13:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049bf28
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049bf28:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [gFLOAT_0058a3f8]
            fld dword ptr [esp + 0xc]
            mov word ptr [esi + 2], ax
            fnstsw ax
            test ah, 0x41
            jne L0049bf66
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049bf66:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049bf7b
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049bf7b:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058a3f8]
            fld dword ptr [esp + 0x10]
            mov word ptr [esi + 4], ax
            fnstsw ax
            test ah, 0x41
            jne L0049bfb9
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049bfb9:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049bfce
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049bfce:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            mov word ptr [esi + 6], ax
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
    }
}
