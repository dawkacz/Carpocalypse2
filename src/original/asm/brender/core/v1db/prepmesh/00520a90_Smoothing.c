/* Original assembly of Smoothing. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00520a90
void C2_NAKED C2_HOOK_STDCALL Smoothing(br_model* model, br_scalar crease_limit, prep_vertex** start, prep_vertex** end) {
    __asm {
            mov ecx, dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 0x10]
            cmp ecx, eax
            mov edx, ecx
            jae L00520b3f
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            push ebp
            push ebx
            jmp L00520ab0
    L00520aac:
            mov ecx, dword ptr [esp + 0x1c]
    L00520ab0:
            cmp ecx, edx
            je L00520ad9
            mov ebx, dword ptr [ecx]
            mov ebp, dword ptr [edx]
            xor eax, eax
            mov edi, dword ptr [esi + 0xc]
            mov ax, word ptr [ebx + 0xe]
            lea ebx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [ebp + 0xe]
            mov bx, word ptr [edi + ebx*8 + 6]
            lea eax, [eax + eax*4]
            test word ptr [edi + eax*8 + 6], bx
            je L00520b25
    L00520ad9:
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
    L00520b25:
            mov eax, dword ptr [esp + 0x20]
            add ecx, 4
            cmp ecx, eax
            jb L00520ab0
            add edx, 4
            cmp edx, eax
            jb L00520aac
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00520b3f:
            ret 0x10
    }
}
