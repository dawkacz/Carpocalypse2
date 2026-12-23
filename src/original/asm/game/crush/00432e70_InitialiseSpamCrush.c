/* Original assembly of InitialiseSpamCrush. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00432e70
void C2_NAKED C2_HOOK_FASTCALL InitialiseSpamCrush(tCar_spec* pCar, void* pContext) {
    __asm {
            sub esp, 0x34
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [edx + 4]
            fld dword ptr [esi + 0x48]
            fmul dword ptr [edx + 8]
            fld dword ptr [esi + 0x4c]
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
            fxch st(1)
            fmul dword ptr [edx + 8]
            push edi
            mov dword ptr [esp + 0x2c], edx
            fnstsw ax
            fstp dword ptr [esp + 0x40]
            test ah, 0x41
            fstp dword ptr [esp + 0x38]
            jne L00432eb1
            fstp st(0)
            fld dword ptr [gCrushZero]
    L00432eb1:
            fld st(0)
            fld dword ptr [esp + 0x40]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gCrushEps]
            fnstsw ax
            test ah, 1
            jne L00433254
            fld dword ptr [gCrushZero]
            fdiv dword ptr [esp + 0x14]
            mov ebx, dword ptr [ecx + 0x18d4]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fabs
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fxch st(2)
            fcomp dword ptr [gCrushSqrtHalf]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L00432f25
            xor ecx, ecx
            jmp L00432f42
    L00432f25:
            fld dword ptr [esp + 0x3c]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov ecx, 1
            fnstsw ax
            test ah, 0x41
            je L00432f42
            mov ecx, 2
    L00432f42:
            fld dword ptr [esp + ecx*4 + 0x38]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00432f5a
            mov ebp, 1
            jmp L00432f5c
    L00432f5a:
            xor ebp, ebp
    L00432f5c:
            lea eax, [ebp + ecx*2]
            xor edx, edx
            mov dword ptr [esp + 0x1c], edx
            mov edi, dword ptr [ebx + eax*4 + 0xa4]
            test edi, edi
            jle L00432fa9
    L00432f71:
            test ebp, ebp
            lea eax, [edx + ecx*8]
            je L00432f8c
            fld dword ptr [ebx + eax*4 + 0xcc]
            fcomp dword ptr [esi + ecx*4 + 0x34]
            fnstsw ax
            test ah, 0x41
            je L00432fa5
            jmp L00432f9e
    L00432f8c:
            fld dword ptr [ebx + eax*4 + 0xbc]
            fcomp dword ptr [esi + ecx*4 + 0x34]
            fnstsw ax
            test ah, 1
            jne L00432fa5
    L00432f9e:
            inc edx
            cmp edx, edi
            jl L00432f71
            jmp L00432fa9
    L00432fa5:
            mov dword ptr [esp + 0x1c], edx
    L00432fa9:
            mov eax, dword ptr [ebx]
            xor ebp, ebp
            cmp eax, ebp
            mov dword ptr [esp + 0x24], ebp
            jle L00433245
            mov dword ptr [esp + 0x28], ebp
    L00432fbd:
            mov edx, dword ptr [ebx + 4]
            xor eax, eax
            add ebp, edx
            cmp dword ptr [ebp + 8], eax
            jne L00433227
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x20], eax
            cmp ecx, eax
            jle L00433227
            mov dword ptr [esp + 0x18], eax
    L00432fe0:
            mov ecx, dword ptr [ebp + 0x18]
            mov edx, dword ptr [esp + 0x18]
            fld dword ptr [edx + ecx + 0x24]
            mov si, word ptr [edx + ecx + 0x28]
            lea eax, [edx + ecx]
            mov ecx, dword ptr [esp + 0x2c]
            lea edi, [eax + 0x18]
            mov eax, dword ptr [gMax_crush_dist_sq]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [ecx + 4]
            fmul dword ptr [esp + 0x14]
            lea edx, [eax + 4]
            mov ecx, edi
            push edx
            mov edx, dword ptr [eax]
            fstp dword ptr [esp + 0x14]
            call DistSq
            fcom dword ptr [gMax_crush_dist_sq]
            fnstsw ax
            test ah, 0x41
            jne L00433032
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L0043303e
    L00433032:
            fdiv dword ptr [esp + 0x30]
            fsqrt
            fsubr dword ptr [gFLOAT_00589a54]
    L0043303e:
            fcom dword ptr [gCrushZero]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gForce_to_movement_factor]
            fnstsw ax
            test ah, 0x40
            jne L00433170
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gCrushSqrtHalf]
            fmulp st(1), st(0)
            fnstsw ax
            test ah, 0x41
            jne L00433070
            xor ecx, ecx
            jmp L0043308d
    L00433070:
            fld dword ptr [esp + 0x3c]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov ecx, 1
            fnstsw ax
            test ah, 0x41
            je L0043308d
            mov ecx, 2
    L0043308d:
            fld dword ptr [esp + ecx*4 + 0x38]
            fld dword ptr [edi + ecx*4]
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L004330aa
            mov eax, 1
            jmp L004330ac
    L004330aa:
            xor eax, eax
    L004330ac:
            lea edx, [ecx + ecx]
            and esi, 0xffff
            lea ecx, [edx + eax]
            mov eax, dword ptr [esp + 0x1c]
            shl ecx, 1
            shr esi, cl
            and esi, 3
            cmp esi, eax
            jle L004330d5
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L00433131
    L004330d5:
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L004330eb
            mov eax, 1
            jmp L004330ed
    L004330eb:
            xor eax, eax
    L004330ed:
            add edx, eax
            lea eax, [esi + edx*4]
            fld dword ptr [ebx + eax*4 + 0xbc]
            fsub st(0), st(1)
            fdiv st(0), st(2)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L00433120
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L00433131
    L00433120:
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L00433131
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L00433131:
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L00433172
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x38]
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x07
            fxch st(1)
            fadd dword ptr [edi + 4]
            fxch st(2)
            fadd dword ptr [edi + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fxch st(1)
            fstp dword ptr [edi + 4]
            fstp dword ptr [edi + 8]
            jmp L00433172
    L00433170:
            fstp st(0)
    L00433172:
            mov ecx, edi
            fstp st(0)
            call DRVector3TestForNan
            test eax, eax
            je L00433189
            mov ecx, 0x58fbcc
            call PDEnterDebugger
    L00433189:
            mov ecx, dword ptr [ebp + 0x18]
            mov edx, dword ptr [esp + 0x18]
            add ecx, edx
            mov ax, word ptr [ecx + 0x28]
            add ecx, 0x18
            mov dword ptr [esp + 0x10], eax
            xor edx, edx
            jmp L004331a5
    L004331a1:
            mov eax, dword ptr [esp + 0x10]
    L004331a5:
            _emit 0xd9
        _emit 0x01
            and eax, 3
            add eax, edx
            fcomp dword ptr [ebx + eax*4 + 0xbc]
            lea esi, [ebx + eax*4 + 0xbc]
            fnstsw ax
            test ah, 1
            je L004331cd
            mov eax, dword ptr [esi]
            shr word ptr [esp + 0x10], 4
            mov dword ptr [ecx], eax
            jmp L004331fd
    L004331cd:
            shr word ptr [esp + 0x10], 2
            mov eax, dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x01
            and eax, 3
            add eax, edx
            fcomp dword ptr [ebx + eax*4 + 0xcc]
            lea esi, [ebx + eax*4 + 0xcc]
            fnstsw ax
            test ah, 0x41
            jne L004331f7
            mov eax, dword ptr [esi]
            mov dword ptr [ecx], eax
    L004331f7:
            shr word ptr [esp + 0x10], 2
    L004331fd:
            add edx, 8
            add ecx, 4
            cmp edx, 0x18
            jl L004331a1
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [ebp + 0xc]
            inc eax
            add edx, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x18], edx
            jl L00432fe0
    L00433227:
            mov eax, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x28]
            mov ecx, dword ptr [ebx]
            inc eax
            add ebp, 0x1c
            cmp eax, ecx
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x28], ebp
            jl L00432fbd
    L00433245:
            mov dword ptr [ebx + 8], 7
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret
    L00433254:
            pop edi
            pop esi
            pop ebp
            pop ebx
            fstp st(0)
            add esp, 0x34
            ret
            nop
            nop
    }
}
