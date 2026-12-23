/* Original assembly of FUN_00447ef0. world2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00447ef0
int C2_NAKED C2_HOOK_FASTCALL FUN_00447ef0(br_model* pModel, tU16 pIndex) {
    __asm {
            sub esp, 0x1c
            mov word ptr [esp], dx
            push esi
            mov eax, dword ptr [esp + 4]
            mov edx, dword ptr [ecx + 0xc]
            mov esi, dword ptr [ecx + 8]
            and eax, 0xffff
            push edi
            xor ecx, ecx
            lea edi, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edx + edi*8]
            mov cx, word ptr [edx + edi*8 + 2]
            lea edi, [edx + edi*8]
            xor edx, edx
            mov dx, word ptr [edi + 4]
            lea ecx, [ecx + ecx*4]
            lea edi, [eax + eax*4]
            fld dword ptr [esi + ecx*8]
            fld dword ptr [esi + edi*8]
            fld dword ptr [esi + ecx*8 + 4]
            lea eax, [esi + ecx*8]
            lea ecx, [esi + edi*8]
            lea edx, [edx + edx*4]
            fld dword ptr [eax + 8]
            fld dword ptr [ecx + 4]
            fxch st(3)
            _emit 0xd8
        _emit 0x20
            fstp dword ptr [esp + 0xc]
            fld dword ptr [ecx + 8]
            fxch st(3)
            fsub dword ptr [eax + 4]
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [eax + 8]
            fxch st(3)
            fsub dword ptr [esi + edx*8]
            fxch st(1)
            fsub dword ptr [esi + edx*8 + 4]
            fxch st(2)
            fsub dword ptr [esi + edx*8 + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            lea eax, [esi + edx*8]
            fst dword ptr [esp + 0x18]
            fld st(1)
            fld st(2)
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fsubp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x20]
            fxch st(5)
            fst dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            faddp st(4), st(0)
            fxch st(3)
            fsqrt
            fxch st(1)
            fsubp st(3), st(0)
            fst dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589d20]
            fxch st(1)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00447ff8
            mov eax, 1
            pop edi
            pop esi
            add esp, 0x1c
            ret
    L00447ff8:
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x1c
            ret
    }
}
