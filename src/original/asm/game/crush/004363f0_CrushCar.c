/* Original assembly of CrushCar. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004363f0
void C2_NAKED C2_HOOK_FASTCALL CrushCar(tCar_spec* pCar, br_actor* pActor, tCar_crush* pCrush) {
    __asm {
            sub esp, 0x58
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov ebx, dword ptr [esi + 0x18d4]
            mov dword ptr [esp + 0x30], edi
            test ebx, ebx
            mov dword ptr [esp + 0x34], esi
            mov dword ptr [esp + 0x2c], ebx
            je L00436792
            mov eax, dword ptr [esi + 0x1b4]
            test eax, eax
            jne L00436792
            mov al, byte ptr [ebx + 0x4b8]
            test al, al
            jne L00436792
            mov edx, dword ptr [esp + 0x6c]
            mov dword ptr [esp + 0x50], esi
            mov dword ptr [esp + 0x54], edx
            fld dword ptr [edx + 0x40]
            fcom dword ptr [gMax_crush_force]
            fnstsw ax
            test ah, 0x41
            jne L00436455
            fstp st(0)
            fld dword ptr [gMax_crush_force]
    L00436455:
            _emit 0xdb
        _emit 0x02
            fdivr st(0), st(1)
            fstp dword ptr [esp + 0x58]
            mov al, byte ptr [ebx + 0x144]
            test al, al
            fstp st(0)
            je L00436499
            mov ecx, 3
            call ARStartPipingSession
            mov ecx, dword ptr [esi + 0xe0c]
            lea eax, [esp + 0x50]
            push eax
            push offset CrushCarModelCbfn
            xor edx, edx
            call DRActorEnumRecurseWithSnart
            call AREndPipingSession
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret 4
    L00436499:
            cmp edi, dword ptr [esi + 0x10]
            jne L00436766
            fld dword ptr [edx + 0x44]
            fmul dword ptr [esp + 0x58]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [edx + 0x48]
            fmul dword ptr [esp + 0x58]
            fst dword ptr [esp + 0x3c]
            fcomp dword ptr [gCrushZero]
            fld dword ptr [edx + 0x4c]
            fld dword ptr [gCrushZero]
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x41
            jne L004364e2
            mov dword ptr [esp + 0x3c], 0
    L004364e2:
            fld dword ptr [esp + 0x3c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gCrushEps]
            fnstsw ax
            test ah, 1
            jne L00436764
            fld dword ptr [gCrushZero]
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x3c]
            fdiv dword ptr [esp + 0x10]
            fxch st(2)
            fdiv dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fabs
            fxch st(2)
            fxch st(2)
            fcomp dword ptr [gCrushSqrtHalf]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L0043654a
            xor ecx, ecx
            jmp L00436567
    L0043654a:
            fld dword ptr [esp + 0x3c]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov ecx, 1
            fnstsw ax
            test ah, 0x41
            je L00436567
            mov ecx, 2
    L00436567:
            fld dword ptr [esp + ecx*4 + 0x38]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0043657f
            mov eax, 1
            jmp L00436581
    L0043657f:
            xor eax, eax
    L00436581:
            mov dword ptr [esp + 0x6c], eax
            lea eax, [eax + ecx*2]
            lea edi, [ebx + 0xbc]
            xor esi, esi
            mov ebp, dword ptr [ebx + eax*4 + 0xa4]
            mov dword ptr [esp + 0x18], edi
            test ebp, ebp
            mov dword ptr [esp + 0x14], 0
            jle L004365dc
    L004365a7:
            mov eax, dword ptr [esp + 0x6c]
            test eax, eax
            lea eax, [esi + ecx*8]
            je L004365c3
            fld dword ptr [edi + eax*4 + 0x10]
            fcomp dword ptr [edx + ecx*4 + 0x34]
            fnstsw ax
            test ah, 0x41
            je L004365d8
            jmp L004365d1
    L004365c3:
            fld dword ptr [edi + eax*4]
            fcomp dword ptr [edx + ecx*4 + 0x34]
            fnstsw ax
            test ah, 1
            jne L004365d8
    L004365d1:
            inc esi
            cmp esi, ebp
            jl L004365a7
            jmp L004365dc
    L004365d8:
            mov dword ptr [esp + 0x14], esi
    L004365dc:
            mov eax, dword ptr [ebx]
            xor edi, edi
            cmp eax, edi
            mov dword ptr [esp + 0x20], edi
            jle L00436753
            mov dword ptr [esp + 0x24], edi
    L004365f0:
            add edi, dword ptr [ebx + 4]
            mov eax, dword ptr [edi + 8]
            test eax, eax
            jne L00436735
            mov eax, dword ptr [edi + 0xc]
            mov dword ptr [esp + 0x1c], 0
            test eax, eax
            jle L00436735
            xor ebx, ebx
    L00436613:
            mov ecx, dword ptr [edi + 0x18]
            fld dword ptr [ecx + ebx + 0x24]
            mov bp, word ptr [ecx + ebx + 0x28]
            lea eax, [ecx + ebx]
            fmul dword ptr [esp + 0x10]
            lea esi, [eax + 0x18]
            mov eax, dword ptr [gMax_crush_dist_sq]
            lea ecx, [edx + 4]
            mov edx, dword ptr [edx]
            push eax
            push ecx
            fstp dword ptr [esp + 0x30]
            mov ecx, esi
            call CrushShapeBendFactor
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [gForce_to_movement_factor]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x6c]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L004366e7
            fmul dword ptr [esp + 0x6c]
            lea ecx, [esp + 0x38]
            fstp dword ptr [esp + 0x6c]
            call CrushShapeFindAxis
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + eax*4 + 0x3c]
            push ecx
            mov ecx, dword ptr [esi + eax*4]
            push ebp
            push edx
            push ecx
            mov edx, eax
            lea ecx, [esp + 0x80]
            call CrushShapeMorphVertex
            fld dword ptr [esp + 0x6c]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L004366e9
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x6c]
            fxch st(2)
            fmul dword ptr [esp + 0x6c]
            fxch st(1)
            fmul dword ptr [esp + 0x6c]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x4c]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fstp dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x1e
            jmp L004366e9
    L004366e7:
            fstp st(0)
    L004366e9:
            mov ecx, esi
            call DRVector3TestForNan
            test eax, eax
            je L004366fe
            mov ecx, 0x58fbcc
            call PDEnterDebugger
    L004366fe:
            mov edx, dword ptr [edi + 0x18]
            mov ecx, dword ptr [esp + 0x18]
            push ecx
            lea eax, [edx + ebx]
            mov dx, word ptr [edx + ebx + 0x28]
            lea ecx, [eax + 0x18]
            call CrushShapeFinishVertex
            mov ecx, dword ptr [edi + 0xc]
            add ebx, 0x38
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x54]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x1c], eax
            jl L00436613
            mov ebx, dword ptr [esp + 0x2c]
    L00436735:
            mov eax, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x24]
            mov ecx, dword ptr [ebx]
            inc eax
            add edi, 0x1c
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x24], edi
            jl L004365f0
    L00436753:
            mov edi, dword ptr [esp + 0x30]
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [ebx + 8], 7
            jmp L00436766
    L00436764:
            fstp st(0)
    L00436766:
            mov ecx, 3
            call ARStartPipingSession
            lea edx, [esp + 0x50]
            mov ecx, edi
            push edx
            push offset CrushCarActorCbfn
            xor edx, edx
            call DRActorEnumRecurseWithSnart
            call AREndPipingSession
            mov dword ptr [esi + 0xe24], 0
    L00436792:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret 4
            nop
            nop
            nop
            nop
    }
}
