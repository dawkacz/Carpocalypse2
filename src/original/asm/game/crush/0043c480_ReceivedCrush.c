/* Original assembly of ReceivedCrush. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043c480
void C2_NAKED C2_HOOK_FASTCALL ReceivedCrush(tU8* pContents) {
    __asm {
            sub esp, 0x94
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ecx, dword ptr [esi + 4]
            call NetCarFromPlayerID
            mov ebp, eax
            xor ebx, ebx
            cmp ebp, ebx
            mov dword ptr [esp + 0x30], ebp
            je L0043c794
            cmp dword ptr [gNet_mode], 2
            je L0043c794
            cmp dword ptr [ebp + 0x1d0], ebx
            jne L0043c794
            cmp dword ptr [gCrush_spam_gate], ebx
            jne L0043c794
            lea edx, [esi + 8]
            lea ecx, [esp + 0x50]
            call ExpandCrush
            mov edi, dword ptr [ebp + 0x18d4]
            mov eax, dword ptr [ebp + 0x10]
            cmp edi, ebx
            mov dword ptr [esp + 0x34], eax
            mov dword ptr [esp + 0x2c], edi
            je L0043c794
            cmp dword ptr [ebp + 0x1b4], ebx
            jne L0043c794
            mov al, byte ptr [edi + 0x4b8]
            test al, al
            jne L0043c794
            fld dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x90]
            fcomp dword ptr [gMax_crush_force]
            lea ecx, [esp + 0x50]
            mov dword ptr [esp + 0x38], ebp
            mov dword ptr [esp + 0x3c], ecx
            fnstsw ax
            test ah, 0x41
            jne L0043c537
            fstp st(0)
            fld dword ptr [gMax_crush_force]
    L0043c537:
            fild dword ptr [esp + 0x50]
            fdivr st(0), st(1)
            fstp dword ptr [esp + 0x40]
            mov al, byte ptr [edi + 0x144]
            test al, al
            fstp st(0)
            je L0043c57e
            mov ecx, 3
            call ARStartPipingSession
            lea ecx, [esp + 0x38]
            xor edx, edx
            push ecx
            mov ecx, dword ptr [ebp + 0xe0c]
            push offset CrushCarModelCbfn
            call DRActorEnumRecurseWithSnart
            call AREndPipingSession
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0043c57e:
            fld dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x98]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x9c]
            fld st(2)
            fcomp dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fnstsw ax
            fstp dword ptr [esp + 0x24]
            test ah, 0x41
            fstp dword ptr [esp + 0x1c]
            jne L0043c5bf
            fstp st(0)
            fld dword ptr [gCrushZero]
    L0043c5bf:
            fld st(0)
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gCrushEps]
            fnstsw ax
            test ah, 1
            jne L0043c768
            fld dword ptr [gCrushZero]
            fdiv dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fabs
            fxch st(2)
            fxch st(2)
            fcomp dword ptr [gCrushSqrtHalf]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            test ah, 0x41
            jne L0043c629
            xor edx, edx
            jmp L0043c646
    L0043c629:
            fld dword ptr [esp + 0x20]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov edx, 1
            fnstsw ax
            test ah, 0x41
            je L0043c646
            mov edx, 2
    L0043c646:
            fld dword ptr [esp + edx*4 + 0x1c]
            fcomp dword ptr [gCrushZero]
            mov dword ptr [esp + 0x10], 1
            fnstsw ax
            test ah, 0x41
            je L0043c663
            mov dword ptr [esp + 0x10], ebx
    L0043c663:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x18], ebx
            xor esi, esi
            lea ebp, [edi + 0xbc]
            lea eax, [eax + edx*2]
            mov ebx, dword ptr [edi + eax*4 + 0xa4]
            test ebx, ebx
            jle L0043c6bd
    L0043c681:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            lea eax, [esi + edx*8]
            je L0043c6a0
            fld dword ptr [ebp + eax*4 + 0x10]
            fcomp dword ptr [esp + edx*4 + 0x84]
            fnstsw ax
            test ah, 0x41
            je L0043c6b9
            jmp L0043c6b2
    L0043c6a0:
            fld dword ptr [ebp + eax*4]
            fcomp dword ptr [esp + edx*4 + 0x84]
            fnstsw ax
            test ah, 1
            jne L0043c6b9
    L0043c6b2:
            inc esi
            cmp esi, ebx
            jl L0043c681
            jmp L0043c6bd
    L0043c6b9:
            mov dword ptr [esp + 0x18], esi
    L0043c6bd:
            mov eax, dword ptr [edi]
            xor esi, esi
            cmp eax, esi
            mov dword ptr [esp + 0x10], esi
            jle L0043c759
            mov dword ptr [esp + 0x28], esi
    L0043c6d1:
            add esi, dword ptr [edi + 4]
            mov eax, dword ptr [esi + 8]
            test eax, eax
            jne L0043c73b
            mov eax, dword ptr [esi + 0xc]
            xor ebx, ebx
            test eax, eax
            jle L0043c73b
            xor edi, edi
    L0043c6e6:
            mov edx, dword ptr [esi + 0x18]
            fld dword ptr [edi + edx + 0x24]
            lea eax, [edi + edx]
            mov edx, dword ptr [esp + 0x18]
            push edx
            push ebp
            mov dx, word ptr [eax + 0x28]
            fmul dword ptr [esp + 0x1c]
            push edx
            push ecx
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp]
            push edx
            lea edx, [ecx + 4]
            push edx
            mov edx, dword ptr [ecx]
            lea ecx, [eax + 0x18]
            call FUN_0043c7a0
            mov eax, dword ptr [esi + 0x18]
            add eax, edi
            push ebp
            mov dx, word ptr [eax + 0x28]
            lea ecx, [eax + 0x18]
            call CrushShapeFinishVertex
            mov eax, dword ptr [esi + 0xc]
            inc ebx
            mov ecx, dword ptr [esp + 0x3c]
            add edi, 0x38
            cmp ebx, eax
            jl L0043c6e6
            mov edi, dword ptr [esp + 0x2c]
    L0043c73b:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x28]
            mov edx, dword ptr [edi]
            inc eax
            add esi, 0x1c
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x28], esi
            jl L0043c6d1
    L0043c759:
            mov ebp, dword ptr [esp + 0x30]
            mov dword ptr [edi + 8], 7
            xor ebx, ebx
            jmp L0043c76a
    L0043c768:
            fstp st(0)
    L0043c76a:
            mov ecx, 3
            call ARStartPipingSession
            lea ecx, [esp + 0x38]
            xor edx, edx
            push ecx
            mov ecx, dword ptr [esp + 0x38]
            push offset CrushCarActorCbfn
            call DRActorEnumRecurseWithSnart
            call AREndPipingSession
            mov dword ptr [ebp + 0xe24], ebx
    L0043c794:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
            nop
    }
}
