/* Original assembly of BrModelUpdate. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051f950
void C2_NAKED C2_HOOK_CDECL BrModelUpdate(br_model* model, br_uint_16 flags) {
    __asm {
            sub esp, 0x40
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x50]
            push edi
            test byte ptr [esi + 0x20], 0x40
            jne L00520550
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L0051f973
            mov eax, dword ptr [esi + 8]
            test eax, eax
            jne L0051f98d
    L0051f973:
            mov eax, dword ptr [esi + 4]
            test eax, eax
            jne L0051f97f
            mov eax, offset gMatchString_006632dc
    L0051f97f:
            push eax
            push offset gMatchFloat_006632e4
            call BrFailure
            add esp, 8
    L0051f98d:
            mov ebx, dword ptr [esp + 0x58]
            test bh, 1
            je L0051f99d
            or ebx, 1
            mov dword ptr [esp + 0x58], ebx
    L0051f99d:
            mov ax, word ptr [esi + 0x20]
            test al, 6
            je L0051f9ab
            or al, 0x80
            mov word ptr [esi + 0x20], ax
    L0051f9ab:
            test byte ptr [esi + 0x21], 4
            jne L0051faa2
            test bl, 0x41
            je L0051faa2
            mov ecx, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [esi + 0x10]
            mov dword ptr [esp + 0x54], 0
            test eax, eax
            jle L0051fa1a
            mov edx, eax
    L0051f9d5:
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [esp + 0x54]
            fnstsw ax
            test ah, 0x41
            jne L0051fa12
            fstp dword ptr [esp + 0x54]
            jmp L0051fa14
    L0051fa12:
            fstp st(0)
    L0051fa14:
            add ecx, 0x28
            dec edx
            jne L0051f9d5
    L0051fa1a:
            mov eax, dword ptr [esp + 0x54]
            push eax
            call BrFloatSqrt
            mov ecx, 0xffffffcc
            add esp, 4
            fstp dword ptr [esi + 0x30]
            lea eax, [esi + 0x34]
            sub ecx, esi
            mov edx, 3
    L0051fa39:
            mov ebx, dword ptr [esi + 8]
            lea edi, [ecx + eax]
            add eax, 4
            dec edx
            fld dword ptr [edi + ebx]
            fst dword ptr [eax + 8]
            fstp dword ptr [eax - 4]
            jne L0051fa39
            mov ebp, dword ptr [esi + 8]
            mov ebx, 1
            add ebp, 0x28
            cmp word ptr [esi + 0x10], bx
            jbe L0051fa9e
    L0051fa5f:
            mov edx, ebp
            lea ecx, [esi + 0x34]
            mov edi, 3
    L0051fa69:
            _emit 0xd9
        _emit 0x02
            fcom dword ptr [ecx + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L0051fa78
            fst dword ptr [ecx + 0xc]
    L0051fa78:
            _emit 0xd8
        _emit 0x11
            fnstsw ax
            test ah, 1
            je L0051fa85
            _emit 0xd9
        _emit 0x19
            jmp L0051fa87
    L0051fa85:
            fstp st(0)
    L0051fa87:
            add edx, 4
            add ecx, 4
            dec edi
            jne L0051fa69
            xor ecx, ecx
            inc ebx
            mov cx, word ptr [esi + 0x10]
            add ebp, 0x28
            cmp ebx, ecx
            jl L0051fa5f
    L0051fa9e:
            mov ebx, dword ptr [esp + 0x58]
    L0051faa2:
            mov edi, dword ptr [esi + 0x4c]
            xor ebp, ebp
            cmp edi, ebp
            mov dword ptr [esp + 0x10], edi
            je L0051fccf
            mov edx, ebx
            and edx, 0xffff
            test edx, 0xffffffd0
            jne L0051fccf
            cmp dword ptr [esi + 8], ebp
            je L0051fc0c
            test bl, 0xf
            je L0051fc0c
            cmp word ptr [edi + 8], bp
            mov dword ptr [esp + 0x54], ebp
            jbe L0051fc0c
    L0051fae7:
            mov eax, dword ptr [edi + 0x18]
            xor edx, edx
            cmp word ptr [ebp + eax + 0x1e], dx
            jbe L0051fbf2
            mov ecx, dword ptr [esp + 0x58]
            and ebx, 1
            and ecx, 2
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x34], ecx
            mov ecx, dword ptr [esp + 0x58]
            and ecx, 4
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x2c], ecx
            mov ecx, dword ptr [esp + 0x58]
            and ecx, 8
            mov dword ptr [esp + 0x28], ecx
    L0051fb23:
            mov ecx, dword ptr [ebp + eax + 0x10]
            mov edi, dword ptr [esp + 0x14]
            add ecx, edi
            mov edi, dword ptr [ebp + eax + 0x18]
            xor eax, eax
            mov ax, word ptr [edi + edx*2]
            mov edi, dword ptr [esi + 8]
            test bx, bx
            lea eax, [eax + eax*4]
            lea edi, [edi + eax*8]
            je L0051fb5e
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esi + 0x14]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edi + 4]
            fsub dword ptr [esi + 0x18]
            fstp dword ptr [ecx + 4]
            fld dword ptr [edi + 8]
            fsub dword ptr [esi + 0x1c]
            fstp dword ptr [ecx + 8]
    L0051fb5e:
            cmp word ptr [esp + 0x34], 0
            je L0051fb94
            xor eax, eax
            xor ebx, ebx
            mov al, byte ptr [edi + 0x15]
            mov bl, byte ptr [edi + 0x16]
            mov ah, byte ptr [edi + 0x14]
            shl eax, 8
            or eax, ebx
            xor ebx, ebx
            mov bl, byte ptr [edi + 0x17]
            shl eax, 8
            or eax, ebx
            mov ebx, dword ptr [esp + 0x10]
            mov ebx, dword ptr [ebx + 0x18]
            mov ebx, dword ptr [ebp + ebx + 0x14]
            mov dword ptr [ebx + edx*4], eax
            mov ebx, dword ptr [esp + 0x30]
    L0051fb94:
            cmp word ptr [esp + 0x2c], 0
            je L0051fba8
            mov eax, dword ptr [edi + 0xc]
            mov dword ptr [ecx + 0xc], eax
            mov eax, dword ptr [edi + 0x10]
            mov dword ptr [ecx + 0x10], eax
    L0051fba8:
            cmp word ptr [esp + 0x28], 0
            je L0051fbc8
            test byte ptr [esi + 0x21], 2
            je L0051fbc8
            fld dword ptr [edi + 0x1c]
            fstp dword ptr [ecx + 0x14]
            fld dword ptr [edi + 0x20]
            fstp dword ptr [ecx + 0x18]
            fld dword ptr [edi + 0x24]
            fstp dword ptr [ecx + 0x1c]
    L0051fbc8:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x10]
            add eax, 0x20
            inc edx
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ecx + 0x18]
            xor ecx, ecx
            mov cx, word ptr [ebp + eax + 0x1e]
            cmp edx, ecx
            jl L0051fb23
            mov edi, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x58]
    L0051fbf2:
            mov eax, dword ptr [esp + 0x54]
            xor edx, edx
            mov dx, word ptr [edi + 8]
            inc eax
            add ebp, 0x24
            cmp eax, edx
            mov dword ptr [esp + 0x54], eax
            jl L0051fae7
    L0051fc0c:
            mov eax, dword ptr [esi + 0xc]
            xor edx, edx
            cmp eax, edx
            je L0051fcaf
            and ebx, 0x20
            cmp bx, dx
            mov dword ptr [esp + 0x34], ebx
            je L0051fcab
            cmp word ptr [edi + 8], dx
            mov dword ptr [esp + 0x54], edx
            jbe L0051fcab
    L0051fc33:
            mov ecx, dword ptr [edi + 0x18]
            xor ebp, ebp
            cmp word ptr [edx + ecx + 0x1c], bp
            jbe L0051fc91
    L0051fc3f:
            mov edi, dword ptr [edx + ecx + 0xc]
            xor eax, eax
            test bx, bx
            mov ax, word ptr [edi + ebp*2]
            mov edi, dword ptr [esi + 0xc]
            lea eax, [eax + eax*4]
            lea edi, [edi + eax*8]
            je L0051fc7e
            xor eax, eax
            xor ebx, ebx
            mov al, byte ptr [edi + 0xd]
            mov bl, byte ptr [edi + 0xe]
            mov ah, byte ptr [edi + 0xc]
            mov ecx, dword ptr [edx + ecx + 8]
            shl eax, 8
            or eax, ebx
            xor ebx, ebx
            mov bl, byte ptr [edi + 0xf]
            shl eax, 8
            or eax, ebx
            mov ebx, dword ptr [esp + 0x34]
            mov dword ptr [ecx + ebp*4], eax
    L0051fc7e:
            mov eax, dword ptr [esp + 0x10]
            inc ebp
            mov ecx, dword ptr [eax + 0x18]
            xor eax, eax
            mov ax, word ptr [edx + ecx + 0x1c]
            cmp ebp, eax
            jl L0051fc3f
    L0051fc91:
            mov edi, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x54]
            xor ecx, ecx
            inc eax
            mov cx, word ptr [edi + 8]
            add edx, 0x24
            cmp eax, ecx
            mov dword ptr [esp + 0x54], eax
            jl L0051fc33
    L0051fcab:
            mov ebx, dword ptr [esp + 0x58]
    L0051fcaf:
            test bl, 1
            je L0052045c
            test byte ptr [esi + 0x21], 2
            jne L0051fcc4
            push edi
            call RegenerateVertexNormals
    L0051fcc4:
            push edi
            call RegenerateFaceNormals
            jmp L0052045c
    L0051fccf:
            mov edi, dword ptr [esi + 0xc]
            cmp edi, ebp
            je L00520550
            mov ebx, dword ptr [esi + 8]
            cmp ebx, ebp
            je L00520550
            xor ebp, ebp
            cmp word ptr [esi + 0x12], bp
            jbe L0051fde8
    L0051fcf1:
            xor eax, eax
            mov ax, word ptr [edi + 4]
            lea edx, [eax + eax*4]
            lea eax, [ebx + edx*8]
            push eax
            xor eax, eax
            mov ax, word ptr [edi + 2]
            lea ecx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edi]
            lea edx, [ebx + ecx*8]
            lea eax, [eax + eax*4]
            push edx
            lea edx, [esp + 0x48]
            lea ecx, [ebx + eax*8]
            push ecx
            push edx
            call BrPlaneEquation
            fld dword ptr [esp + 0x50]
            _emit 0xd8
        _emit 0x1d
        _emit 0x78
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            add esp, 0x10
            fnstsw ax
            test ah, 0x41
            je L0051fd3d
            _emit 0xd9
        _emit 0x05
        _emit 0x7c
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            jmp L0051fd5a
    L0051fd3d:
            fld dword ptr [esp + 0x40]
            _emit 0xd8
        _emit 0x1d
        _emit 0x80
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L0051fd56
            _emit 0xd9
        _emit 0x05
        _emit 0x80
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            jmp L0051fd5a
    L0051fd56:
            fld dword ptr [esp + 0x40]
    L0051fd5a:
            fstp dword ptr [edi + 0x18]
            fld dword ptr [esp + 0x44]
            _emit 0xd8
        _emit 0x1d
        _emit 0x78
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L0051fd76
            _emit 0xd9
        _emit 0x05
        _emit 0x7c
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            jmp L0051fd93
    L0051fd76:
            fld dword ptr [esp + 0x44]
            _emit 0xd8
        _emit 0x1d
        _emit 0x80
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L0051fd8f
            _emit 0xd9
        _emit 0x05
        _emit 0x80
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            jmp L0051fd93
    L0051fd8f:
            fld dword ptr [esp + 0x44]
    L0051fd93:
            fstp dword ptr [edi + 0x1c]
            fld dword ptr [esp + 0x48]
            _emit 0xd8
        _emit 0x1d
        _emit 0x78
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L0051fdaf
            _emit 0xd9
        _emit 0x05
        _emit 0x7c
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            jmp L0051fdcc
    L0051fdaf:
            fld dword ptr [esp + 0x48]
            _emit 0xd8
        _emit 0x1d
        _emit 0x80
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L0051fdc8
            _emit 0xd9
        _emit 0x05
        _emit 0x80
        _emit 0xb7
        _emit 0x58
        _emit 0x00
            jmp L0051fdcc
    L0051fdc8:
            fld dword ptr [esp + 0x48]
    L0051fdcc:
            fstp dword ptr [edi + 0x20]
            mov eax, dword ptr [esp + 0x4c]
            xor ecx, ecx
            mov dword ptr [edi + 0x24], eax
            mov cx, word ptr [esi + 0x12]
            inc ebp
            add edi, 0x28
            cmp ebp, ecx
            jl L0051fcf1
    L0051fde8:
            mov ebx, dword ptr [esi + 0xc]
            and word ptr [esi + 0x20], 0x7fff
            xor ebp, ebp
            mov dword ptr [esp + 0x58], ebx
            cmp word ptr [esi + 0x12], bp
            jbe L0051fe41
    L0051fdfd:
            mov eax, dword ptr [ebx + 8]
            test eax, eax
            jne L0051fe08
            or byte ptr [esi + 0x21], 0x80
    L0051fe08:
            xor edi, edi
    L0051fe0a:
            mov dx, word ptr [ebx]
            cmp dx, word ptr [esi + 0x10]
            jb L0051fe22
            push edi
            push ebp
            push offset gMatchFloat_00663318
            call BrFailure
            add esp, 0xc
    L0051fe22:
            inc edi
            add ebx, 2
            cmp edi, 3
            jl L0051fe0a
            mov ebx, dword ptr [esp + 0x58]
            xor eax, eax
            mov ax, word ptr [esi + 0x12]
            inc ebp
            add ebx, 0x28
            cmp ebp, eax
            mov dword ptr [esp + 0x58], ebx
            jl L0051fdfd
    L0051fe41:
            mov ax, word ptr [esi + 0x20]
            mov dword ptr [esp + 0x20], 0x5209f0
            test al, 1
            jne L0051fe59
            mov dword ptr [esp + 0x20], 0x5208e0
    L0051fe59:
            test ah, 1
            je L0051fe82
            xor ecx, ecx
            mov dword ptr [esp + 0x18], 0x520b50
            mov cx, word ptr [esi + 0x2c]
            mov dword ptr [esp + 0x58], ecx
            fild dword ptr [esp + 0x58]
            fmul qword ptr [gMatchDouble_0058b798]
            fcos
            fstp dword ptr [esp + 0x14]
            jmp L0051fe92
    L0051fe82:
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x18], 0x520a90
    L0051fe92:
            xor eax, eax
            mov dword ptr [compareModel], esi
            mov ax, word ptr [esi + 0x12]
            lea ebp, [eax + eax*2]
            mov edi, ebp
            mov dword ptr [esp + 0x30], ebp
            lea edx, [eax + ebp*4]
            add edi, edx
            shl edi, 2
            push edi
            call BrScratchAllocate
            add esp, 4
            mov dword ptr [esp + 0x28], eax
            push edi
            push 0
            push eax
            call BrMemSet
            mov eax, dword ptr [esp + 0x34]
            mov ebx, ebp
            shl ebx, 4
            add ebx, eax
            xor edi, edi
            add esp, 0xc
            cmp word ptr [esi + 0x12], di
            lea ecx, [ebx + ebp*4]
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x58], ecx
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x24], ecx
            jbe L0051ff4f
            mov edx, dword ptr [esp + 0x58]
            mov ebp, ebx
            mov dword ptr [esp + 0x54], edx
            jmp L0051fefd
    L0051fef9:
            mov ebp, dword ptr [esp + 0x34]
    L0051fefd:
            mov edx, dword ptr [esp + 0x54]
            mov ebx, 3
            mov dword ptr [edx], ecx
            mov edx, ebp
            add ebp, 0xc
            mov dword ptr [esp + 0x34], ebp
    L0051ff11:
            mov bp, word ptr [ecx]
            mov word ptr [eax + 0xe], di
            mov word ptr [eax + 0xc], bp
            mov dword ptr [edx], eax
            add ecx, 2
            add edx, 4
            add eax, 0x10
            dec ebx
            jne L0051ff11
            mov ecx, dword ptr [esp + 0x54]
            xor edx, edx
            mov dx, word ptr [esi + 0x12]
            add ecx, 4
            mov dword ptr [esp + 0x54], ecx
            mov ecx, dword ptr [esp + 0x24]
            inc edi
            add ecx, 0x28
            cmp edi, edx
            mov dword ptr [esp + 0x24], ecx
            jl L0051fef9
            mov ebx, dword ptr [esp + 0x10]
    L0051ff4f:
            mov ecx, dword ptr [esp + 0x58]
            xor eax, eax
            mov ax, word ptr [esi + 0x12]
            push offset FacesCompare
            push 4
            push eax
            push ecx
            call BrQsort
            mov ebp, dword ptr [esp + 0x40]
            add esp, 0x10
            push offset TVCompare_XYZ
            push 4
            push ebp
            push ebx
            call BrQsort
            add esp, 0x10
            xor edi, edi
            dec ebp
            mov dword ptr [esp + 0x2c], edi
            test ebp, ebp
            mov dword ptr [esp + 0x1c], ebp
            jle L0051ffe9
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x54], 4
            lea ebp, [ebx + 4]
    L0051ff9d:
            lea edx, [ebp - 4]
            push ebp
            push edx
            call TVCompare_XYZ
            add esp, 8
            test eax, eax
            je L0051ffd0
            mov eax, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x14]
            push ebp
            lea ecx, [ebx + eax]
            push ecx
            push edx
            push esi
            call dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x54]
            lea eax, [edi + 1]
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x24], ecx
    L0051ffd0:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x1c]
            inc edi
            add edx, 4
            add ebp, 4
            cmp edi, eax
            mov dword ptr [esp + 0x54], edx
            jl L0051ff9d
            mov ebp, eax
    L0051ffe9:
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x58]
            push edx
            mov edx, dword ptr [esp + 0x18]
            lea ecx, [ebx + eax*4]
            push ecx
            push edx
            push esi
            call dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x30]
            push edi
            push 4
            push eax
            push ebx
            call BrQsort
            add esp, 0x10
            mov dword ptr [esp + 0x54], 1
            test ebp, ebp
            jle L00520044
            mov dword ptr [esp + 0x30], ebp
    L00520025:
            lea ebp, [ebx + 4]
            push ebp
            push ebx
            call edi
            add esp, 8
            test eax, eax
            je L00520037
            inc dword ptr [esp + 0x54]
    L00520037:
            mov eax, dword ptr [esp + 0x30]
            mov ebx, ebp
            dec eax
            mov dword ptr [esp + 0x30], eax
            jne L00520025
    L00520044:
            xor eax, eax
            mov ebx, 1
            mov ax, word ptr [esi + 0x12]
            mov dword ptr [esp + 0x14], ebx
            cmp eax, ebx
            jle L00520079
            mov ecx, dword ptr [esp + 0x58]
            lea edx, [eax - 1]
            add ecx, 4
    L00520061:
            mov edi, dword ptr [ecx]
            mov ebp, dword ptr [ecx - 4]
            mov edi, dword ptr [edi + 8]
            cmp edi, dword ptr [ebp + 8]
            je L0052006f
            inc ebx
    L0052006f:
            add ecx, 4
            dec edx
            jne L00520061
            mov dword ptr [esp + 0x14], ebx
    L00520079:
            mov ecx, dword ptr [esp + 0x54]
            mov edx, eax
            lea ebx, [ebx + ebx*8]
            lea ebp, [eax*4 + 0x1f]
            shl edx, 3
            sub edx, eax
            lea ebx, [ebx*4 + 0x1f]
            mov dword ptr [esp + 0x30], ebx
            mov ebx, ecx
            lea edi, [edx*4 + 0x1f]
            lea edx, [ecx*4 + 0x1f]
            shl ebx, 5
            mov dword ptr [esp + 0x18], edx
            add ebx, 0x1f
            add ecx, eax
            and edx, 0xffffffe0
            mov dword ptr [esp + 0x2c], ebx
            mov eax, edi
            lea ebx, [edx + ecx*2 + 0x20]
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x2c]
            and al, 0xe0
            add ebx, eax
            mov eax, dword ptr [esi + 0x4c]
            and ecx, 0xffffffe0
            mov dword ptr [esp + 0x38], ebp
            add ebx, ecx
            and ebp, 0xffffffe0
            add ebx, ebp
            and edx, 0xffffffe0
            add ebx, edx
            test eax, eax
            je L005200fc
            cmp ebx, dword ptr [eax]
            jbe L005200fc
            push eax
            call BrResFree
            add esp, 4
            mov dword ptr [esi + 0x4c], 0
    L005200fc:
            mov eax, dword ptr [esi + 0x4c]
            test eax, eax
            jne L00520114
            push 0x2a
            push ebx
            push esi
            call BrResAllocate
            mov dword ptr [esi + 0x4c], eax
            add esp, 0xc
            mov dword ptr [eax], ebx
    L00520114:
            mov ebp, dword ptr [esi + 0x4c]
            mov ecx, dword ptr [esp + 0x30]
            mov eax, ebp
            add ebp, 0x20
            and ecx, 0xffffffe0
            mov edx, ebp
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x2c]
            and edi, 0xffffffe0
            mov dword ptr [esp + 0x3c], ebp
            add ebp, edi
            and ecx, 0xffffffe0
            mov dword ptr [esp + 0x24], ebp
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x30], ebp
            and ecx, 0xffffffe0
            mov dword ptr [eax + 0x18], edx
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x38]
            and ecx, 0xffffffe0
            mov dword ptr [esp + 0x2c], ebp
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x54]
            xor ebx, ebx
            mov dword ptr [esp + 0x34], edx
            lea ecx, [ebp + ecx*2]
            mov dword ptr [esp + 0x38], ecx
            mov cx, word ptr [esp + 0x14]
            mov word ptr [eax + 8], cx
            and word ptr [esi + 0x20], 0xefff
            cmp word ptr [esi + 0x12], bx
            jbe L00520250
            lea edi, [edx + 0x1c]
    L00520188:
            mov eax, dword ptr [esp + 0x3c]
            mov edx, ebx
            shl edx, 3
            sub edx, ebx
            lea ecx, [eax + edx*4]
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [edi - 0x18], ecx
            mov ecx, dword ptr [esp + 0x38]
            lea eax, [edx + ebx*4]
            mov dword ptr [edi - 0x14], eax
            mov eax, dword ptr [esp + 0x58]
            lea edx, [ecx + ebx*2]
            lea eax, [eax + ebx*4]
            mov dword ptr [edi - 0x10], edx
            mov dword ptr [esp + 0x54], eax
            mov ecx, dword ptr [eax]
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            je L005201e3
            mov edx, dword ptr [eax + 0x98]
            mov eax, dword ptr [esp + 0x54]
            mov dword ptr [edi - 0x1c], edx
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [ecx + 8]
            push edx
            call IsMaterialTransparent
            test eax, eax
            je L005201ea
            or byte ptr [esi + 0x21], 0x10
            jmp L005201ea
    L005201e3:
            mov dword ptr [edi - 0x1c], 0
    L005201ea:
            xor eax, eax
            mov word ptr [edi], 0
            mov ax, word ptr [esi + 0x12]
            cmp ebx, eax
            jge L0052023f
            mov ecx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x18], ecx
    L00520201:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x54]
            mov eax, dword ptr [edx]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [eax + 8]
            cmp ecx, dword ptr [edx + 8]
            jne L0052023f
            xor edx, edx
            push esi
            mov dx, word ptr [edi]
            push eax
            lea eax, [edi - 0x1c]
            push edx
            push eax
            call CopyFace
            inc word ptr [edi]
            mov edx, dword ptr [esp + 0x18]
            xor eax, eax
            inc ebx
            mov ax, word ptr [esi + 0x12]
            add edx, 4
            cmp ebx, eax
            mov dword ptr [esp + 0x18], edx
            jl L00520201
    L0052023f:
            xor ecx, ecx
            add edi, 0x24
            mov cx, word ptr [esi + 0x12]
            cmp ebx, ecx
            jl L00520188
    L00520250:
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x30]
            push esi
            mov dword ptr [eax + 0x10], edx
            mov edx, dword ptr [esp + 0x14]
            lea edi, [eax + 0x1e]
            mov dword ptr [eax + 0x14], ecx
            mov dword ptr [eax + 0x18], ebp
            xor ebx, ebx
            mov word ptr [edi], 1
            mov ecx, dword ptr [edx]
            push ecx
            push ebx
            push eax
            call CopyVertex
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x2c], ebx
            cmp eax, ebx
            mov dword ptr [esp + 0x58], ebx
            jle L00520377
            mov edx, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x10]
            add ebp, 2
            add edx, 4
            add ecx, 0x20
            mov dword ptr [esp + 0x18], ebp
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x54], ecx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x2c], eax
    L005202bb:
            mov edx, dword ptr [ebx]
            xor eax, eax
            lea ebp, [ebx + 4]
            mov ax, word ptr [edx + 0xe]
            mov edx, dword ptr [ebp]
            lea ecx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edx + 0xe]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [eax + ecx*8 + 8]
            cmp ecx, dword ptr [eax + edx*8 + 8]
            je L005202ff
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x18]
            add edi, 0x24
            mov dword ptr [edi - 0xe], edx
            mov dword ptr [edi - 0xa], eax
            mov dword ptr [edi - 6], ecx
            mov word ptr [edi], 0
    L005202ff:
            mov edx, dword ptr [esp + 0x58]
            push ebp
            push ebx
            mov dword ptr [esp + 0x44], edx
            call dword ptr [esp + 0x28]
            add esp, 8
            test eax, eax
            je L0052035b
            mov edx, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x58]
            add edx, 0x20
            add ecx, 4
            mov dword ptr [esp + 0x54], edx
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [ebx]
            inc eax
            add edx, 2
            mov dword ptr [esp + 0x58], eax
            mov word ptr [ecx + 0xc], ax
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [ebp]
            xor eax, eax
            mov ax, word ptr [edi]
            push esi
            push edx
            lea ecx, [edi - 0x1e]
            push eax
            push ecx
            call CopyVertex
            inc word ptr [edi]
    L0052035b:
            mov edx, dword ptr [ebx]
            mov ax, word ptr [esp + 0x3c]
            mov ebx, ebp
            mov word ptr [edx + 0xc], ax
            mov eax, dword ptr [esp + 0x30]
            dec eax
            mov dword ptr [esp + 0x30], eax
            jne L005202bb
    L00520377:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [ecx + edx*4]
            mov cx, word ptr [esp + 0x58]
            mov word ptr [eax + 0xc], cx
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jle L00520422
            mov edx, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x54], eax
            lea ecx, [edx + 0xc]
    L005203a2:
            xor ebx, ebx
            cmp word ptr [ecx + 0x10], bx
            mov dword ptr [esp + 0x58], ebx
            jbe L00520414
            xor edi, edi
    L005203b0:
            mov eax, dword ptr [ecx + 4]
            mov edx, dword ptr [esp + 0x24]
            mov ebp, dword ptr [ecx]
            sub eax, edx
            xor edx, edx
            add edi, 0x1c
            mov dx, word ptr [ebp + ebx*2]
            mov ebx, dword ptr [esp + 0x28]
            mov ebp, dword ptr [ecx - 8]
            lea edx, [edx + edx*2]
            shl edx, 4
            add edx, ebx
            sar eax, 5
            mov bx, word ptr [edx + 0xc]
            sub bx, ax
            mov word ptr [edi + ebp - 0x1c], bx
            mov bx, word ptr [edx + 0x1c]
            mov ebp, dword ptr [ecx - 8]
            sub bx, ax
            mov word ptr [edi + ebp - 0x1a], bx
            mov dx, word ptr [edx + 0x2c]
            mov ebx, dword ptr [esp + 0x58]
            sub dx, ax
            mov eax, dword ptr [ecx - 8]
            inc ebx
            mov dword ptr [esp + 0x58], ebx
            mov word ptr [edi + eax - 0x18], dx
            xor edx, edx
            mov dx, word ptr [ecx + 0x10]
            cmp ebx, edx
            jl L005203b0
    L00520414:
            mov eax, dword ptr [esp + 0x54]
            add ecx, 0x24
            dec eax
            mov dword ptr [esp + 0x54], eax
            jne L005203a2
    L00520422:
            mov eax, dword ptr [esp + 0x28]
            push eax
            call BrScratchFree
            mov edi, dword ptr [esi + 0x4c]
            add esp, 4
            test edi, edi
            je L0052045c
            xor ebx, ebx
            cmp word ptr [edi + 8], bx
            jbe L0052045c
            xor ebp, ebp
    L00520440:
            mov edx, dword ptr [edi + 0x18]
            mov ecx, ebp
            add ecx, edx
            push esi
            push ecx
            call prepareEdges
            xor edx, edx
            inc ebx
            mov dx, word ptr [edi + 8]
            add ebp, 0x24
            cmp ebx, edx
            jl L00520440
    L0052045c:
            test byte ptr [esi + 0x20], 0x80
            jne L00520494
            mov eax, dword ptr [esi + 0xc]
            xor edi, edi
            cmp eax, edi
            je L00520474
            push eax
            call BrResFree
            add esp, 4
    L00520474:
            mov eax, dword ptr [esi + 8]
            cmp eax, edi
            je L00520484
            push eax
            call BrResFree
            add esp, 4
    L00520484:
            mov dword ptr [esi + 0xc], edi
            mov dword ptr [esi + 8], edi
            mov word ptr [esi + 0x12], di
            mov word ptr [esi + 0x10], di
            jmp L00520496
    L00520494:
            xor edi, edi
    L00520496:
            cmp dword ptr [v1db+0xc], edi
            je L00520550
            mov ecx, dword ptr [v1db+0x14]
            cmp ecx, edi
            je L00520550
            mov ax, word ptr [esi + 0x20]
            test al, 0x80
            jne L00520550
            test ah, 8
            je L00520550
            mov eax, dword ptr [esi + 0x50]
            mov dword ptr [esp + 0x40], 0x6e
            cmp eax, edi
            mov dword ptr [esp + 0x44], 1
            mov dword ptr [esp + 0x48], edi
            mov dword ptr [esp + 0x4c], edi
            je L005204f6
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x10]
            mov dword ptr [esi + 0x50], edi
            mov ecx, dword ptr [v1db+0x14]
            add esp, 4
    L005204f6:
            lea eax, [esp + 0x40]
            mov edx, dword ptr [ecx]
            push eax
            mov eax, dword ptr [esi + 0x4c]
            push 0x10b
            push eax
            lea eax, [esp + 0x64]
            push eax
            mov eax, dword ptr [v1db+0xc]
            push eax
            push ecx
            call dword ptr [edx + 0x54]
            add esp, 0x18
            cmp eax, edi
            jne L00520550
            mov eax, dword ptr [esp + 0x58]
            cmp eax, edi
            je L00520550
            lea edx, [esp + 0x54]
            mov dword ptr [esi + 0x50], eax
            mov ecx, dword ptr [eax]
            push 0x6d
            push edx
            push eax
            call dword ptr [ecx + 0x2c]
            add esp, 0xc
            cmp eax, edi
            jne L00520550
            cmp dword ptr [esp + 0x54], edi
            jne L00520550
            mov eax, dword ptr [esi + 0x4c]
            push eax
            call BrResFree
            add esp, 4
            mov dword ptr [esi + 0x4c], edi
    L00520550:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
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
