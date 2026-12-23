/* Original assembly of SmoothingCreased. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00520b50
void C2_NAKED C2_HOOK_STDCALL SmoothingCreased(br_model* model, br_scalar crease_limit, prep_vertex** start, prep_vertex** end) {
    __asm {
            mov ecx, dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 0x10]
            cmp ecx, eax
            mov edx, ecx
            jae L00520c50
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            push ebp
            push ebx
            jmp L00520b70
    L00520b6c:
            mov ecx, dword ptr [esp + 0x1c]
    L00520b70:
            mov edi, dword ptr [edx]
            xor eax, eax
            mov ax, word ptr [edi + 0xe]
            mov edi, dword ptr [esi + 0xc]
            lea eax, [eax + eax*4]
            fld dword ptr [edi + eax*8 + 0x18]
            fld dword ptr [edi + eax*8 + 0x1c]
            fld dword ptr [edi + eax*8 + 0x20]
            lea eax, [edi + eax*8]
    L00520b8d:
            cmp ecx, edx
            je L00520be0
            mov ebx, dword ptr [ecx]
            mov edi, dword ptr [esi + 0xc]
            xor eax, eax
            mov ebp, dword ptr [edx]
            mov ax, word ptr [ebx + 0xe]
            lea eax, [eax + eax*4]
            lea ebx, [edi + eax*8]
            xor eax, eax
            mov ax, word ptr [ebp + 0xe]
            lea eax, [eax + eax*4]
            mov ax, word ptr [edi + eax*8 + 6]
            test word ptr [ebx + 6], ax
            je L00520c2c
            fld dword ptr [ebx + 0x20]
            fld dword ptr [ebx + 0x1c]
            fld dword ptr [ebx + 0x18]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            jne L00520c2c
    L00520be0:
            mov ebx, dword ptr [ecx]
            mov edi, dword ptr [edx]
            xor eax, eax
            mov ax, word ptr [ebx + 0xe]
            mov ebx, dword ptr [esi + 0xc]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 0x18]
            _emit 0xd8
        _emit 0x07
            xor eax, eax
            _emit 0xd9
        _emit 0x1f
            mov ebx, dword ptr [ecx]
            mov edi, dword ptr [edx]
            mov ax, word ptr [ebx + 0xe]
            mov ebx, dword ptr [esi + 0xc]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 0x1c]
            fadd dword ptr [edi + 4]
            xor eax, eax
            fstp dword ptr [edi + 4]
            mov ebx, dword ptr [ecx]
            mov edi, dword ptr [edx]
            mov ax, word ptr [ebx + 0xe]
            mov ebx, dword ptr [esi + 0xc]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 0x20]
            fadd dword ptr [edi + 8]
            fstp dword ptr [edi + 8]
    L00520c2c:
            mov eax, dword ptr [esp + 0x20]
            add ecx, 4
            cmp ecx, eax
            jb L00520b8d
            fstp st(0)
            add edx, 4
            fstp st(0)
            cmp edx, eax
            fstp st(0)
            jb L00520b6c
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00520c50:
            ret 0x10
    }
}
