/* Original assembly of BuildTintedPolyModel. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d7ad0
C2_NAKED br_model* C2_HOOK_FASTCALL BuildTintedPolyModel(int x0, int y0, int width, int height, int nbX, int nbY) {
    __asm {
            sub esp, 0x1c
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x30]
            push esi
            cmp ebp, 1
            push edi
            mov dword ptr [esp + 0x1c], edx
            mov ebx, ecx
            jl L004d7c69
            mov eax, dword ptr [esp + 0x3c]
            test eax, eax
            jl L004d7c69
            lea esi, [eax + 1]
            imul eax, ebp
            lea ecx, [ebp + 1]
            imul ecx, esi
            shl eax, 1
            push eax
            push ecx
            push offset gMatchString_0059641c
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [esp + 0x14], eax
            test eax, eax
            je L004d7c69
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x14]
            cdq
            idiv ebp
            mov ecx, dword ptr [ecx + 8]
            mov edi, eax
            mov eax, dword ptr [esp + 0x34]
            cdq
            idiv dword ptr [esp + 0x3c]
            test esi, esi
            mov dword ptr [esp + 0x28], eax
            jle L004d7bf0
            mov edx, eax
            mov eax, dword ptr [esp + 0x1c]
            neg edx
            neg eax
            mov dword ptr [esp + 0x38], 0
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x1c], esi
    L004d7b62:
            lea esi, [ebp + 1]
            test esi, esi
            jle L004d7bc9
            fild dword ptr [esp + 0x38]
            fild dword ptr [esp + 0x34]
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0x30]
            fxch st(2)
            fdivp st(3), st(0)
            fxch st(2)
            xor edx, edx
            mov dword ptr [esp + 0x18], edx
    L004d7b85:
            fild dword ptr [esp + 0x18]
            fld st(3)
            fxch st(1)
            fdiv st(0), st(3)
            lea eax, [ebx + edx]
            mov dword ptr [ecx + 8], 0xbf828f5c
            mov dword ptr [esp + 0x20], eax
            add edx, edi
            add ecx, 0x28
            dec esi
            mov dword ptr [esp + 0x18], edx
            fild dword ptr [esp + 0x20]
            fld st(3)
            fxch st(1)
            fstp dword ptr [ecx - 0x28]
            fxch st(2)
            fstp dword ptr [ecx - 0x24]
            fstp dword ptr [ecx - 0x1c]
            fstp dword ptr [ecx - 0x18]
            jne L004d7b85
            mov edx, dword ptr [esp + 0x24]
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L004d7bc9:
            mov eax, dword ptr [esp + 0x28]
            mov esi, dword ptr [esp + 0x38]
            add esi, eax
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x38], esi
            mov esi, dword ptr [esp + 0x10]
            add esi, edx
            dec eax
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x1c], eax
            jne L004d7b62
    L004d7bf0:
            mov ecx, dword ptr [esp + 0x14]
            xor ebx, ebx
            mov dword ptr [esp + 0x34], ebx
            mov eax, dword ptr [ecx + 0xc]
            mov ecx, dword ptr [esp + 0x3c]
            test ecx, ecx
            jle L004d7c57
    L004d7c05:
            xor ecx, ecx
            test ebp, ebp
            jle L004d7c4a
            lea edx, [ebp + 1]
            mov edi, ebx
            imul edi, edx
            inc ebx
            imul ebx, edx
    L004d7c17:
            lea edx, [ecx + edi]
            lea esi, [ecx + ebx]
            mov word ptr [eax], dx
            lea edx, [ecx + edi + 1]
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], si
            add eax, 0x28
            mov word ptr [eax], dx
            lea edx, [ecx + ebx + 1]
            mov word ptr [eax + 2], dx
            mov word ptr [eax + 4], si
            add eax, 0x28
            inc ecx
            cmp ecx, ebp
            jl L004d7c17
            mov ebx, dword ptr [esp + 0x34]
    L004d7c4a:
            mov ecx, dword ptr [esp + 0x3c]
            inc ebx
            cmp ebx, ecx
            mov dword ptr [esp + 0x34], ebx
            jl L004d7c05
    L004d7c57:
            mov eax, dword ptr [esp + 0x14]
            or byte ptr [eax + 0x20], 3
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x10
    L004d7c69:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x1c
            ret 0x10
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
            nop
    }
}
