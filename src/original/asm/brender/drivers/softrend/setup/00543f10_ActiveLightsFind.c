/* Original assembly of ActiveLightsFind. setup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00543f10
void C2_NAKED C2_HOOK_STDCALL ActiveLightsFind(br_soft_renderer* self) {
    __asm {
            xor eax, eax
            push ebx
            mov dword ptr [scache+0x498], eax
            mov dword ptr [scache+0x49c], eax
            mov eax, dword ptr [esp + 8]
            push ebp
            push esi
            push edi
            lea edi, [eax + 0x6c]
            mov esi, offset scache+0x118
            mov ebx, edi
            mov ebp, 0x10
    L00543f33:
            cmp dword ptr [ebx], 1
            je L00543f6e
            cmp dword ptr [ebx + 4], 0xb1
            jne L00543f6e
            mov dword ptr [esi + 0x34], ebx
            push esi
            fld dword ptr [ebx + 0x30]
            fdivr qword ptr [gMatchDouble_0058c8f8]
            fstp dword ptr [esi + 0x28]
            mov ecx, dword ptr [ebx]
            mov dword ptr [esi], ecx
            call ActiveLightAccumulateIndexSet
            push esi
            call ActiveLightAccumulateColourSet
            mov eax, dword ptr [scache+0x498]
            add esi, 0x38
            inc eax
            mov dword ptr [scache+0x498], eax
    L00543f6e:
            add ebx, 0x3c
            dec ebp
            jne L00543f33
            mov ebx, 0x10
    L00543f79:
            cmp dword ptr [edi], 1
            je L00544011
            cmp dword ptr [edi + 4], 0xb0
            jne L00544011
            lea eax, [esi + 4]
            lea ecx, [edi + 8]
            mov dword ptr [eax + 0x30], edi
            fld dword ptr [edi + 0x30]
            fdivr qword ptr [gMatchDouble_0058c8f8]
            fstp dword ptr [esi + 0x28]
            mov edx, dword ptr [edi]
            mov dword ptr [esi], edx
            mov ebp, dword ptr [ecx]
            mov edx, eax
            mov dword ptr [edx], ebp
            mov ebp, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], ebp
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            mov ecx, dword ptr [edi]
            cmp ecx, 0xd0
            jne L00543fe1
            fld dword ptr [edi + 0x14]
            fmul dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x10]
            fld dword ptr [edi + 0x18]
            fmul dword ptr [esi + 0x28]
            fstp dword ptr [eax + 0x10]
            fld dword ptr [edi + 0x1c]
            fmul dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x18]
            jmp L00543ff7
    L00543fe1:
            lea edx, [edi + 0x14]
            lea eax, [esi + 0x10]
            mov ecx, dword ptr [edx]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [edx + 8]
            mov dword ptr [eax + 8], edx
    L00543ff7:
            push esi
            call ActiveLightAccumulateIndexSet
            push esi
            call ActiveLightAccumulateColourSet
            mov eax, dword ptr [scache+0x49c]
            add esi, 0x38
            inc eax
            mov dword ptr [scache+0x49c], eax
    L00544011:
            add edi, 0x3c
            dec ebx
            jne L00543f79
            mov eax, dword ptr [scache+0x49c]
            test eax, eax
            jne L00544046
            mov ecx, dword ptr [scache+0x498]
            mov eax, 1
            cmp ecx, eax
            jne L00544046
            mov ecx, dword ptr [scache+0x118]
            mov dword ptr [scache+0x114], eax
            cmp ecx, 0xd0
            je L00544050
    L00544046:
            mov dword ptr [scache+0x114], 0
    L00544050:
            pop edi
            pop esi
            pop ebp
            pop ebx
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
    }
}
