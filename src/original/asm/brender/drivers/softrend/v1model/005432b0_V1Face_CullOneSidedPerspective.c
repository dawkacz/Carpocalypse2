/* Original assembly of V1Face_CullOneSidedPerspective. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005432b0
void C2_NAKED C2_HOOK_CDECL V1Face_CullOneSidedPerspective(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov edx, dword ptr [rend+0x34]
            mov ecx, dword ptr [rend+0x24]
            mov eax, dword ptr [rend+0x4]
            push esi
            xor esi, esi
            mov dword ptr [rend+0x1c], 0
            test edx, edx
            jle L00543372
            push edi
            push ebx
            lea edx, [eax + 2]
    L005432db:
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
            fcomp dword ptr [ecx + 0x18]
            fnstsw ax
            test ah, 1
            je L00543313
            mov byte ptr [edx], 0
            jmp L0054335c
    L00543313:
            xor eax, eax
            mov byte ptr [edx], 4
            mov ax, word ptr [ecx]
            mov edi, dword ptr [rend+0x8]
            add eax, edi
            mov bl, byte ptr [eax]
            inc bl
            mov byte ptr [eax], bl
            mov edi, dword ptr [rend+0x8]
            xor eax, eax
            mov ax, word ptr [ecx + 2]
            add eax, edi
            mov bl, byte ptr [eax]
            inc bl
            mov byte ptr [eax], bl
            mov edi, dword ptr [rend+0x8]
            xor eax, eax
            mov ax, word ptr [ecx + 4]
            add eax, edi
            mov bl, byte ptr [eax]
            inc bl
            mov byte ptr [eax], bl
            mov eax, dword ptr [rend+0x1c]
            inc eax
            mov dword ptr [rend+0x1c], eax
    L0054335c:
            mov eax, dword ptr [rend+0x34]
            inc esi
            add ecx, 0x1c
            add edx, 4
            cmp esi, eax
            jl L005432db
            pop ebx
            pop edi
    L00543372:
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
