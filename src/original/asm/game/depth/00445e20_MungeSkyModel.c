/* Original assembly of MungeSkyModel. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00445e20
void C2_NAKED C2_HOOK_FASTCALL MungeSkyModel(br_actor* pCamera, br_model* pModel) {
    __asm {
            sub esp, 0x14
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [ecx + 0x5c]
            mov esi, edx
            mov ax, word ptr [edi + 6]
            shr ax, 1
            and eax, 0xffff
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
            fld dword ptr [edi + 0xc]
            fsub dword ptr [gMatchFloat_00589cc4]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589cd0]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [edi + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fsin
            fxch st(1)
            fcos
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fdivp st(1), st(0)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(2)
            fld st(2)
            fmul st(0), st(3)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x1c]
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fxch st(2)
            fpatan
            fmul qword ptr [gMatchDouble_00589cd8]
            call _ftol
            mov cx, word ptr [gSky_image_width]
            mov ebp, eax
            mov word ptr [esp + 0x1c], cx
            mov dword ptr [esp + 0x20], ebp
            mov edx, dword ptr [esp + 0x1c]
            lea eax, [ebp + ebp]
            and eax, 0xffff
            and edx, 0xffff
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x10], edx
            fild dword ptr [esp + 0x1c]
            fld qword ptr [gMatchDouble_00589cf0]
            fcos
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589cd0]
            fild dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            fmul qword ptr [gMatchDouble_00589cd0]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fsub dword ptr [gMatchFloat_00589cf8]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fmulp st(1), st(0)
            fxch st(1)
            fmulp st(3), st(0)
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fld st(0)
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [esp + 0x1c]
            fxch st(3)
            fadd st(0), st(0)
            fxch st(1)
            fstp dword ptr [gSky_width]
            fstp dword ptr [gSky_height]
            fld dword ptr [edi + 0xc]
            fmul dword ptr [gMatchFloat_00589d00]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589cec]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589d04]
            fdiv dword ptr [gSky_width]
            fstp st(1)
            fld st(0)
            call _ftol
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fxch st(1)
            fsub st(0), st(1)
            fcomp dword ptr [gMatchFloat_00589cec]
            fnstsw ax
            test ah, 0x41
            jne L00445fad
            fsub dword ptr [gMatchFloat_00589cf8]
    L00445fad:
            fmul dword ptr [gMatchFloat_00589d08]
            fmul dword ptr [gSky_width]
            fstp dword ptr [gSky_x_multiplier]
            fld dword ptr [edi + 0xc]
            fmul dword ptr [gMatchFloat_00589d00]
            fmul dword ptr [gMatchFloat_00589d04]
            fdiv dword ptr [gSky_height]
            fld st(0)
            call _ftol
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fxch st(1)
            fsub st(0), st(1)
            fcomp dword ptr [gMatchFloat_00589cec]
            fnstsw ax
            test ah, 0x41
            jne L00445ffa
            fsub dword ptr [gMatchFloat_00589cf8]
    L00445ffa:
            fmul dword ptr [gMatchFloat_00589d08]
            xor cl, cl
            xor eax, eax
            fmul dword ptr [gSky_height]
            fstp dword ptr [gSky_y_multiplier]
            fld dword ptr [esp + 0x1c]
            fchs
    L00446016:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            add cl, 4
            fst dword ptr [edx + eax*8 + 0xc]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L00446016
            fstp st(0)
            fld st(0)
            mov cl, 1
            mov eax, 1
            fchs
    L00446042:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            add cl, 4
            fst dword ptr [edx + eax*8 + 0xc]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L00446042
            fstp st(0)
            mov cl, 2
            mov eax, 2
    L0044606a:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            add cl, 4
            fst dword ptr [edx + eax*8 + 0xc]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L0044606a
            fstp st(0)
            mov cl, 3
            mov eax, 3
    L00446092:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [esp + 0x1c]
            add cl, 4
            fstp dword ptr [edx + eax*8 + 0xc]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L00446092
            fld dword ptr [esp + 0x18]
            xor cl, cl
            xor eax, eax
            fchs
    L004460bf:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            add cl, 4
            fst dword ptr [edx + eax*8]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L004460bf
            fstp st(0)
            fld dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_00589ce8]
            mov cl, 1
            mov eax, 1
    L004460f0:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            add cl, 4
            fst dword ptr [edx + eax*8]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L004460f0
            fstp st(0)
            fld dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_00589cec]
            mov cl, 2
            mov eax, 2
    L00446121:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            add cl, 4
            fst dword ptr [edx + eax*8]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L00446121
            fstp st(0)
            mov cl, 3
            mov eax, 3
    L00446148:
            mov edx, dword ptr [esi + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [esp + 0x18]
            add cl, 4
            fstp dword ptr [edx + eax*8]
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, 0x58
            jl L00446148
            call PossibleService
            mov ebx, 0xc004
            xor cl, cl
            sub ebx, ebp
            xor edi, edi
            mov ax, bx
            add ax, word ptr [gSky_image_underground]
            neg eax
            mov dword ptr [esp + 0x1c], eax
            and eax, 0xffff
            mov ebp, eax
    L00446191:
            mov eax, edi
            add edi, ebp
            cdq
            sub eax, edx
            mov edx, dword ptr [esi + 8]
            sar eax, 1
            add eax, ebx
            and eax, 0xffff
            mov dword ptr [esp + 0x18], eax
            mov eax, ecx
            fild dword ptr [esp + 0x18]
            and eax, 0xff
            add cl, 4
            fmul qword ptr [gMatchDouble_00589cd0]
            lea eax, [eax + eax*4]
            shl eax, 3
            fld st(0)
            fsin
            cmp cl, 8
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [eax + edx + 4]
            mov edx, dword ptr [esi + 8]
            fcos
            fchs
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [eax + edx + 8]
            jb L00446191
            mov ax, word ptr [gSky_image_height]
            mov bx, word ptr [gSky_image_underground]
            mov word ptr [esp + 0x1c], ax
            xor edi, edi
            mov ebp, dword ptr [esp + 0x1c]
            mov cl, 8
            neg bx
            and ebp, 0xffff
    L00446205:
            mov eax, 0x38e38e39
            imul edi
            sar edx, 2
            mov eax, edx
            add edi, ebp
            shr eax, 0x1f
            add edx, eax
            mov eax, ecx
            add edx, ebx
            and eax, 0xff
            and edx, 0xffff
            add cl, 4
            mov dword ptr [esp + 0x1c], edx
            mov edx, dword ptr [esi + 8]
            fild dword ptr [esp + 0x1c]
            lea eax, [eax + eax*4]
            shl eax, 3
            fmul qword ptr [gMatchDouble_00589cd0]
            cmp cl, 0x50
            fld st(0)
            fsin
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [eax + edx + 4]
            mov edx, dword ptr [esi + 8]
            fcos
            fchs
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [eax + edx + 8]
            jb L00446205
            mov di, word ptr [gSky_image_height]
            mov ebp, dword ptr [esp + 0x20]
            sub di, word ptr [gSky_image_underground]
            mov dl, 0x50
            sub ebp, edi
            add ebp, 0x3ffc
            xor bl, bl
    L0044627f:
            xor ax, ax
            mov ecx, edx
            mov al, bl
            and ecx, 0xff
            imul eax, ebp
            add eax, edi
            add dl, 4
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            mov eax, dword ptr [esi + 8]
            fild dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x1c], eax
            lea eax, [ecx + ecx*4]
            mov ecx, dword ptr [esp + 0x1c]
            fmul qword ptr [gMatchDouble_00589cd0]
            shl eax, 3
            inc bl
            cmp dl, 0x54
            fld st(0)
            fsin
            fxch st(1)
            fcos
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fchs
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [eax + ecx + 8]
            jbe L0044627f
            call PossibleService
            xor bl, bl
    L004462ed:
            mov eax, ebx
            mov edi, 3
            and eax, 0xff
            lea ecx, [eax + eax*4]
            shl ecx, 3
            inc eax
            lea eax, [eax + eax*4]
            shl eax, 3
    L00446306:
            mov edx, dword ptr [esi + 8]
            add eax, 0x28
            dec edi
            mov ebp, dword ptr [edx + ecx + 4]
            mov dword ptr [eax + edx - 0x24], ebp
            mov edx, dword ptr [esi + 8]
            mov ebp, dword ptr [edx + ecx + 8]
            mov dword ptr [eax + edx - 0x20], ebp
            jne L00446306
            add bl, 4
            cmp bl, 0x54
            jbe L004462ed
            push 0x7f7f
            push esi
            call BrModelUpdate
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    }
}
