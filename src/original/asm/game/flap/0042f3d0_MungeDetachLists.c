/* Original assembly of MungeDetachLists. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042f3d0
void C2_NAKED C2_HOOK_FASTCALL MungeDetachLists(tCar_crush_spec* pCar_crush) {
    __asm {
            push ecx
            mov eax, ecx
            push ebx
            xor ebx, ebx
            push ebp
            mov ecx, dword ptr [eax + 0x270]
            push esi
            cmp ecx, ebx
            push edi
            mov dword ptr [esp + 0x10], ebx
            jle L0042f447
            lea ebp, [eax + 0x274]
            mov edx, ebp
    L0042f3ef:
            mov ecx, dword ptr [edx + 0xc]
            mov ecx, dword ptr [ecx + 0x28]
            dec ecx
            je L0042f41c
            dec ecx
            jne L0042f439
            mov ecx, dword ptr [eax + 0x2b0]
            mov esi, edx
            lea ecx, [ecx + ecx*4]
            lea edi, [eax + ecx*4 + 0x2b4]
            mov ecx, 5
            rep movsd
            inc dword ptr [eax + 0x2b0]
            jmp L0042f439
    L0042f41c:
            cmp dword ptr [esp + 0x10], ebx
            je L0042f42d
            mov ecx, 5
            mov esi, edx
            mov edi, ebp
            rep movsd
    L0042f42d:
            mov esi, dword ptr [esp + 0x10]
            inc esi
            add ebp, 0x14
            mov dword ptr [esp + 0x10], esi
    L0042f439:
            mov ecx, dword ptr [eax + 0x270]
            inc ebx
            add edx, 0x14
            cmp ebx, ecx
            jl L0042f3ef
    L0042f447:
            mov ecx, dword ptr [eax + 0x2b0]
            mov edx, dword ptr [esp + 0x10]
            xor ebx, ebx
            mov dword ptr [eax + 0x270], edx
            cmp ecx, ebx
            mov dword ptr [esp + 0x10], ebx
            jle L0042f4c1
            lea edx, [eax + 0x2b4]
            mov ebp, edx
    L0042f469:
            mov ecx, dword ptr [edx + 0xc]
            mov ecx, dword ptr [ecx + 0x28]
            dec ecx
            je L0042f494
            dec ecx
            jne L0042f4b3
            cmp dword ptr [esp + 0x10], ebx
            je L0042f486
            mov ecx, 5
            mov esi, edx
            mov edi, ebp
            rep movsd
    L0042f486:
            mov esi, dword ptr [esp + 0x10]
            inc esi
            add ebp, 0x14
            mov dword ptr [esp + 0x10], esi
            jmp L0042f4b3
    L0042f494:
            mov ecx, dword ptr [eax + 0x270]
            mov esi, edx
            lea ecx, [ecx + ecx*4]
            lea edi, [eax + ecx*4 + 0x274]
            mov ecx, 5
            rep movsd
            inc dword ptr [eax + 0x270]
    L0042f4b3:
            mov ecx, dword ptr [eax + 0x2b0]
            inc ebx
            add edx, 0x14
            cmp ebx, ecx
            jl L0042f469
    L0042f4c1:
            mov edx, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [eax + 0x2b0], edx
            pop ebx
            pop ecx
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
            nop
            nop
            nop
    }
}
