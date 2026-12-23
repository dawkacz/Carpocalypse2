/* Original assembly of FUN_004f39a0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f39a0
int C2_NAKED C2_HOOK_FASTCALL FUN_004f39a0(tU8* pContext, tU8* pShape_context, float* pVertex_data, tU8* pClip_flags, const tU8** pCorners, br_material* pMaterial, tU16* pQuad_indices, tS16* pOutput_indices) {
    __asm {
            sub esp, 0x6c
            mov eax, dword ptr [esp + 0x80]
            push ebx
            mov ebx, ecx
            push ebp
            mov ebp, dword ptr [edx + 0x18]
            mov ecx, 3
            push esi
            push edi
            mov word ptr [eax], 0
            mov word ptr [eax + 2], 1
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 6], 0
            mov word ptr [eax + 8], cx
            mov word ptr [eax + 0xa], 2
            mov ecx, 0xc
            xor eax, eax
            lea edi, [esp + 0x4c]
            rep stosd
            mov eax, dword ptr [ebp + 8]
            push eax
            call BrResSize
            mov ecx, eax
            mov eax, 0xcccccccd
            mul ecx
            shr edx, 5
            add esp, 4
            mov dword ptr [esp + 0x90], edx
            mov edx, dword ptr [ebp + 0xc]
            push edx
            call BrResSize
            mov ecx, eax
            mov eax, 0xcccccccd
            mul ecx
            mov eax, dword ptr [esp + 0x8c]
            add esp, 4
            shr edx, 5
            mov esi, dword ptr [eax + 4]
            mov edi, dword ptr [eax + 8]
            mov dword ptr [esp + 0x10], edx
            mov edx, dword ptr [eax + 0xc]
            fld dword ptr [esi + 0xc]
            fadd dword ptr [edx + 0xc]
            mov ecx, dword ptr [eax]
            fadd dword ptr [edi + 0xc]
            fadd dword ptr [ecx + 0xc]
            fmul dword ptr [gFloat_0058afb0]
            fld dword ptr [edi + 0x10]
            fadd dword ptr [edx + 0x10]
            mov edx, eax
            mov edi, 4
            fadd dword ptr [esi + 0x10]
            fadd dword ptr [ecx + 0x10]
            fmul dword ptr [gFloat_0058afb0]
    L004f3a5c:
            mov esi, dword ptr [edx]
            fld dword ptr [esi + 0xc]
            fcomp st(2)
            fnstsw ax
            test ah, 1
            je L004f3a6e
            xor ecx, ecx
            jmp L004f3a73
    L004f3a6e:
            mov ecx, 1
    L004f3a73:
            fcom dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 1
            je L004f3a80
            or ecx, 2
    L004f3a80:
            add edx, 4
            dec edi
            mov dword ptr [esp + ecx*4 + 0x4c], esi
            jne L004f3a5c
            fstp st(0)
            fstp st(0)
            xor eax, eax
            lea ecx, [esp + 0x4c]
    L004f3a94:
            cmp dword ptr [ecx], 0
            je L004f49a3
            inc eax
            add ecx, 4
            cmp eax, 4
            jl L004f3a94
            mov esi, dword ptr [esp + 0x84]
            mov dl, byte ptr [esi + 3]
            mov al, byte ptr [esi]
            and dl, byte ptr [esi + 2]
            mov cl, byte ptr [esi + 1]
            and dl, al
            test dl, cl
            je L004f3c6a
            mov eax, offset gMatrix34_006b78a0
            lea ecx, [esp + 0x4c]
    L004f3acb:
            mov edx, dword ptr [ecx]
            mov esi, eax
            add eax, 0xc
            add ecx, 4
            mov edi, dword ptr [edx]
            cmp eax, offset gMatchData_006b78d0
            mov dword ptr [esi], edi
            mov edi, dword ptr [edx + 4]
            mov dword ptr [esi + 4], edi
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esi + 8], edx
            jl L004f3acb
            lea eax, [ebx + 0xc]
            mov edi, dword ptr [esp + 0x94]
            lea esi, [esp + 0x4c]
            mov dword ptr [esp + 0x84], 4
            mov ecx, dword ptr [eax]
            mov dword ptr [gVector3_006a4688], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [gVector3_006a4688+0x4], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [gINT_006a3334], 1
            mov dword ptr [gVector3_006a4688+0x8], eax
    L004f3b28:
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            mov eax, 0x66666667
            imul ecx
            sar edx, 4
            mov eax, dword ptr [esp + 0x84]
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            add esi, 4
            mov word ptr [edi], dx
            add edi, 2
            dec eax
            mov dword ptr [esp + 0x84], eax
            jne L004f3b28
            mov edx, dword ptr [ebx + 0x50]
            mov edi, dword ptr [esp + 0x8c]
            mov ecx, dword ptr [esp + 0x4c]
            mov dword ptr [edx + 8], edi
            mov eax, dword ptr [ebx + 0x50]
            mov edx, ecx
            mov byte ptr [eax + 0x10], 0
            mov esi, dword ptr [ebp + 8]
            sub edx, esi
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [ebx + 0x50]
            mov word ptr [eax], dx
            mov edx, dword ptr [esp + 0x50]
            mov esi, dword ptr [ebp + 8]
            mov eax, 0x66666667
            sub edx, esi
            mov esi, dword ptr [esp + 0x58]
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [ebx + 0x50]
            mov word ptr [eax + 2], dx
            mov eax, dword ptr [ebp + 8]
            mov edx, esi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [ebx + 0x50]
            mov word ptr [eax + 4], dx
            mov edx, dword ptr [ebx + 0x80]
            mov dword ptr [edx + 8], edi
            mov eax, dword ptr [ebx + 0x80]
            mov byte ptr [eax + 0x10], 0
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            mov eax, 0x66666667
            imul ecx
            mov eax, dword ptr [ebx + 0x80]
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [eax], dx
            mov ecx, dword ptr [ebp + 8]
            sub esi, ecx
            mov eax, 0x66666667
            imul esi
            mov eax, dword ptr [ebx + 0x80]
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov ecx, dword ptr [esp + 0x54]
            mov word ptr [eax + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, 0x66666667
            imul ecx
            mov eax, dword ptr [ebx + 0x80]
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [eax + 4], dx
            mov ecx, dword ptr [ebx + 0x50]
            mov eax, 1
            mov byte ptr [ecx + 0x10], 4
            mov edx, dword ptr [ebx + 0x80]
            mov byte ptr [edx + 0x10], 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3c6a:
            mov edx, dword ptr [esp + 0x80]
            test al, al
            je L004f3c83
            test cl, cl
            je L004f3c83
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x5c], eax
            jmp L004f3cc7
    L004f3c83:
            mov cx, word ptr [ebp + 0x10]
            mov esi, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, esi
            jl L004f3ca5
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3ca5:
            mov esi, dword ptr [ebp + 8]
            lea eax, [eax + eax*4]
            inc ecx
            lea edi, [esi + eax*8]
            mov word ptr [ebp + 0x10], cx
            mov ecx, 0xa
            mov esi, edx
            mov dword ptr [esp + 0x5c], edi
            rep movsd
            mov esi, dword ptr [esp + 0x84]
    L004f3cc7:
            mov al, byte ptr [esi + 2]
            test al, al
            je L004f3cdf
            mov al, byte ptr [esi + 1]
            test al, al
            je L004f3cdf
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x60], ecx
            jmp L004f3d24
    L004f3cdf:
            mov cx, word ptr [ebp + 0x10]
            mov esi, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, esi
            jl L004f3d01
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3d01:
            mov esi, dword ptr [ebp + 8]
            lea eax, [eax + eax*4]
            inc ecx
            lea edi, [esi + eax*8]
            mov word ptr [ebp + 0x10], cx
            lea esi, [edx + 0x28]
            mov ecx, 0xa
            mov dword ptr [esp + 0x60], edi
            rep movsd
            mov esi, dword ptr [esp + 0x84]
    L004f3d24:
            mov al, byte ptr [esi + 3]
            test al, al
            je L004f3d3a
            cmp byte ptr [esi], 0
            je L004f3d3a
            mov ecx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x64], ecx
            jmp L004f3d7f
    L004f3d3a:
            mov cx, word ptr [ebp + 0x10]
            mov esi, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, esi
            jl L004f3d5c
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3d5c:
            mov esi, dword ptr [ebp + 8]
            lea eax, [eax + eax*4]
            inc ecx
            lea edi, [esi + eax*8]
            mov word ptr [ebp + 0x10], cx
            lea esi, [edx + 0x50]
            mov ecx, 0xa
            mov dword ptr [esp + 0x64], edi
            rep movsd
            mov esi, dword ptr [esp + 0x84]
    L004f3d7f:
            mov al, byte ptr [esi + 2]
            test al, al
            je L004f3d97
            mov al, byte ptr [esi + 3]
            test al, al
            je L004f3d97
            mov ecx, dword ptr [esp + 0x58]
            mov dword ptr [esp + 0x68], ecx
            jmp L004f3ddc
    L004f3d97:
            mov cx, word ptr [ebp + 0x10]
            mov esi, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, esi
            jl L004f3db9
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3db9:
            mov esi, dword ptr [ebp + 8]
            lea eax, [eax + eax*4]
            inc ecx
            lea edi, [esi + eax*8]
            mov word ptr [ebp + 0x10], cx
            lea esi, [edx + 0x78]
            mov ecx, 0xa
            mov dword ptr [esp + 0x68], edi
            rep movsd
            mov esi, dword ptr [esp + 0x84]
    L004f3ddc:
            mov al, byte ptr [esi + 1]
            test al, al
            je L004f3df0
            mov ecx, dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x6c], ecx
            jmp L004f3e7b
    L004f3df0:
            mov esi, dword ptr [esp + 0x60]
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, 0xa
            lea edi, [esp + 0x24]
            rep movsd
            fld dword ptr [esp + 0x30]
            fsub dword ptr [eax + 0xc]
            mov ecx, dword ptr [esp + 0x50]
            lea edx, [esp + 0x24]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 0xc]
            push edx
            lea edx, [esp + 0x34]
            fdivp st(1), st(0)
            fld dword ptr [ecx + 0x10]
            fsub dword ptr [eax + 0x10]
            mov ecx, ebx
            fmulp st(1), st(0)
            fadd dword ptr [eax + 0x10]
            fstp dword ptr [esp + 0x38]
            call FUN_004f36c0
            mov cx, word ptr [ebp + 0x10]
            mov edx, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, edx
            jl L004f3e57
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3e57:
            mov edx, dword ptr [ebp + 8]
            lea eax, [eax + eax*4]
            inc ecx
            lea esi, [esp + 0x24]
            lea edi, [edx + eax*8]
            mov word ptr [ebp + 0x10], cx
            mov ecx, 0xa
            mov dword ptr [esp + 0x6c], edi
            rep movsd
            mov esi, dword ptr [esp + 0x84]
    L004f3e7b:
            mov al, byte ptr [esi + 2]
            test al, al
            je L004f3e8f
            mov eax, dword ptr [esp + 0x68]
            mov dword ptr [esp + 0x70], eax
            jmp L004f3f1a
    L004f3e8f:
            mov esi, dword ptr [esp + 0x68]
            mov eax, dword ptr [esp + 0x50]
            mov ecx, 0xa
            lea edi, [esp + 0x24]
            rep movsd
            fld dword ptr [esp + 0x34]
            fsub dword ptr [eax + 0x10]
            mov ecx, dword ptr [esp + 0x58]
            lea edx, [esp + 0x30]
            fld dword ptr [ecx + 0x10]
            fsub dword ptr [eax + 0x10]
            fdivp st(1), st(0)
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 0xc]
            lea ecx, [esp + 0x24]
            push ecx
            mov ecx, ebx
            fmulp st(1), st(0)
            fadd dword ptr [eax + 0xc]
            fstp dword ptr [esp + 0x34]
            call FUN_004f36c0
            mov cx, word ptr [ebp + 0x10]
            mov edx, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, edx
            jl L004f3ef6
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3ef6:
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ebp + 8]
            inc ecx
            lea esi, [esp + 0x24]
            lea edi, [eax + edx*8]
            mov word ptr [ebp + 0x10], cx
            mov ecx, 0xa
            mov dword ptr [esp + 0x70], edi
            rep movsd
            mov esi, dword ptr [esp + 0x84]
    L004f3f1a:
            mov al, byte ptr [esi + 3]
            test al, al
            je L004f3f2e
            mov ecx, dword ptr [esp + 0x64]
            mov dword ptr [esp + 0x74], ecx
            jmp L004f3fb9
    L004f3f2e:
            mov esi, dword ptr [esp + 0x64]
            mov eax, dword ptr [esp + 0x58]
            mov ecx, 0xa
            lea edi, [esp + 0x24]
            rep movsd
            fld dword ptr [esp + 0x30]
            fsub dword ptr [eax + 0xc]
            mov ecx, dword ptr [esp + 0x54]
            lea edx, [esp + 0x24]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 0xc]
            push edx
            lea edx, [esp + 0x34]
            fdivp st(1), st(0)
            fld dword ptr [ecx + 0x10]
            fsub dword ptr [eax + 0x10]
            mov ecx, ebx
            fmulp st(1), st(0)
            fadd dword ptr [eax + 0x10]
            fstp dword ptr [esp + 0x38]
            call FUN_004f36c0
            mov cx, word ptr [ebp + 0x10]
            mov edx, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, edx
            jl L004f3f95
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f3f95:
            mov edx, dword ptr [ebp + 8]
            lea eax, [eax + eax*4]
            inc ecx
            lea esi, [esp + 0x24]
            lea edi, [edx + eax*8]
            mov word ptr [ebp + 0x10], cx
            mov ecx, 0xa
            mov dword ptr [esp + 0x74], edi
            rep movsd
            mov esi, dword ptr [esp + 0x84]
    L004f3fb9:
            cmp byte ptr [esi], 0
            je L004f3fcb
            mov eax, dword ptr [esp + 0x5c]
            mov dword ptr [esp + 0x78], eax
            jmp L004f404f
    L004f3fcb:
            mov esi, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x54]
            mov ecx, 0xa
            lea edi, [esp + 0x24]
            rep movsd
            fld dword ptr [esp + 0x34]
            fsub dword ptr [eax + 0x10]
            mov ecx, dword ptr [esp + 0x4c]
            lea edx, [esp + 0x30]
            fld dword ptr [ecx + 0x10]
            fsub dword ptr [eax + 0x10]
            fdivp st(1), st(0)
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 0xc]
            lea ecx, [esp + 0x24]
            push ecx
            mov ecx, ebx
            fmulp st(1), st(0)
            fadd dword ptr [eax + 0xc]
            fstp dword ptr [esp + 0x34]
            call FUN_004f36c0
            mov cx, word ptr [ebp + 0x10]
            mov edx, dword ptr [esp + 0x90]
            mov eax, ecx
            and eax, 0xffff
            cmp eax, edx
            jl L004f4032
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f4032:
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ebp + 8]
            inc ecx
            lea esi, [esp + 0x24]
            lea edi, [eax + edx*8]
            mov word ptr [ebp + 0x10], cx
            mov ecx, 0xa
            mov dword ptr [esp + 0x78], edi
            rep movsd
    L004f404f:
            mov eax, dword ptr [ebx + 0x50]
            mov esi, dword ptr [esp + 0x8c]
            mov edi, dword ptr [esp + 0x68]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [eax + 8], esi
            mov edx, dword ptr [ebx + 0x50]
            mov dword ptr [esp + 0x90], ecx
            mov ecx, dword ptr [esp + 0x5c]
            mov eax, 0x66666667
            mov byte ptr [edx + 0x10], 0
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            imul ecx
            mov ecx, dword ptr [ebx + 0x50]
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ecx], dx
            mov ecx, dword ptr [esp + 0x60]
            mov eax, dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, 0x66666667
            imul ecx
            mov ecx, dword ptr [ebx + 0x50]
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ecx + 2], dx
            mov edx, dword ptr [ebp + 8]
            mov ecx, edi
            sub ecx, edx
            imul ecx
            mov ecx, dword ptr [ebx + 0x50]
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ecx + 4], dx
            mov edx, dword ptr [ebx + 0x80]
            mov ecx, dword ptr [esp + 0x5c]
            mov dword ptr [edx + 8], esi
            mov eax, dword ptr [ebx + 0x80]
            mov byte ptr [eax + 0x10], 0
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            mov eax, 0x66666667
            imul ecx
            mov eax, dword ptr [ebx + 0x80]
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov ecx, edi
            mov word ptr [eax], dx
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            mov eax, 0x66666667
            imul ecx
            mov eax, dword ptr [ebx + 0x80]
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov ecx, dword ptr [esp + 0x64]
            mov word ptr [eax + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, 0x66666667
            imul ecx
            mov eax, dword ptr [ebx + 0x80]
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [eax + 4], dx
            mov ecx, dword ptr [ebx + 0x50]
            mov byte ptr [ecx + 0x10], 4
            mov edx, dword ptr [ebx + 0x80]
            mov byte ptr [edx + 0x10], 1
            mov eax, offset gMatrix34_006b78a0
            lea ecx, [esp + 0x5c]
    L004f4167:
            mov edx, dword ptr [ecx]
            mov esi, eax
            add eax, 0xc
            add ecx, 4
            mov edi, dword ptr [edx]
            cmp eax, offset gMatchData_006b78d0
            mov dword ptr [esi], edi
            mov edi, dword ptr [edx + 4]
            mov dword ptr [esi + 4], edi
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esi + 8], edx
            jl L004f4167
            add ebx, 0xc
            mov eax, dword ptr [ebx]
            mov dword ptr [gVector3_006a4688], eax
            mov eax, dword ptr [esp + 0x84]
            mov ecx, dword ptr [ebx + 4]
            mov dword ptr [gVector3_006a4688+0x4], ecx
            mov edx, dword ptr [ebx + 8]
            mov dword ptr [gINT_006a3334], 1
            mov dword ptr [gVector3_006a4688+0x8], edx
            mov cl, byte ptr [eax]
            test cl, cl
            jne L004f4440
            mov ax, word ptr [ebp + 0x12]
            mov esi, dword ptr [esp + 0x10]
            mov ecx, eax
            and ecx, 0xffff
            lea edx, [ecx + 1]
            cmp edx, esi
            jl L004f41e2
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f41e2:
            mov esi, dword ptr [ebp + 0xc]
            lea edx, [eax + 1]
            mov eax, edx
            lea ecx, [ecx + ecx*4]
            and eax, 0xffff
            inc edx
            mov word ptr [ebp + 0x12], dx
            lea ebx, [esi + ecx*8]
            lea edx, [eax + eax*4]
            mov eax, esi
            mov ecx, 0xa
            mov edi, ebx
            lea eax, [eax + edx*8]
            rep movsd
            mov esi, dword ptr [ebp + 0xc]
            mov ecx, 0xa
            mov edi, eax
            mov dword ptr [esp + 0x8c], eax
            rep movsd
            mov edi, dword ptr [esp + 0x78]
            mov esi, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x74]
            mov ecx, dword ptr [esp + 0x54]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(3)
            fsub dword ptr [eax + 4]
            fxch st(2)
            fsub dword ptr [eax + 8]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fxch st(3)
            fsub dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x07
            fxch st(3)
            fst dword ptr [esp + 0x88]
            fxch st(2)
            fst dword ptr [esp + 0x80]
            fxch st(3)
            _emit 0xd8
        _emit 0x20
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x21
            fxch st(3)
            fmul dword ptr [esp + 0x88]
            fld st(3)
            fxch st(5)
            fmul dword ptr [esp + 0x80]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fcompp
            fnstsw ax
            fstp st(0)
            test ah, 1
            mov edx, dword ptr [esp + 0x90]
            mov byte ptr [ebx + 0x10], 0
            mov dword ptr [ebx + 8], edx
            je L004f438b
            mov eax, dword ptr [ebp + 8]
            mov edx, edi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx], dx
            mov edx, dword ptr [ebp + 8]
            sub esi, edx
            imul esi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx + 2], dx
            mov edx, dword ptr [esp + 0x74]
            mov esi, dword ptr [ebp + 8]
            sub edx, esi
            mov esi, dword ptr [esp + 0x8c]
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx + 4], dx
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [esi + 8], edx
            mov byte ptr [esi + 0x10], 0
            mov eax, dword ptr [ebp + 8]
            sub edi, eax
            mov eax, 0x66666667
            imul edi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [esi], dx
            mov edx, dword ptr [esp + 0x74]
            sub edx, dword ptr [ebp + 8]
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [esi + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, 0x66666667
            imul ecx
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [esi + 4], dx
            jmp L004f4440
    L004f438b:
            mov eax, dword ptr [ebp + 8]
            mov edx, esi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx], dx
            mov edx, dword ptr [esp + 0x74]
            mov eax, dword ptr [ebp + 8]
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx + 2], dx
            mov eax, dword ptr [ebp + 8]
            mov edx, ecx
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx + 4], dx
            mov ebx, dword ptr [esp + 0x8c]
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [ebx + 8], edx
            mov byte ptr [ebx + 0x10], 0
            sub esi, dword ptr [ebp + 8]
            imul esi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx], dx
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            imul ecx
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [ebx + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub edi, eax
            mov eax, 0x66666667
            imul edi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx + 4], dx
    L004f4440:
            mov ecx, dword ptr [esp + 0x84]
            mov al, byte ptr [ecx + 1]
            test al, al
            jne L004f46d5
            mov ax, word ptr [ebp + 0x12]
            mov esi, dword ptr [esp + 0x10]
            mov ecx, eax
            and ecx, 0xffff
            lea edx, [ecx + 1]
            cmp edx, esi
            jl L004f4475
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f4475:
            mov esi, dword ptr [ebp + 0xc]
            lea edx, [eax + 1]
            mov eax, edx
            lea ecx, [ecx + ecx*4]
            and eax, 0xffff
            inc edx
            mov word ptr [ebp + 0x12], dx
            lea ebx, [esi + ecx*8]
            lea edx, [eax + eax*4]
            mov eax, esi
            mov ecx, 0xa
            mov edi, ebx
            lea eax, [eax + edx*8]
            rep movsd
            mov esi, dword ptr [ebp + 0xc]
            mov ecx, 0xa
            mov edi, eax
            mov dword ptr [esp + 0x8c], eax
            mov eax, dword ptr [esp + 0x6c]
            rep movsd
            mov edi, dword ptr [esp + 0x4c]
            mov esi, dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x78]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(3)
            fsub dword ptr [esi + 4]
            fxch st(2)
            fsub dword ptr [esi + 8]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fxch st(3)
            fsub dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x07
            fxch st(3)
            fst dword ptr [esp + 0x88]
            fxch st(2)
            fst dword ptr [esp + 0x80]
            fxch st(3)
            _emit 0xd8
        _emit 0x26
            fst dword ptr [esp + 0x14]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x21
            fxch st(3)
            fmul dword ptr [esp + 0x88]
            fld st(3)
            fxch st(5)
            fmul dword ptr [esp + 0x80]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fcompp
            fnstsw ax
            fstp st(0)
            test ah, 1
            mov edx, dword ptr [esp + 0x90]
            mov byte ptr [ebx + 0x10], 0
            mov dword ptr [ebx + 8], edx
            je L004f461c
            mov eax, dword ptr [ebp + 8]
            mov edx, edi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx], dx
            mov edx, dword ptr [esp + 0x6c]
            mov eax, dword ptr [ebp + 8]
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx + 2], dx
            mov eax, dword ptr [ebp + 8]
            mov edx, esi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx + 4], dx
            mov ebx, dword ptr [esp + 0x8c]
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [ebx + 8], edx
            mov byte ptr [ebx + 0x10], 0
            sub edi, dword ptr [ebp + 8]
            imul edi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx], dx
            mov edx, dword ptr [ebp + 8]
            sub esi, edx
            imul esi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, 0x66666667
            imul ecx
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [ebx + 4], dx
            jmp L004f46d5
    L004f461c:
            mov edx, dword ptr [esp + 0x6c]
            mov eax, dword ptr [ebp + 8]
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx], dx
            mov edx, dword ptr [ebp + 8]
            sub esi, edx
            imul esi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx + 2], dx
            mov esi, dword ptr [ebp + 8]
            mov edx, ecx
            sub edx, esi
            mov esi, dword ptr [esp + 0x8c]
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx + 4], dx
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [esi + 8], edx
            mov edx, dword ptr [esp + 0x6c]
            mov byte ptr [esi + 0x10], 0
            mov ebx, dword ptr [ebp + 8]
            sub edx, ebx
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [esi], dx
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            imul ecx
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [esi + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub edi, eax
            mov eax, 0x66666667
            imul edi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [esi + 4], dx
    L004f46d5:
            mov ecx, dword ptr [esp + 0x84]
            mov al, byte ptr [ecx + 2]
            test al, al
            jne L004f4976
            mov ax, word ptr [ebp + 0x12]
            mov esi, dword ptr [esp + 0x10]
            mov ecx, eax
            and ecx, 0xffff
            lea edx, [ecx + 1]
            cmp edx, esi
            jl L004f470a
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f470a:
            mov esi, dword ptr [ebp + 0xc]
            lea edx, [eax + 1]
            mov eax, edx
            lea ecx, [ecx + ecx*4]
            and eax, 0xffff
            inc edx
            lea edi, [esi + ecx*8]
            mov ecx, 0xa
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x88], edi
            mov word ptr [ebp + 0x12], dx
            mov ebx, dword ptr [esp + 0x70]
            lea eax, [esi + eax*8]
            rep movsd
            mov esi, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x8c], eax
            mov edi, eax
            mov eax, dword ptr [esp + 0x6c]
            mov ecx, 0xa
            rep movsd
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            mov esi, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x68]
            mov edi, dword ptr [esp + 0x88]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(3)
            fsub dword ptr [ebx + 4]
            fxch st(2)
            fsub dword ptr [ebx + 8]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fxch st(3)
            fsub dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(3)
            fst dword ptr [esp + 0x80]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(3)
            _emit 0xd8
        _emit 0x23
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x21
            fxch st(3)
            fmul dword ptr [esp + 0x80]
            fld st(3)
            fxch st(5)
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fcompp
            fnstsw ax
            fstp st(0)
            test ah, 1
            mov edx, dword ptr [esp + 0x90]
            mov byte ptr [edi + 0x10], 0
            mov dword ptr [edi + 8], edx
            je L004f48bb
            mov edx, dword ptr [esp + 0x6c]
            mov eax, dword ptr [ebp + 8]
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [edi], dx
            mov edx, dword ptr [ebp + 8]
            sub esi, edx
            imul esi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [edi + 2], dx
            mov esi, dword ptr [ebp + 8]
            mov edx, ebx
            sub edx, esi
            mov esi, dword ptr [esp + 0x8c]
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x6c]
            mov word ptr [edi + 4], dx
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [esi + 8], edx
            mov byte ptr [esi + 0x10], 0
            sub eax, dword ptr [ebp + 8]
            mov edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [esi], dx
            mov edi, dword ptr [ebp + 8]
            mov edx, ebx
            sub edx, edi
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [esi + 2], dx
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            imul ecx
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [esi + 4], dx
            jmp L004f497a
    L004f48bb:
            mov eax, dword ptr [ebp + 8]
            mov edx, esi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [edi], dx
            mov eax, dword ptr [ebp + 8]
            mov edx, ebx
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [edi + 2], dx
            mov eax, dword ptr [ebp + 8]
            mov edx, ecx
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [edi + 4], dx
            mov edi, dword ptr [esp + 0x8c]
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x10], 0
            sub esi, dword ptr [ebp + 8]
            imul esi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [edi], dx
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            imul ecx
            sar edx, 4
            mov eax, dword ptr [esp + 0x6c]
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [edi + 2], dx
            mov ecx, dword ptr [ebp + 8]
            sub eax, ecx
            mov ecx, eax
            mov eax, 0x66666667
            imul ecx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [edi + 4], dx
            jmp L004f497a
    L004f4976:
            mov ebx, dword ptr [esp + 0x70]
    L004f497a:
            mov ecx, dword ptr [esp + 0x84]
            mov al, byte ptr [ecx + 3]
            test al, al
            jne L004f4c27
            mov ax, word ptr [ebp + 0x12]
            mov esi, dword ptr [esp + 0x10]
            mov ecx, eax
            and ecx, 0xffff
            lea edx, [ecx + 1]
            cmp edx, esi
            jl L004f49af
    L004f49a3:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 0x18
    L004f49af:
            mov esi, dword ptr [ebp + 0xc]
            lea edx, [eax + 1]
            mov eax, edx
            lea ecx, [ecx + ecx*4]
            and eax, 0xffff
            inc edx
            mov word ptr [ebp + 0x12], dx
            lea edi, [esi + ecx*8]
            lea edx, [eax + eax*4]
            mov eax, esi
            mov ecx, 0xa
            mov dword ptr [esp + 0x88], edi
            lea eax, [eax + edx*8]
            rep movsd
            mov esi, dword ptr [ebp + 0xc]
            mov ecx, 0xa
            mov edi, eax
            mov dword ptr [esp + 0x8c], eax
            rep movsd
            mov edi, dword ptr [esp + 0x64]
            mov esi, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esp + 0x74]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            fxch st(3)
            fsub dword ptr [esi + 4]
            fxch st(2)
            fsub dword ptr [esi + 8]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fxch st(3)
            fsub dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x07
            fxch st(3)
            fst dword ptr [esp + 0x84]
            fxch st(2)
            fst dword ptr [esp + 0x80]
            fxch st(3)
            _emit 0xd8
        _emit 0x26
            fst dword ptr [esp + 0x18]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x03
            _emit 0xd8
        _emit 0x21
            fxch st(3)
            fmul dword ptr [esp + 0x84]
            fld st(3)
            fxch st(5)
            fmul dword ptr [esp + 0x80]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 1
            mov eax, dword ptr [esp + 0x88]
            fstp st(0)
            mov edx, dword ptr [esp + 0x90]
            mov byte ptr [eax + 0x10], 0
            mov dword ptr [eax + 8], edx
            je L004f4b68
            mov eax, dword ptr [ebp + 8]
            mov edx, edi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x88]
            mov word ptr [eax], dx
            mov edx, dword ptr [ebp + 8]
            sub ebx, edx
            mov eax, 0x66666667
            imul ebx
            mov ebx, dword ptr [esp + 0x88]
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx + 2], dx
            mov eax, dword ptr [ebp + 8]
            mov edx, esi
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx + 4], dx
            mov ebx, dword ptr [esp + 0x8c]
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [ebx + 8], edx
            mov byte ptr [ebx + 0x10], 0
            sub edi, dword ptr [ebp + 8]
            imul edi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [ebx], dx
            mov edx, dword ptr [ebp + 8]
            sub esi, edx
            imul esi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ebx + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, 0x66666667
            imul ecx
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [ebx + 4], dx
            jmp L004f4c27
    L004f4b68:
            mov eax, dword ptr [ebp + 8]
            mov edx, ebx
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x88]
            mov word ptr [eax], dx
            mov edx, dword ptr [ebp + 8]
            sub esi, edx
            mov eax, 0x66666667
            imul esi
            mov esi, dword ptr [esp + 0x88]
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [esi + 2], dx
            mov eax, dword ptr [ebp + 8]
            mov edx, ecx
            sub edx, eax
            mov eax, 0x66666667
            imul edx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [esi + 4], dx
            mov esi, dword ptr [esp + 0x8c]
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [esi + 8], edx
            mov byte ptr [esi + 0x10], 0
            sub ebx, dword ptr [ebp + 8]
            imul ebx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            mov word ptr [esi], dx
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            imul ecx
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov word ptr [esi + 2], dx
            mov eax, dword ptr [ebp + 8]
            sub edi, eax
            mov eax, 0x66666667
            imul edi
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov word ptr [esi + 4], dx
    L004f4c27:
            mov ebx, dword ptr [esp + 0x94]
            mov esi, 8
            lea edi, [esp + 0x5c]
    L004f4c37:
            mov ecx, dword ptr [edi]
            mov edx, dword ptr [ebp + 8]
            sub ecx, edx
            mov eax, 0x66666667
            imul ecx
            sar edx, 4
            mov ecx, edx
            add esi, 2
            shr ecx, 0x1f
            add edx, ecx
            add edi, 4
            mov word ptr [ebx + esi - 0xa], dx
            cmp esi, 0x10
            jl L004f4c37
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 0x6c
            ret 0x18
            nop
            nop
    }
}
