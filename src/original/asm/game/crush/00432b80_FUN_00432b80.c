/* Original assembly of FUN_00432b80. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00432b80
void C2_NAKED C2_HOOK_FASTCALL FUN_00432b80(br_model* pModel, int pCrush_count, float* pCrush_points, const br_vector3* pDirection, float pForce, const float* pLimits, int pAxis, int pLimit, float* pMax_bend, float* pMax_distance, tU16* pMax_vertex) {
    __asm {
            mov eax, 0x1018
            call _chkstk
            mov eax, dword ptr [esp + 0x1034]
            mov dword ptr [esp], edx
            mov edx, dword ptr [esp + 0x103c]
            push ebx
            push ebp
            mov ebp, ecx
            mov ecx, dword ptr [esp + 0x1040]
            mov dword ptr [eax], 0
            push esi
            push edi
            mov dword ptr [ecx], 0
            mov word ptr [edx], 0
            test ebp, ebp
            je L00432e60
            mov eax, dword ptr [ebp + 0x28]
            test eax, eax
            je L00432e60
            mov eax, dword ptr [eax + 4]
            test eax, eax
            mov dword ptr [esp + 0x18], eax
            je L00432e60
            cmp word ptr [ebp + 0x10], 0x400
            jbe L00432bee
            mov ecx, offset gMatchFloat_0058fb8c
            call PDFatalError
    L00432bee:
            xor edi, edi
            cmp word ptr [ebp + 0x10], di
            jbe L00432c71
            mov ebx, dword ptr [esp + 0x102c]
    L00432bfd:
            mov eax, dword ptr [gMax_crush_dist_sq]
            mov esi, edi
            mov edx, dword ptr [esp + 0x10]
            and esi, 0xffff
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ebp + 8]
            lea ecx, [esi + esi*4]
            push ebx
            lea ecx, [eax + ecx*8]
            call DistSq
            fcom dword ptr [gMax_crush_dist_sq]
            fnstsw ax
            test ah, 0x41
            jne L00432c38
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L00432c44
    L00432c38:
            fdiv dword ptr [esp + 0x14]
            fsqrt
            fsubr dword ptr [gFLOAT_00589a54]
    L00432c44:
            mov ecx, dword ptr [esp + 0x1044]
            fld st(0)
            _emit 0xd8
        _emit 0x19
            fst dword ptr [esp + esi*4 + 0x28]
            fnstsw ax
            test ah, 0x41
            jne L00432c68
            _emit 0xd9
        _emit 0x19
            mov ecx, dword ptr [esp + 0x104c]
            mov word ptr [ecx], di
            jmp L00432c6a
    L00432c68:
            fstp st(0)
    L00432c6a:
            inc edi
            cmp di, word ptr [ebp + 0x10]
            jb L00432bfd
    L00432c71:
            fld dword ptr [esp + 0x1034]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L00432e60
            mov edx, dword ptr [esp + 0x1044]
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L00432e60
            fld dword ptr [esp + 0x1034]
            fmul dword ptr [gForce_to_movement_factor]
            cmp word ptr [ebp + 0x10], 0
            mov esi, 0
            mov dword ptr [esp + 0x10], esi
            fstp dword ptr [esp + 0x14]
            jbe L00432e05
            mov edx, dword ptr [esp + 0x103c]
    L00432ccf:
            mov edi, dword ptr [ebp + 8]
            mov ecx, esi
            and ecx, 0xffff
            fld dword ptr [esp + ecx*4 + 0x28]
            lea eax, [ecx + ecx*4]
            fcomp dword ptr [gCrushZero]
            lea ebx, [edi + eax*8]
            lea edi, [esp + ecx*4 + 0x28]
            fnstsw ax
            test ah, 0x40
            jne L00432df6
            mov eax, dword ptr [esp + 0x1030]
            mov esi, dword ptr [esp + 0x18]
            lea ecx, [ecx + ecx*4]
            fld dword ptr [eax + edx*4]
            _emit 0xd9
        _emit 0x07
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fmul dword ptr [esp + 0x14]
            fnstsw ax
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [ebx + edx*4]
            mov si, word ptr [esi + ecx*2 + 8]
            test ah, 0x41
            jne L00432d30
            mov eax, 1
            jmp L00432d32
    L00432d30:
            xor eax, eax
    L00432d32:
            lea ecx, [eax + edx*2]
            mov eax, dword ptr [esp + 0x1040]
            shl ecx, 1
            and esi, 0xffff
            shr esi, cl
            and esi, 3
            cmp esi, eax
            jle L00432d59
            fstp st(0)
            fstp st(0)
            mov dword ptr [edi], 0
            jmp L00432dad
    L00432d59:
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00432d6f
            mov eax, 1
            jmp L00432d71
    L00432d6f:
            xor eax, eax
    L00432d71:
            lea ecx, [eax + edx*2]
            lea eax, [esi + ecx*4]
            mov ecx, dword ptr [esp + 0x1038]
            fld dword ptr [ecx + eax*4]
            fsub st(0), st(1)
            fdivrp st(2), st(0)
            fstp st(0)
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L00432d9e
            fstp st(0)
            mov dword ptr [edi], 0
            jmp L00432dad
    L00432d9e:
            _emit 0xd8
        _emit 0x17
            fnstsw ax
            test ah, 1
            je L00432dab
            _emit 0xd9
        _emit 0x1f
            jmp L00432dad
    L00432dab:
            fstp st(0)
    L00432dad:
            _emit 0xd9
        _emit 0x07
            mov eax, dword ptr [esp + 0x1030]
            mov esi, dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmulp st(3), st(0)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            _emit 0xd8
        _emit 0x03
            fxch st(2)
            fadd dword ptr [ebx + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x1b
            fstp dword ptr [ebx + 4]
            fstp dword ptr [ebx + 8]
    L00432df6:
            inc esi
            cmp si, word ptr [ebp + 0x10]
            mov dword ptr [esp + 0x10], esi
            jb L00432ccf
    L00432e05:
            mov eax, dword ptr [esp + 0x104c]
            xor edx, edx
            mov dx, word ptr [eax]
            lea eax, [esp + 0x28]
            push eax
            mov ecx, dword ptr [esp + edx*4 + 0x2c]
            mov edx, dword ptr [esp + 0x104c]
            mov dword ptr [edx], ecx
            mov edx, dword ptr [esp + 0x1034]
            mov ecx, ebp
            call FUN_004c6e40
            mov ax, word ptr [ebp + 0x20]
            test al, 0x20
            je L00432e53
            mov ecx, dword ptr [ebp + 0x28]
            test ecx, ecx
            je L00432e53
            mov dword ptr [ecx], 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1018
            ret 0x24
    L00432e53:
            or al, 0x20
            mov dword ptr [ebp + 0x24], 0x431590
            mov word ptr [ebp + 0x20], ax
    L00432e60:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1018
            ret 0x24
            nop
            nop
            nop
    }
}
