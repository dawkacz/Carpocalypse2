/* Original assembly of RescanPedProximity. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cfab0
float C2_NAKED C2_HOOK_FASTCALL RescanPedProximity(tPedestrian* pPed, br_vector3* pArg2) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0xd8
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0xc]
            push edi
            mov dword ptr [esp + 0x28], ebx
            mov edi, dword ptr [eax + 0xb0]
            test edi, edi
            mov dword ptr [esp + 0x54], edi
            je L004d1011
            mov ecx, dword ptr [edi + 0x30]
            test ecx, ecx
            je L004d1011
            mov ecx, dword ptr [ecx + 0x34]
            mov dword ptr [eax], ecx
            mov eax, dword ptr [edi + 0x30]
            mov ecx, dword ptr [ebx + 0xc]
            mov eax, dword ptr [eax + 0x38]
            mov dword ptr [ecx + 4], eax
            mov ecx, dword ptr [edi + 0x30]
            mov eax, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [ecx + 0x3c]
            test edx, edx
            mov dword ptr [eax + 8], ecx
            je L004cfb7b
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x50]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x50]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004cfbf4
            fdivr qword ptr [gPed_kill_min_height]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            jmp L004cfc0e
    L004cfb7b:
            mov ecx, dword ptr [ebx]
            fld dword ptr [ecx + 0xc0]
            fld dword ptr [ecx + 0xc4]
            fld dword ptr [ecx + 0xc8]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004cfbf4
            fdivr qword ptr [gPed_kill_min_height]
            fld dword ptr [ecx + 0xc0]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0xc4]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0xc8]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            jmp L004cfc0e
    L004cfbf4:
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0x3f800000
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L004cfc0e:
            mov eax, dword ptr [ebx + 0xc]
            xor edx, edx
            fld dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x18], 0x461c4000
            fstp dword ptr [eax + 0xc]
            mov ecx, dword ptr [ebx + 0xc]
            mov esi, dword ptr [esp + 0x20]
            xor eax, eax
            mov dword ptr [ecx + 0x10], esi
            mov ecx, dword ptr [ebx + 0xc]
            mov dword ptr [esp + 0xe4], eax
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [ecx + 0x14], eax
            mov eax, dword ptr [ebx + 0xc]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            mov esi, dword ptr [ebx + 0x10]
            mov cl, byte ptr [eax + 0x18]
            cmp esi, 1
            sete dl
            and cl, 0xf4
            mov dword ptr [esp + 0xdc], edx
            mov byte ptr [eax + 0x18], cl
            mov ecx, dword ptr [ebx]
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            fstp dword ptr [esp + 0x64]
            call GetCharacterMatrixPtr
            mov ebp, dword ptr [edi]
            lea esi, [eax + 0x24]
            mov al, byte ptr [edi + 4]
            mov dword ptr [esp + 0x10], ebp
            test al, al
            mov dword ptr [esp + 0x44], esi
            mov dword ptr [esp + 0xe0], 0
            jbe L004d1005
            jmp L004cfcd7
    L004cfcc7:
            mov esi, dword ptr [esp + 0x44]
            mov edi, dword ptr [esp + 0x54]
            mov ebx, dword ptr [esp + 0x28]
            mov ebp, dword ptr [esp + 0x10]
    L004cfcd7:
            fld dword ptr [ebp + 0x38]
            fcomp dword ptr [gPed_cos_max_slope]
            mov dword ptr [esp + 0x4c], 0
            fnstsw ax
            test ah, 0x41
            jne L004cfd69
            mov eax, dword ptr [gPeds_suicidal]
            test eax, eax
            jne L004d0fda
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [ecx + 0x18]
            test eax, eax
            je L004d0fda
            mov ebp, dword ptr [esp + 0xdc]
            test ebp, ebp
            je L004cfd21
            mov cl, byte ptr [eax + 2]
            test cl, cl
            jne L004d0fda
    L004cfd21:
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax]
            mov esi, edx
            test esi, esi
            jle L004cfd5f
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 4]
            mov edi, dword ptr [edx]
    L004cfd36:
            cmp dword ptr [eax + 4], edi
            jne L004cfd4d
            test ebp, ebp
            je L004cfd57
            mov bl, byte ptr [eax]
            xor edx, edx
            test bl, bl
            sete dl
            test dl, 1
            jne L004cfd57
    L004cfd4d:
            inc ecx
            add eax, 8
            cmp ecx, esi
            jl L004cfd36
            jmp L004cfd5f
    L004cfd57:
            mov dword ptr [esp + 0x4c], 1
    L004cfd5f:
            cmp ecx, esi
            je L004d0fda
            jmp L004cfd95
    L004cfd69:
            mov ecx, dword ptr [ebx + 0x18]
            test ecx, ecx
            je L004cfda5
            xor edx, edx
            xor eax, eax
            mov dl, byte ptr [ecx + 1]
            test edx, edx
            jle L004cfd8d
            mov esi, dword ptr [ebp]
            mov ecx, dword ptr [ecx + 8]
    L004cfd81:
            cmp dword ptr [ecx], esi
            je L004cfd8d
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L004cfd81
    L004cfd8d:
            cmp eax, edx
            jne L004d0fda
    L004cfd95:
            mov esi, dword ptr [esp + 0x44]
            mov edi, dword ptr [esp + 0x54]
            mov ebx, dword ptr [esp + 0x28]
            mov ebp, dword ptr [esp + 0x10]
    L004cfda5:
            mov eax, dword ptr [esp + 0x4c]
            test eax, eax
            jne L004cfe5e
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [ebp + 0x38]
            fxch st(1)
            fmul dword ptr [ebp + 0x34]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [ebp + 0x3c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fld st(0)
            fabs
            fcomp qword ptr [gPedProximity_parallel_epsilon]
            fnstsw ax
            test ah, 1
            je L004cfdeb
            fstp st(0)
            mov dword ptr [esp + 0x2c], 0x41a00000
            jmp L004cfe11
    L004cfdeb:
            fld dword ptr [esi]
            fmul dword ptr [ebp + 0x34]
            fld dword ptr [esi + 4]
            fmul dword ptr [ebp + 0x38]
            fxch st(1)
            fsubr dword ptr [ebp + 0x44]
            fld dword ptr [esi + 8]
            fmul dword ptr [ebp + 0x3c]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
    L004cfe11:
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            jne L004d0fda
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gPedProximity_max_distance]
            fnstsw ax
            test ah, 0x41
            je L004d0fda
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            je L004d0fda
            mov esi, dword ptr [esp + 0x44]
            mov edi, dword ptr [esp + 0x54]
            mov ebx, dword ptr [esp + 0x28]
            mov ebp, dword ptr [esp + 0x10]
    L004cfe5e:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            jne L004d0169
            mov eax, dword ptr [edi + 0x30]
            lea ecx, [esp + 0x1c]
            push ecx
            mov edx, offset y_unit_vector
            mov eax, dword ptr [eax + 0x34]
            lea ecx, [esp + 0x90]
            mov dword ptr [esp + 0x80], eax
            mov eax, dword ptr [edi + 0x30]
            mov eax, dword ptr [eax + 0x38]
            mov dword ptr [esp + 0x84], eax
            mov eax, dword ptr [edi + 0x30]
            mov eax, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x88], eax
            mov eax, dword ptr [edi + 0x30]
            mov eax, dword ptr [eax + 0x44]
            mov dword ptr [esp + 0x8c], eax
            call DRVector3SafeCross
            fld dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x8c]
            fmul dword ptr [esp + 0x8c]
            fld dword ptr [esp + 0x94]
            fxch st(2)
            fmul dword ptr [esp + 0x90]
            fxch st(2)
            fmul dword ptr [esp + 0x94]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004cff39
            fdivr qword ptr [gPed_kill_min_height]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x8c]
            fxch st(1)
            fmul dword ptr [esp + 0x90]
            fxch st(2)
            fmul dword ptr [esp + 0x94]
            fxch st(1)
            fstp dword ptr [esp + 0x8c]
            fxch st(1)
            fstp dword ptr [esp + 0x90]
            fstp dword ptr [esp + 0x94]
            jmp L004cff5c
    L004cff39:
            fstp st(0)
            mov dword ptr [esp + 0x8c], 0x3f800000
            mov dword ptr [esp + 0x90], 0
            mov dword ptr [esp + 0x94], 0
    L004cff5c:
            fld dword ptr [esp + 0x8c]
            fld dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x94]
            fxch st(2)
            fchs
            fxch st(1)
            fchs
            fxch st(2)
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x9c]
            mov eax, dword ptr [ebx]
            fxch st(1)
            fstp dword ptr [esp + 0xa0]
            fstp dword ptr [esp + 0xa4]
            mov ecx, dword ptr [eax]
            fld dword ptr [esp + 0x9c]
            fld dword ptr [ecx + 0x40]
            fmul qword ptr [gPedProximity_probe_scale]
            fld dword ptr [esp + 0xa0]
            fld dword ptr [esp + 0xa4]
            fld dword ptr [esp + 0x8c]
            fxch st(4)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x90]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fadd dword ptr [esi]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(2)
            fadd dword ptr [esi + 8]
            fxch st(1)
            fst dword ptr [esp + 0x6c]
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x8c]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x74]
            fmul dword ptr [esp + 0x94]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x94]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x98]
            mov edx, dword ptr [eax]
            fld dword ptr [edx + 0x40]
            fmul qword ptr [gPedProximity_probe_scale]
            fstp qword ptr [esp + 0x30]
            fxch st(3)
            fmul qword ptr [esp + 0x30]
            fxch st(1)
            fmul qword ptr [esp + 0x30]
            fxch st(3)
            fmul qword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(3)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(3)
            fadd dword ptr [esi]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(3)
            fadd dword ptr [esi + 8]
            fxch st(1)
            fst dword ptr [esp + 0x6c]
            fxch st(3)
            fst dword ptr [esp + 0x70]
            fxch st(3)
            fmul dword ptr [esp + 0x9c]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            fxch st(2)
            fmul dword ptr [esp + 0xa0]
            fld dword ptr [esp + 0x74]
            fmul dword ptr [esp + 0xa4]
            fxch st(1)
            faddp st(3), st(0)
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0xac], eax
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0xa8]
            mov dword ptr [esp + 0xb0], ecx
            mov dword ptr [esp + 0xb4], edx
            fstp st(0)
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esi]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            mov dword ptr [esp + 0x30], 1
            fstp dword ptr [esp + 0xb8]
            mov eax, dword ptr [edi + 0x30]
            fld dword ptr [eax + 0x34]
            fchs
            fstp dword ptr [esp + 0xbc]
            mov ecx, dword ptr [edi + 0x30]
            fld dword ptr [esp + 0xbc]
            fld dword ptr [ecx + 0x38]
            fchs
            fstp dword ptr [esp + 0xc0]
            mov edx, dword ptr [edi + 0x30]
            fld dword ptr [edx + 0x3c]
            fchs
            fstp dword ptr [esp + 0xc4]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0xc4]
            fxch st(1)
            fmul dword ptr [esp + 0xc0]
            fxch st(2)
            fmul dword ptr [esi]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0xc8]
    L004d0169:
            mov eax, dword ptr [ebp + 0x48]
            movsx ecx, word ptr [ebp + 0x4c]
            mov edx, dword ptr [eax + 0x18]
            mov dword ptr [esp + 0x40], ecx
            test ecx, ecx
            mov dword ptr [esp + 0x3c], edx
            jge L004d019d
            mov ax, word ptr [ebp + 0x4e]
            cmp ax, word ptr [edx + 0x12]
            jae L004d0fda
            and eax, 0xffff
            lea ecx, [eax + eax*4]
            mov eax, dword ptr [edx + 0xc]
            lea eax, [eax + ecx*8]
            jmp L004d01e0
    L004d019d:
            mov eax, dword ptr [edx + 0x4c]
            xor edx, edx
            mov dx, word ptr [eax + 8]
            cmp ecx, edx
            jge L004d0fda
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [eax + 0x18]
            mov eax, dword ptr [esp + 0x10]
            lea ecx, [ecx + ecx*8]
            mov ax, word ptr [eax + 0x4e]
            cmp ax, word ptr [edx + ecx*4 + 0x1c]
            lea ecx, [edx + ecx*4]
            jae L004d0fda
            and eax, 0xffff
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [ecx + 4]
            lea eax, [eax + edx*4]
    L004d01e0:
            mov edi, dword ptr [esp + 0xe4]
            xor ebp, ebp
            mov bp, word ptr [eax]
            xor ebx, ebx
            mov bx, word ptr [eax + 2]
            xor ecx, ecx
            mov cx, word ptr [eax + 4]
            xor esi, esi
            xor eax, eax
            mov dword ptr [esp + 0x60], ecx
            test edi, edi
            jle L004d0235
            mov ecx, offset gPed_proximity_side_cache+0x4
    L004d0209:
            mov edx, dword ptr [esp + 0x3c]
            cmp edx, dword ptr [ecx - 4]
            jne L004d021a
            mov edx, dword ptr [esp + 0x40]
            cmp edx, dword ptr [ecx]
            je L004d0227
    L004d021a:
            inc eax
            add ecx, 0x408
            cmp eax, edi
            jl L004d0209
            jmp L004d0235
    L004d0227:
            mov ecx, eax
            shl ecx, 7
            add ecx, eax
            lea esi, [ecx*8 + gPed_proximity_side_cache]
    L004d0235:
            test esi, esi
            jne L004d0271
            cmp edi, 0x10
            jge L004d026d
            mov edx, edi
            mov ecx, 0x100
            shl edx, 7
            add edx, edi
            inc edi
            mov dword ptr [esp + 0xe4], edi
            xor eax, eax
            lea esi, [edx*8 + gPed_proximity_side_cache]
            lea edi, [esi + 8]
            rep stosd
            mov eax, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esp + 0x40]
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
    L004d026d:
            test esi, esi
            je L004d0280
    L004d0271:
            cmp ebp, 0x200
            jge L004d0280
            mov edi, 1
            jmp L004d0286
    L004d0280:
            xor edi, edi
            test edi, edi
            je L004d02ab
    L004d0286:
            mov cx, word ptr [esi + ebp*2 + 8]
            mov dx, word ptr [gPow2_word_array+0x6]
            and edx, ecx
            test dx, dx
            je L004d02ab
            xor eax, eax
            and ecx, 0xffff
            mov ax, word ptr [gPow2_word_array+0x16]
            and eax, ecx
            jmp L004d02ee
    L004d02ab:
            mov eax, dword ptr [esp + 0xb8]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [esp + 0xb0]
            add ecx, 4
            call NormalSideOfPlane
            test edi, edi
            je L004d02ee
            mov dx, word ptr [gPow2_word_array+0x6]
            or word ptr [esi + ebp*2 + 8], dx
            mov cx, word ptr [esi + ebp*2 + 8]
            test eax, eax
            je L004d02f6
            mov dx, word ptr [gPow2_word_array+0x16]
            or dx, cx
            mov word ptr [esi + ebp*2 + 8], dx
    L004d02ee:
            test eax, eax
            jne L004d0415
    L004d02f6:
            test esi, esi
            je L004d0309
            cmp ebx, 0x200
            jge L004d0309
            mov edi, 1
            jmp L004d030f
    L004d0309:
            xor edi, edi
            test edi, edi
            je L004d0333
    L004d030f:
            mov cx, word ptr [esi + ebx*2 + 8]
            mov ax, word ptr [gPow2_word_array+0x6]
            and eax, ecx
            test ax, ax
            je L004d0333
            xor eax, eax
            and ecx, 0xffff
            mov ax, word ptr [gPow2_word_array+0x16]
            and eax, ecx
            jmp L004d0376
    L004d0333:
            mov ecx, dword ptr [esp + 0xb8]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0xb0]
            lea ecx, [eax + 0x10]
            call NormalSideOfPlane
            test edi, edi
            je L004d0376
            mov cx, word ptr [gPow2_word_array+0x6]
            or word ptr [esi + ebx*2 + 8], cx
            mov cx, word ptr [esi + ebx*2 + 8]
            test eax, eax
            je L004d037e
            mov dx, word ptr [gPow2_word_array+0x16]
            or dx, cx
            mov word ptr [esi + ebx*2 + 8], dx
    L004d0376:
            test eax, eax
            jne L004d0415
    L004d037e:
            test esi, esi
            je L004d0393
            cmp dword ptr [esp + 0x60], 0x200
            jge L004d0393
            mov edi, 1
            jmp L004d0399
    L004d0393:
            xor edi, edi
            test edi, edi
            je L004d03c2
    L004d0399:
            mov eax, dword ptr [esp + 0x60]
            mov dx, word ptr [gPow2_word_array+0x6]
            mov cx, word ptr [esi + eax*2 + 8]
            and edx, ecx
            test dx, dx
            je L004d03c2
            xor eax, eax
            and ecx, 0xffff
            mov ax, word ptr [gPow2_word_array+0x16]
            and eax, ecx
            jmp L004d040d
    L004d03c2:
            mov eax, dword ptr [esp + 0xb8]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [esp + 0xb0]
            add ecx, 0x1c
            call NormalSideOfPlane
            test edi, edi
            je L004d040d
            mov edx, dword ptr [esp + 0x60]
            mov cx, word ptr [gPow2_word_array+0x6]
            or word ptr [esi + edx*2 + 8], cx
            mov cx, word ptr [esi + edx*2 + 8]
            test eax, eax
            je L004d0fda
            mov di, word ptr [gPow2_word_array+0x16]
            or di, cx
            mov word ptr [esi + edx*2 + 8], di
    L004d040d:
            test eax, eax
            je L004d0fda
    L004d0415:
            test esi, esi
            je L004d0428
            cmp ebp, 0x200
            jge L004d0428
            mov edi, 1
            jmp L004d042e
    L004d0428:
            xor edi, edi
            test edi, edi
            je L004d0453
    L004d042e:
            mov cx, word ptr [esi + ebp*2 + 8]
            mov dx, word ptr [gPow2_word_array+0x2]
            and edx, ecx
            test dx, dx
            je L004d0453
            xor eax, eax
            and ecx, 0xffff
            mov ax, word ptr [gPow2_word_array+0x12]
            and eax, ecx
            jmp L004d0496
    L004d0453:
            mov eax, dword ptr [esp + 0x98]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [esp + 0x90]
            add ecx, 4
            call NormalSideOfPlane
            test edi, edi
            je L004d0496
            mov dx, word ptr [gPow2_word_array+0x2]
            or word ptr [esi + ebp*2 + 8], dx
            mov cx, word ptr [esi + ebp*2 + 8]
            test eax, eax
            je L004d049e
            mov dx, word ptr [gPow2_word_array+0x12]
            or dx, cx
            mov word ptr [esi + ebp*2 + 8], dx
    L004d0496:
            test eax, eax
            jne L004d05bd
    L004d049e:
            test esi, esi
            je L004d04b1
            cmp ebx, 0x200
            jge L004d04b1
            mov edi, 1
            jmp L004d04b7
    L004d04b1:
            xor edi, edi
            test edi, edi
            je L004d04db
    L004d04b7:
            mov cx, word ptr [esi + ebx*2 + 8]
            mov ax, word ptr [gPow2_word_array+0x2]
            and eax, ecx
            test ax, ax
            je L004d04db
            xor eax, eax
            and ecx, 0xffff
            mov ax, word ptr [gPow2_word_array+0x12]
            and eax, ecx
            jmp L004d051e
    L004d04db:
            mov ecx, dword ptr [esp + 0x98]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0x90]
            lea ecx, [eax + 0x10]
            call NormalSideOfPlane
            test edi, edi
            je L004d051e
            mov cx, word ptr [gPow2_word_array+0x2]
            or word ptr [esi + ebx*2 + 8], cx
            mov cx, word ptr [esi + ebx*2 + 8]
            test eax, eax
            je L004d0526
            mov dx, word ptr [gPow2_word_array+0x12]
            or dx, cx
            mov word ptr [esi + ebx*2 + 8], dx
    L004d051e:
            test eax, eax
            jne L004d05bd
    L004d0526:
            test esi, esi
            je L004d053b
            cmp dword ptr [esp + 0x60], 0x200
            jge L004d053b
            mov edi, 1
            jmp L004d0541
    L004d053b:
            xor edi, edi
            test edi, edi
            je L004d056a
    L004d0541:
            mov eax, dword ptr [esp + 0x60]
            mov dx, word ptr [gPow2_word_array+0x2]
            mov cx, word ptr [esi + eax*2 + 8]
            and edx, ecx
            test dx, dx
            je L004d056a
            xor eax, eax
            and ecx, 0xffff
            mov ax, word ptr [gPow2_word_array+0x12]
            and eax, ecx
            jmp L004d05b5
    L004d056a:
            mov eax, dword ptr [esp + 0x98]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [esp + 0x90]
            add ecx, 0x1c
            call NormalSideOfPlane
            test edi, edi
            je L004d05b5
            mov edx, dword ptr [esp + 0x60]
            mov cx, word ptr [gPow2_word_array+0x2]
            or word ptr [esi + edx*2 + 8], cx
            mov cx, word ptr [esi + edx*2 + 8]
            test eax, eax
            je L004d0fda
            mov di, word ptr [gPow2_word_array+0x12]
            or di, cx
            mov word ptr [esi + edx*2 + 8], di
    L004d05b5:
            test eax, eax
            je L004d0fda
    L004d05bd:
            test esi, esi
            je L004d05d0
            cmp ebp, 0x200
            jge L004d05d0
            mov edi, 1
            jmp L004d05d6
    L004d05d0:
            xor edi, edi
            test edi, edi
            je L004d05fc
    L004d05d6:
            mov cx, word ptr [esi + ebp*2 + 8]
            mov edx, dword ptr [gPow2_word_array+0x4]
            and edx, ecx
            test dx, dx
            je L004d05fc
            mov eax, dword ptr [gPow2_word_array+0x14]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d063d
    L004d05fc:
            mov eax, dword ptr [esp + 0xa8]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [esp + 0xa0]
            add ecx, 4
            call NormalSideOfPlane
            test edi, edi
            je L004d063d
            mov dx, word ptr [gPow2_word_array+0x4]
            or word ptr [esi + ebp*2 + 8], dx
            mov cx, word ptr [esi + ebp*2 + 8]
            test eax, eax
            je L004d0645
            mov edx, dword ptr [gPow2_word_array+0x14]
            or edx, ecx
            mov word ptr [esi + ebp*2 + 8], dx
    L004d063d:
            test eax, eax
            jne L004d0756
    L004d0645:
            test esi, esi
            je L004d0658
            cmp ebx, 0x200
            jge L004d0658
            mov edi, 1
            jmp L004d065e
    L004d0658:
            xor edi, edi
            test edi, edi
            je L004d0683
    L004d065e:
            mov cx, word ptr [esi + ebx*2 + 8]
            mov eax, dword ptr [gPow2_word_array+0x4]
            and eax, ecx
            test ax, ax
            je L004d0683
            mov eax, dword ptr [gPow2_word_array+0x14]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d06c4
    L004d0683:
            mov ecx, dword ptr [esp + 0xa8]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0xa0]
            lea ecx, [eax + 0x10]
            call NormalSideOfPlane
            test edi, edi
            je L004d06c4
            mov cx, word ptr [gPow2_word_array+0x4]
            or word ptr [esi + ebx*2 + 8], cx
            mov cx, word ptr [esi + ebx*2 + 8]
            test eax, eax
            je L004d06cc
            mov edx, dword ptr [gPow2_word_array+0x14]
            or edx, ecx
            mov word ptr [esi + ebx*2 + 8], dx
    L004d06c4:
            test eax, eax
            jne L004d0756
    L004d06cc:
            test esi, esi
            je L004d06e1
            cmp dword ptr [esp + 0x60], 0x200
            jge L004d06e1
            mov edi, 1
            jmp L004d06e7
    L004d06e1:
            xor edi, edi
            test edi, edi
            je L004d0711
    L004d06e7:
            mov eax, dword ptr [esp + 0x60]
            mov edx, dword ptr [gPow2_word_array+0x4]
            mov cx, word ptr [esi + eax*2 + 8]
            and edx, ecx
            test dx, dx
            je L004d0711
            mov eax, dword ptr [gPow2_word_array+0x14]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d0756
    L004d0711:
            mov eax, dword ptr [esp + 0xa8]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [esp + 0xa0]
            add ecx, 0x1c
            call NormalSideOfPlane
            test edi, edi
            je L004d0756
            mov edx, dword ptr [esp + 0x60]
            mov cx, word ptr [gPow2_word_array+0x4]
            or word ptr [esi + edx*2 + 8], cx
            mov cx, word ptr [esi + edx*2 + 8]
            test eax, eax
            je L004d0756
            mov edi, dword ptr [gPow2_word_array+0x14]
            or edi, ecx
            mov word ptr [esi + edx*2 + 8], di
    L004d0756:
            xor edi, edi
            cmp eax, edi
            je L004d0fda
            cmp dword ptr [esp + 0x4c], edi
            je L004d0b3e
            mov edx, dword ptr [esp + 0x3c]
            mov esi, dword ptr [esp + 0x60]
            shl ebx, 5
            mov eax, dword ptr [edx + 0x4c]
            shl ebp, 5
            mov ecx, dword ptr [eax + 0x18]
            mov eax, dword ptr [esp + 0x40]
            shl esi, 5
            lea edx, [eax + eax*8]
            mov eax, dword ptr [ecx + edx*4 + 0x10]
            add ebx, eax
            add ebp, eax
            mov ecx, ebx
            mov edx, ebp
            add esi, eax
            fld dword ptr [ecx]
            fsub dword ptr [edx]
            fld dword ptr [ecx + 8]
            fsub dword ptr [edx + 8]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x64]
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            mov eax, esi
            fsubp st(1), st(0)
            fld dword ptr [eax]
            fld st(1)
            fabs
            fst dword ptr [esp + 0x14]
            fld dword ptr [edx]
            fld dword ptr [edx + 8]
            fxch st(2)
            fcomp qword ptr [gPedProximity_edge_epsilon]
            fxch st(2)
            fsub dword ptr [ecx]
            fld dword ptr [eax + 8]
            fsub dword ptr [ecx + 8]
            fxch st(3)
            fsub dword ptr [eax]
            fxch st(2)
            fsub dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x78]
            fnstsw ax
            fstp dword ptr [esp + 0x50]
            test ah, 0x41
            fstp dword ptr [esp + 0x14]
            jne L004d0847
            mov esi, dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [edx]
            fxch st(2)
            fmul dword ptr [esi]
            fld dword ptr [ecx]
            fxch st(3)
            fmul dword ptr [ecx + 8]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [edx + 8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fdivrp st(1), st(0)
            fld st(0)
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            je L004d0853
            fstp st(0)
            fld dword ptr [gPedProximity_max_float]
            jmp L004d0853
    L004d0847:
            mov esi, dword ptr [esp + 0x44]
            fstp st(0)
            fld dword ptr [gPedProximity_max_float]
    L004d0853:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x78]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fsubp st(1), st(0)
            fld st(0)
            fabs
            fcomp qword ptr [gPedProximity_edge_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004d08bc
            fld dword ptr [esp + 0x78]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [edx]
            fxch st(2)
            fmul dword ptr [esi]
            fld dword ptr [ecx]
            fxch st(3)
            fmul dword ptr [ecx + 8]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [edx + 8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x38]
            fstp st(0)
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            je L004d08c6
            jmp L004d08be
    L004d08bc:
            fstp st(0)
    L004d08be:
            mov dword ptr [esp + 0x38], 0x7f7fffff
    L004d08c6:
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fsubp st(1), st(0)
            fld st(0)
            fabs
            fcomp qword ptr [gPedProximity_edge_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004d092f
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x50]
            fld dword ptr [edx]
            fxch st(2)
            fmul dword ptr [esi]
            fld dword ptr [ecx]
            fxch st(3)
            fmul dword ptr [ecx + 8]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [edx + 8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x48]
            fstp st(0)
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            je L004d0939
            jmp L004d0931
    L004d092f:
            fstp st(0)
    L004d0931:
            mov dword ptr [esp + 0x48], 0x7f7fffff
    L004d0939:
            fcom dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 1
            je L004d0985
            fcom dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 1
            je L004d0985
            fcom dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004d0fd8
            mov edx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 0xc]
            fld dword ptr [esp + 0x40]
            mov dword ptr [eax + 0xa4], ecx
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0xa8], edi
            jmp L004d0a17
    L004d0985:
            fld dword ptr [esp + 0x38]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004d09de
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 1
            je L004d09de
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004d0fda
            mov edx, dword ptr [esp + 0x38]
            mov ecx, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x78]
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0xa4], ecx
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0xa8], edi
            jmp L004d0a17
    L004d09de:
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004d0fda
            mov edx, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x14]
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0xa4], ecx
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0xa8], edi
    L004d0a17:
            mov ecx, dword ptr [edx + 0xc]
            fchs
            fstp dword ptr [ecx + 0xac]
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gPedProximity_max_distance]
            fnstsw ax
            test ah, 0x41
            je L004d0fda
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x68]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            mov eax, dword ptr [edx + 0xc]
            fstp dword ptr [eax + 0xbc]
            mov ecx, dword ptr [edx + 0xc]
            fld dword ptr [esp + 0x64]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            mov dword ptr [ecx + 0x30], edi
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0x34], edi
            mov ecx, dword ptr [edx + 0xc]
            mov dword ptr [ecx + 0x38], edi
            mov eax, dword ptr [edx + 0xc]
            fadd dword ptr [esi]
            fstp dword ptr [eax + 0x3c]
            fld dword ptr [esi + 4]
            mov ecx, dword ptr [edx + 0xc]
            fstp dword ptr [ecx + 0x40]
            mov eax, dword ptr [edx + 0xc]
            fadd dword ptr [esi + 8]
            fstp dword ptr [eax + 0x44]
            mov ecx, dword ptr [edx + 0xc]
            fld dword ptr [ecx + 0xa8]
            fld dword ptr [ecx + 0xac]
            fld dword ptr [ecx + 0xa4]
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004d0b14
            fdivr qword ptr [gPed_kill_min_height]
            fld dword ptr [ecx + 0xa4]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0xa4]
            mov eax, dword ptr [edx + 0xc]
            fld dword ptr [eax + 0xa8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xa8]
            mov eax, dword ptr [edx + 0xc]
            fld dword ptr [eax + 0xac]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xac]
            mov eax, dword ptr [edx + 0xc]
            fstp st(0)
            or byte ptr [eax + 0x18], 8
            jmp L004d0fda
    L004d0b14:
            mov dword ptr [ecx + 0xa4], 0x3f800000
            mov ecx, dword ptr [edx + 0xc]
            fstp st(0)
            mov dword ptr [ecx + 0xa8], edi
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0xac], edi
            mov eax, dword ptr [edx + 0xc]
            or byte ptr [eax + 0x18], 8
            jmp L004d0fda
    L004d0b3e:
            mov ecx, dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [ecx + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x41
            jne L004d0b79
            mov eax, 1
            jmp L004d0b83
    L004d0b79:
            xor eax, eax
            cmp eax, edi
            je L004d0d7a
    L004d0b83:
            mov edx, dword ptr [ecx]
            test byte ptr [edx + 0x21], 0x10
            je L004d0bc3
            fld dword ptr [ecx + 0x34]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 0x3c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(1)
            fstp dword ptr [ecx + 0x34]
            fxch st(1)
            fstp dword ptr [ecx + 0x38]
            fstp dword ptr [ecx + 0x3c]
            fld dword ptr [ecx + 0x44]
            fchs
            fstp dword ptr [ecx + 0x44]
            xor eax, eax
    L004d0bc3:
            cmp eax, edi
            je L004d0d7a
            cmp esi, edi
            je L004d0bde
            cmp ebp, 0x200
            jge L004d0bde
            mov edi, 1
            jmp L004d0be4
    L004d0bde:
            xor edi, edi
            test edi, edi
            je L004d0c09
    L004d0be4:
            mov cx, word ptr [esi + ebp*2 + 8]
            mov eax, dword ptr [gPow2_word_array+0x8]
            and eax, ecx
            test ax, ax
            je L004d0c09
            mov eax, dword ptr [gPow2_word_array+0x18]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d0c4a
    L004d0c09:
            mov ecx, dword ptr [esp + 0xc8]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0xc0]
            lea ecx, [eax + 4]
            call NormalSideOfPlane
            test edi, edi
            je L004d0c4a
            mov cx, word ptr [gPow2_word_array+0x8]
            or word ptr [esi + ebp*2 + 8], cx
            mov cx, word ptr [esi + ebp*2 + 8]
            test eax, eax
            je L004d0c52
            mov edx, dword ptr [gPow2_word_array+0x18]
            or edx, ecx
            mov word ptr [esi + ebp*2 + 8], dx
    L004d0c4a:
            test eax, eax
            jne L004d0d68
    L004d0c52:
            test esi, esi
            je L004d0c65
            cmp ebx, 0x200
            jge L004d0c65
            mov edi, 1
            jmp L004d0c6b
    L004d0c65:
            xor edi, edi
            test edi, edi
            je L004d0c90
    L004d0c6b:
            mov cx, word ptr [esi + ebx*2 + 8]
            mov eax, dword ptr [gPow2_word_array+0x8]
            and eax, ecx
            test ax, ax
            je L004d0c90
            mov eax, dword ptr [gPow2_word_array+0x18]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d0cd1
    L004d0c90:
            mov ecx, dword ptr [esp + 0xc8]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0xc0]
            lea ecx, [eax + 0x10]
            call NormalSideOfPlane
            test edi, edi
            je L004d0cd1
            mov cx, word ptr [gPow2_word_array+0x8]
            or word ptr [esi + ebx*2 + 8], cx
            mov cx, word ptr [esi + ebx*2 + 8]
            test eax, eax
            je L004d0cd9
            mov edx, dword ptr [gPow2_word_array+0x18]
            or edx, ecx
            mov word ptr [esi + ebx*2 + 8], dx
    L004d0cd1:
            test eax, eax
            jne L004d0d68
    L004d0cd9:
            mov ebx, dword ptr [esp + 0x60]
            test esi, esi
            je L004d0cf0
            cmp ebx, 0x200
            jge L004d0cf0
            mov edi, 1
            jmp L004d0cf6
    L004d0cf0:
            xor edi, edi
            test edi, edi
            je L004d0d1b
    L004d0cf6:
            mov cx, word ptr [esi + ebx*2 + 8]
            mov eax, dword ptr [gPow2_word_array+0x8]
            and eax, ecx
            test ax, ax
            je L004d0d1b
            mov eax, dword ptr [gPow2_word_array+0x18]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d0d60
    L004d0d1b:
            mov ecx, dword ptr [esp + 0xc8]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0xc0]
            lea ecx, [eax + 0x1c]
            call NormalSideOfPlane
            test edi, edi
            je L004d0d60
            mov cx, word ptr [gPow2_word_array+0x8]
            or word ptr [esi + ebx*2 + 8], cx
            mov cx, word ptr [esi + ebx*2 + 8]
            test eax, eax
            je L004d0f20
            mov edx, dword ptr [gPow2_word_array+0x18]
            or edx, ecx
            mov word ptr [esi + ebx*2 + 8], dx
    L004d0d60:
            test eax, eax
            je L004d0f20
    L004d0d68:
            mov eax, dword ptr [esp + 0x28]
            mov eax, dword ptr [eax + 0xc]
            mov cl, byte ptr [eax + 0x18]
            or cl, 1
            jmp L004d0f1d
    L004d0d7a:
            cmp esi, edi
            je L004d0d8d
            cmp ebp, 0x200
            jge L004d0d8d
            mov edi, 1
            jmp L004d0d93
    L004d0d8d:
            xor edi, edi
            test edi, edi
            je L004d0db9
    L004d0d93:
            mov cx, word ptr [esi + ebp*2 + 8]
            mov edx, dword ptr [gPow2_word_array]
            and edx, ecx
            test dx, dx
            je L004d0db9
            mov eax, dword ptr [gPow2_word_array+0x10]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d0dfa
    L004d0db9:
            mov eax, dword ptr [esp + 0x88]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [esp + 0x80]
            add ecx, 4
            call NormalSideOfPlane
            test edi, edi
            je L004d0dfa
            mov dx, word ptr [gPow2_word_array]
            or word ptr [esi + ebp*2 + 8], dx
            mov cx, word ptr [esi + ebp*2 + 8]
            test eax, eax
            je L004d0e02
            mov edx, dword ptr [gPow2_word_array+0x10]
            or edx, ecx
            mov word ptr [esi + ebp*2 + 8], dx
    L004d0dfa:
            test eax, eax
            jne L004d0f10
    L004d0e02:
            test esi, esi
            je L004d0e15
            cmp ebx, 0x200
            jge L004d0e15
            mov edi, 1
            jmp L004d0e1b
    L004d0e15:
            xor edi, edi
            test edi, edi
            je L004d0e40
    L004d0e1b:
            mov cx, word ptr [esi + ebx*2 + 8]
            mov eax, dword ptr [gPow2_word_array]
            and eax, ecx
            test ax, ax
            je L004d0e40
            mov eax, dword ptr [gPow2_word_array+0x10]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d0e81
    L004d0e40:
            mov ecx, dword ptr [esp + 0x88]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0x80]
            lea ecx, [eax + 0x10]
            call NormalSideOfPlane
            test edi, edi
            je L004d0e81
            mov cx, word ptr [gPow2_word_array]
            or word ptr [esi + ebx*2 + 8], cx
            mov cx, word ptr [esi + ebx*2 + 8]
            test eax, eax
            je L004d0e89
            mov edx, dword ptr [gPow2_word_array+0x10]
            or edx, ecx
            mov word ptr [esi + ebx*2 + 8], dx
    L004d0e81:
            test eax, eax
            jne L004d0f10
    L004d0e89:
            mov ebx, dword ptr [esp + 0x60]
            test esi, esi
            je L004d0ea0
            cmp ebx, 0x200
            jge L004d0ea0
            mov edi, 1
            jmp L004d0ea6
    L004d0ea0:
            xor edi, edi
            test edi, edi
            je L004d0ecb
    L004d0ea6:
            mov cx, word ptr [esi + ebx*2 + 8]
            mov eax, dword ptr [gPow2_word_array]
            and eax, ecx
            test ax, ax
            je L004d0ecb
            mov eax, dword ptr [gPow2_word_array+0x10]
            and ecx, 0xffff
            and eax, 0xffff
            and eax, ecx
            jmp L004d0f0c
    L004d0ecb:
            mov ecx, dword ptr [esp + 0x88]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            lea edx, [esp + 0x80]
            lea ecx, [eax + 0x1c]
            call NormalSideOfPlane
            test edi, edi
            je L004d0f0c
            mov cx, word ptr [gPow2_word_array]
            or word ptr [esi + ebx*2 + 8], cx
            mov cx, word ptr [esi + ebx*2 + 8]
            test eax, eax
            je L004d0f20
            mov edx, dword ptr [gPow2_word_array+0x10]
            or edx, ecx
            mov word ptr [esi + ebx*2 + 8], dx
    L004d0f0c:
            test eax, eax
            je L004d0f20
    L004d0f10:
            mov eax, dword ptr [esp + 0x28]
            mov eax, dword ptr [eax + 0xc]
            mov cl, byte ptr [eax + 0x18]
            or cl, 2
    L004d0f1d:
            mov byte ptr [eax + 0x18], cl
    L004d0f20:
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [ecx + 0xc]
            mov dl, byte ptr [eax + 0x18]
            test dl, dl
            je L004d0fda
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [eax + 0xbc]
            mov edx, dword ptr [ecx + 0xc]
            xor eax, eax
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            mov dword ptr [edx + 0x30], eax
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [edx + 0x34], eax
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [edx + 0x38], eax
            mov eax, dword ptr [esp + 0x44]
            mov edx, dword ptr [ecx + 0xc]
            fadd dword ptr [eax]
            fxch st(3)
            fstp dword ptr [esp + 0x70]
            fxch st(2)
            fstp dword ptr [edx + 0x3c]
            fld dword ptr [eax + 4]
            fadd dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 0xc]
            fstp dword ptr [edx + 0x40]
            fld dword ptr [eax + 8]
            mov eax, dword ptr [ecx + 0xc]
            fadd st(0), st(1)
            fstp dword ptr [eax + 0x44]
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 0xc]
            fstp st(0)
            mov esi, dword ptr [eax + 0x34]
            mov dword ptr [edx + 0xa4], esi
            mov edx, dword ptr [ecx + 0xc]
            mov esi, dword ptr [eax + 0x38]
            mov dword ptr [edx + 0xa8], esi
            mov ecx, dword ptr [ecx + 0xc]
            mov edx, dword ptr [eax + 0x3c]
            mov dword ptr [ecx + 0xac], edx
            jmp L004d0fda
    L004d0fd8:
            fstp st(0)
    L004d0fda:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0xe0]
            mov esi, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cl, byte ptr [edx + 4]
            inc eax
            add esi, 0x50
            cmp eax, ecx
            mov dword ptr [esp + 0xe0], eax
            mov dword ptr [esp + 0x10], esi
            jl L004cfcc7
    L004d1005:
            fld dword ptr [esp + 0x18]
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
    L004d1011:
            fld dword ptr [gPedProximity_no_hit_distance]
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
            nop
    }
}
