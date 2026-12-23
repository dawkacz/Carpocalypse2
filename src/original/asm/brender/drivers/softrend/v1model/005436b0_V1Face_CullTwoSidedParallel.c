/* Original assembly of V1Face_CullTwoSidedParallel. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005436b0
void C2_NAKED C2_HOOK_CDECL V1Face_CullTwoSidedParallel(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov eax, dword ptr [rend+0x34]
            mov ecx, dword ptr [rend+0x24]
            mov edx, dword ptr [rend+0x4]
            push esi
            xor esi, esi
            test eax, eax
            jle L005437ad
            push edi
            push ebx
            lea edi, [edx + 2]
    L005436d1:
            mov byte ptr [edi], 4
            mov edx, 0x80000000
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0x14]
            fxch st(2)
            fmul dword ptr [scache+0xf4]
            fxch st(1)
            fmul dword ptr [scache+0xf8]
            fxch st(2)
            fmul dword ptr [scache+0xfc]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058c8e0]
            fnstsw ax
            test ah, 1
            je L00543717
            mov byte ptr [edi], 5
            mov edx, 0x40000000
    L00543717:
            mov ebx, dword ptr [rend+0x8]
            xor eax, eax
            mov ax, word ptr [ecx]
            add ecx, 0x1c
            add eax, ebx
            add edi, 4
            mov bl, byte ptr [eax]
            inc bl
            mov byte ptr [eax], bl
            mov ebx, dword ptr [rend+0x8]
            xor eax, eax
            mov ax, word ptr [ecx - 0x1a]
            add eax, ebx
            mov bl, byte ptr [eax]
            inc bl
            mov byte ptr [eax], bl
            mov ebx, dword ptr [rend+0x8]
            xor eax, eax
            mov ax, word ptr [ecx - 0x18]
            add eax, ebx
            mov bl, byte ptr [eax]
            inc bl
            mov byte ptr [eax], bl
            mov ebx, dword ptr [rend+0xc]
            xor eax, eax
            mov ax, word ptr [ecx - 0x1c]
            shl eax, 6
            add eax, ebx
            mov ebx, dword ptr [eax]
            or ebx, edx
            mov dword ptr [eax], ebx
            mov ebx, dword ptr [rend+0xc]
            xor eax, eax
            mov ax, word ptr [ecx - 0x1a]
            shl eax, 6
            add eax, ebx
            mov ebx, dword ptr [eax]
            or ebx, edx
            mov dword ptr [eax], ebx
            mov ebx, dword ptr [rend+0xc]
            xor eax, eax
            mov ax, word ptr [ecx - 0x18]
            shl eax, 6
            add eax, ebx
            mov ebx, dword ptr [eax]
            or ebx, edx
            inc esi
            mov dword ptr [eax], ebx
            mov eax, dword ptr [rend+0x34]
            cmp esi, eax
            jl L005436d1
            pop ebx
            pop edi
    L005437ad:
            mov dword ptr [rend+0x1c], eax
            pop esi
            ret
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
            nop
    }
}
