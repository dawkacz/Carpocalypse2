/* Original assembly of FUN_00422030. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00422030
int C2_NAKED C2_HOOK_FASTCALL FUN_00422030(br_model* pModel, int pCount_vertices, int* pVertex_indices) {
    __asm {
            sub esp, 0x814
            push ebx
            push ebp
            push esi
            mov ebp, ecx
            xor esi, esi
            push edi
            mov si, word ptr [ebp + 0x10]
            mov dword ptr [esp + 0x1c], edx
            cmp esi, 0x200
            mov dword ptr [esp + 0x18], esi
            jle L0042205e
            mov dword ptr [esp + 0x18], 0x200
            mov esi, dword ptr [esp + 0x18]
    L0042205e:
            cmp esi, edx
            jg L00422074
            mov eax, 3
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x814
            ret 4
    L00422074:
            mov eax, esi
            push 0x80
            imul eax, esi
            cdq
            sub eax, edx
            sar eax, 1
            shl eax, 2
            push eax
            call BrMemAllocate
            mov edi, eax
            add esp, 8
            test edi, edi
            mov dword ptr [esp + 0x20], edi
            jne L004220ab
            mov eax, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x814
            ret 4
    L004220ab:
            xor ebx, ebx
            xor eax, eax
            test esi, esi
            jle L00422146
            xor edx, edx
    L004220b9:
            test edx, edx
            jle L0042212c
            xor ecx, ecx
            lea esi, [edi + eax*4]
            add eax, ebx
            mov edi, ebx
            mov dword ptr [esp + 0x14], eax
    L004220ca:
            mov eax, dword ptr [ebp + 8]
            add ecx, 0x28
            add esi, 4
            dec edi
            fld dword ptr [edx + eax]
            fld dword ptr [ecx + eax - 0x28]
            fld dword ptr [edx + eax + 4]
            fld dword ptr [ecx + eax - 0x24]
            fld dword ptr [edx + eax + 8]
            fld dword ptr [ecx + eax - 0x20]
            fxch st(4)
            fsubp st(5), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fsubp st(4), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fstp dword ptr [esi - 4]
            fstp st(0)
            jne L004220ca
            mov eax, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x20]
    L0042212c:
            inc ebx
            add edx, 0x28
            cmp ebx, esi
            jl L004220b9
            test esi, esi
            jle L00422146
            mov ecx, esi
            xor eax, eax
            lea edi, [esp + 0x24]
            rep stosd
            mov edi, dword ptr [esp + 0x20]
    L00422146:
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, esi
            sub eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov ebp, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x14]
    L0042215a:
            xor ecx, ecx
            mov dword ptr [esp + 0x1c], 0x7f7fffff
            test esi, esi
            jle L004221e0
            lea eax, [esp + 0x24]
            mov dword ptr [esp + 0x10], eax
    L00422170:
            mov edx, dword ptr [esp + 0x10]
            cmp dword ptr [edx], 0
            jne L004221d0
            xor edx, edx
            test ecx, ecx
            jle L004221d0
            lea edi, [esp + 0x24]
    L00422183:
            cmp dword ptr [edi], 0
            jne L004221c4
            cmp edx, ecx
            jge L00422198
            lea eax, [ecx - 1]
            imul eax, ecx
            sar eax, 1
            add eax, edx
            jmp L004221a2
    L00422198:
            lea eax, [edx - 1]
            imul eax, edx
            sar eax, 1
            add eax, ecx
    L004221a2:
            mov esi, dword ptr [esp + 0x20]
            fld dword ptr [esi + eax*4]
            fcom dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            je L004221be
            fstp dword ptr [esp + 0x1c]
            mov ebp, ecx
            mov ebx, edx
            jmp L004221c0
    L004221be:
            fstp st(0)
    L004221c0:
            mov esi, dword ptr [esp + 0x18]
    L004221c4:
            inc edx
            add edi, 4
            cmp edx, ecx
            jl L00422183
            mov edi, dword ptr [esp + 0x20]
    L004221d0:
            mov edx, dword ptr [esp + 0x10]
            inc ecx
            add edx, 4
            cmp ecx, esi
            mov dword ptr [esp + 0x10], edx
            jl L00422170
    L004221e0:
            fld dword ptr [gFLOAT_00589954]
            fld dword ptr [gFLOAT_00589954]
            xor ecx, ecx
            test esi, esi
            jle L0042224d
            lea edx, [esp + 0x24]
    L004221f6:
            cmp dword ptr [edx], 0
            jne L00422245
            cmp ecx, ebp
            je L00422245
            cmp ecx, ebx
            je L00422245
            cmp ecx, ebp
            jge L00422213
            lea eax, [ebp - 1]
            imul eax, ebp
            sar eax, 1
            add eax, ecx
            jmp L0042221d
    L00422213:
            lea eax, [ecx - 1]
            imul eax, ecx
            sar eax, 1
            add eax, ebp
    L0042221d:
            fld dword ptr [edi + eax*4]
            fsqrt
            cmp ecx, ebx
            faddp st(2), st(0)
            jge L00422234
            lea eax, [ebx - 1]
            imul eax, ebx
            sar eax, 1
            add eax, ecx
            jmp L0042223e
    L00422234:
            lea eax, [ecx - 1]
            imul eax, ecx
            sar eax, 1
            add eax, ebx
    L0042223e:
            fld dword ptr [edi + eax*4]
            fsqrt
            faddp st(1), st(0)
    L00422245:
            inc ecx
            add edx, 4
            cmp ecx, esi
            jl L004221f6
    L0042224d:
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00422264
            mov dword ptr [esp + ebp*4 + 0x24], 1
            jmp L0042226c
    L00422264:
            mov dword ptr [esp + ebx*4 + 0x24], 1
    L0042226c:
            mov eax, dword ptr [esp + 0x14]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0042215a
            xor eax, eax
            test esi, esi
            jle L0042229e
            mov edx, dword ptr [esp + 0x828]
            lea ecx, [esp + 0x24]
    L0042228c:
            cmp dword ptr [ecx], 0
            jne L00422296
            mov dword ptr [edx], eax
            add edx, 4
    L00422296:
            inc eax
            add ecx, 4
            cmp eax, esi
            jl L0042228c
    L0042229e:
            push edi
            call BrMemFree
            add esp, 4
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x814
            ret 4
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
