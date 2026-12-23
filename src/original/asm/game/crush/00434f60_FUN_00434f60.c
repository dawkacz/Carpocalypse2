/* Original assembly of FUN_00434f60. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00434f60
void C2_NAKED C2_HOOK_FASTCALL FUN_00434f60(br_vector3* pVec, void* pArg2) {
    __asm {
            sub esp, 0x18
            push esi
            mov esi, ecx
            mov ecx, dword ptr [edx + 0x34]
            push edi
            fld dword ptr [esi + 8]
            mov edi, dword ptr [ecx + 0x74]
            fsub dword ptr [ecx + 0x20]
            test edi, edi
            je L00434f88
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00434f97
            test edi, edi
            jne L00434fc5
    L00434f88:
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            jne L00434fc7
            jmp L00434f99
    L00434f97:
            fstp st(0)
    L00434f99:
            add edx, 4
            lea eax, [esp + 0x14]
            push edx
            push esi
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x28]
            add esp, 0xc
            mov dword ptr [esi], ecx
            mov dword ptr [esi + 4], edx
            mov dword ptr [esi + 8], eax
            pop edi
            pop esi
            add esp, 0x18
            ret
    L00434fc5:
            fstp st(0)
    L00434fc7:
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fsub dword ptr [ecx + 0x24]
            fld dword ptr [esi + 4]
            fsub dword ptr [ecx + 0x28]
            fxch st(2)
            fsub dword ptr [ecx + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            test edi, edi
            fstp dword ptr [esp + 0x1c]
            je L00434fff
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0043501c
    L00434fff:
            test edi, edi
            jne L004350fb
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            jne L004350fb
    L0043501c:
            fld dword ptr [ecx + 0x30]
            fld dword ptr [ecx + 0x34]
            fdivr dword ptr [esp + 0x18]
            fxch st(1)
            fdivr dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x38]
            fdivr dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fld dword ptr [ecx + 0x44]
            fld dword ptr [ecx + 0x50]
            fld dword ptr [ecx + 0x48]
            fld dword ptr [ecx + 0x54]
            fld dword ptr [ecx + 0x4c]
            fxch st(5)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x58]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 8]
            faddp st(3), st(0)
            fld dword ptr [ecx + 0x5c]
            fmul dword ptr [esp + 0xc]
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 8]
            fld dword ptr [ecx + 0x60]
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x64]
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ecx + 0x68]
            fxch st(1)
            faddp st(2), st(0)
            fadd dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x6c]
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x70]
            fadd st(0), st(1)
            fmulp st(2), st(0)
            fstp st(0)
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [esi]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(2)
            fadd dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi]
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
    L004350fb:
            pop edi
            pop esi
            add esp, 0x18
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
            nop
    }
}
