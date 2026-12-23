/* Original assembly of RegenerateVertexNormals. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051f730
void C2_NAKED C2_HOOK_STDCALL RegenerateVertexNormals(v11model* v11m) {
    __asm {
            push ecx
            push ebx
            mov ebx, dword ptr [esp + 0xc]
            push edi
            xor edi, edi
            cmp word ptr [ebx + 8], di
            mov dword ptr [esp + 8], edi
            jbe L0051f944
            push esi
            push ebp
    L0051f749:
            mov ecx, dword ptr [ebx + 0x18]
            xor eax, eax
            mov ax, word ptr [edi + ecx + 0x1e]
            lea edx, [eax + eax*2]
            shl edx, 2
            push edx
            call BrScratchAllocate
            mov ecx, dword ptr [ebx + 0x18]
            mov esi, eax
            xor eax, eax
            add esp, 4
            mov ax, word ptr [edi + ecx + 0x1e]
            lea edx, [eax + eax*2]
            shl edx, 2
            push edx
            push 0
            push esi
            call BrMemSet
            mov eax, dword ptr [ebx + 0x18]
            xor edx, edx
            add esp, 0xc
            cmp word ptr [edi + eax + 0x1c], dx
            lea ecx, [edi + eax]
            mov eax, dword ptr [edi + eax + 4]
            jbe L0051f86c
    L0051f797:
            xor ecx, ecx
            xor ebp, ebp
            mov cx, word ptr [eax]
            fld dword ptr [eax + 0xc]
            lea ecx, [ecx + ecx*2]
            add eax, 0x1c
            fadd dword ptr [esi + ecx*4]
            lea ecx, [esi + ecx*4]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            mov cx, word ptr [eax - 0x1c]
            fld dword ptr [eax - 0xc]
            lea ecx, [ecx + ecx*2]
            fadd dword ptr [esi + ecx*4 + 4]
            lea ecx, [esi + ecx*4 + 4]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            mov cx, word ptr [eax - 0x1c]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [esi + ecx*4 + 8]
            fadd dword ptr [eax - 8]
            lea ecx, [esi + ecx*4 + 8]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            mov cx, word ptr [eax - 0x1a]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [esi + ecx*4]
            fadd dword ptr [eax - 0x10]
            lea ecx, [esi + ecx*4]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            mov cx, word ptr [eax - 0x1a]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [esi + ecx*4 + 4]
            fadd dword ptr [eax - 0xc]
            lea ecx, [esi + ecx*4 + 4]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            mov cx, word ptr [eax - 0x1a]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [esi + ecx*4 + 8]
            fadd dword ptr [eax - 8]
            lea ecx, [esi + ecx*4 + 8]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            mov cx, word ptr [eax - 0x18]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [esi + ecx*4]
            fadd dword ptr [eax - 0x10]
            lea ecx, [esi + ecx*4]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            mov cx, word ptr [eax - 0x18]
            fld dword ptr [eax - 0xc]
            lea ecx, [ecx + ecx*2]
            fadd dword ptr [esi + ecx*4 + 4]
            lea ecx, [esi + ecx*4 + 4]
            _emit 0xd9
        _emit 0x19
            xor ecx, ecx
            inc edx
            mov cx, word ptr [eax - 0x18]
            fld dword ptr [eax - 8]
            lea ecx, [ecx + ecx*2]
            fadd dword ptr [esi + ecx*4 + 8]
            lea ecx, [esi + ecx*4 + 8]
            _emit 0xd9
        _emit 0x19
            mov ecx, dword ptr [ebx + 0x18]
            mov bp, word ptr [edi + ecx + 0x1c]
            cmp edx, ebp
            jl L0051f797
    L0051f86c:
            mov edx, dword ptr [ebx + 0x18]
            xor ebp, ebp
            cmp word ptr [edi + edx + 0x1e], bp
            mov ecx, dword ptr [edi + edx + 0x10]
            lea eax, [edi + edx]
            jbe L0051f91f
            add ecx, 0x18
            lea edx, [esi + 8]
    L0051f889:
            fld dword ptr [edx - 8]
            fld dword ptr [edx - 4]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b784]
            fnstsw ax
            test ah, 0x41
            jne L0051f8e8
            fdivr qword ptr [gMatchDouble_0058b788]
            fld dword ptr [edx - 8]
            fmul st(0), st(1)
            fstp dword ptr [ecx - 4]
            fld dword ptr [edx - 4]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x19
            _emit 0xd9
        _emit 0x02
            fmul st(0), st(1)
            fstp dword ptr [ecx + 4]
            fstp st(0)
            jmp L0051f8fe
    L0051f8e8:
            fstp st(0)
            mov dword ptr [ecx - 4], 0x3f800000
            mov dword ptr [ecx], 0
            mov dword ptr [ecx + 4], 0
    L0051f8fe:
            inc ebp
            xor eax, eax
            mov dword ptr [esp + 0x18], ebp
            mov ebp, dword ptr [ebx + 0x18]
            add edx, 0xc
            add ecx, 0x20
            mov ax, word ptr [edi + ebp + 0x1e]
            mov ebp, dword ptr [esp + 0x18]
            cmp ebp, eax
            jl L0051f889
    L0051f91f:
            push esi
            call BrScratchFree
            mov eax, dword ptr [esp + 0x14]
            xor ecx, ecx
            mov cx, word ptr [ebx + 8]
            add esp, 4
            inc eax
            add edi, 0x24
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L0051f749
            pop ebp
            pop esi
    L0051f944:
            pop edi
            pop ebx
            pop ecx
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
