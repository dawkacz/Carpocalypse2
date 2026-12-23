/* Original assembly of CopyVertex. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00520c60
void C2_NAKED C2_HOOK_STDCALL CopyVertex(v11group* group, int v, prep_vertex* src, br_model* model) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0x14]
            push ebp
            push esi
            mov edx, dword ptr [ebx + 8]
            push edi
            mov edi, dword ptr [esp + 0x1c]
            xor eax, eax
            mov esi, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            mov ax, word ptr [edi + 0xc]
            mov ebp, dword ptr [esi + 0x10]
            lea eax, [eax + eax*4]
            shl ecx, 5
            fld dword ptr [edx + eax*8]
            fsub dword ptr [ebx + 0x14]
            lea edx, [edx + eax*8]
            fstp dword ptr [ecx + ebp]
            fld dword ptr [edx + 4]
            fsub dword ptr [ebx + 0x18]
            mov eax, dword ptr [esi + 0x10]
            fstp dword ptr [ecx + eax + 4]
            fld dword ptr [edx + 8]
            fsub dword ptr [ebx + 0x1c]
            mov eax, dword ptr [esi + 0x10]
            fstp dword ptr [ecx + eax + 8]
            mov eax, dword ptr [esi + 0x10]
            mov ebx, dword ptr [edx + 0xc]
            mov dword ptr [ecx + eax + 0xc], ebx
            mov ebx, dword ptr [edx + 0x10]
            mov dword ptr [ecx + eax + 0x10], ebx
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b784]
            fnstsw ax
            test ah, 0x41
            jne L00520d25
            fdivr qword ptr [gMatchDouble_0058b788]
            mov eax, dword ptr [esi + 0x10]
            _emit 0xd9
        _emit 0x07
            fmul st(0), st(1)
            fstp dword ptr [ecx + eax + 0x14]
            fld dword ptr [edi + 4]
            mov eax, dword ptr [esi + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [ecx + eax + 0x18]
            fld dword ptr [edi + 8]
            mov eax, dword ptr [esi + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [ecx + eax + 0x1c]
            fstp st(0)
            jmp L00520d42
    L00520d25:
            mov eax, dword ptr [esi + 0x10]
            fstp st(0)
            mov dword ptr [ecx + eax + 0x14], 0x3f800000
            mov ebx, dword ptr [esi + 0x10]
            xor eax, eax
            mov dword ptr [ecx + ebx + 0x18], eax
            mov ebx, dword ptr [esi + 0x10]
            mov dword ptr [ecx + ebx + 0x1c], eax
    L00520d42:
            xor ecx, ecx
            xor eax, eax
            mov ch, byte ptr [edx + 0x14]
            mov al, byte ptr [edx + 0x16]
            mov cl, byte ptr [edx + 0x15]
            shl ecx, 8
            or ecx, eax
            xor eax, eax
            mov al, byte ptr [edx + 0x17]
            mov edx, dword ptr [esi + 0x14]
            shl ecx, 8
            or ecx, eax
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [edx + eax*4], ecx
            mov dx, word ptr [edi + 0xc]
            mov ecx, dword ptr [esi + 0x18]
            pop edi
            pop esi
            pop ebp
            mov word ptr [ecx + eax*2], dx
            pop ebx
            ret 0x10
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
