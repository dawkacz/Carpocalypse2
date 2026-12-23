/* Original assembly of OpHeapAddPointConvert. heap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00547530
void C2_NAKED C2_HOOK_CDECL OpHeapAddPointConvert(brp_block* block, brp_vertex* v0) {
    __asm {
            mov ecx, dword ptr [rend+0x58]
            sub esp, 0x40
            mov eax, dword ptr [ecx + 0x588]
            push ebx
            push ebp
            push esi
            mov edx, dword ptr [eax + 4]
            mov ebx, dword ptr [eax]
            mov eax, dword ptr [eax + 8]
            add edx, ebx
            add eax, 0x58
            push edi
            cmp eax, edx
            ja L00547693
            mov eax, dword ptr [ecx + 0x40]
            mov ebp, dword ptr [esp + 0x58]
            test eax, eax
            jne L0054756c
            fld dword ptr [ebp + 0x10]
            fstp dword ptr [esp + 0x58]
            jmp L00547574
    L0054756c:
            mov dword ptr [esp + 0x58], 0
    L00547574:
            lea ecx, [esp + 0x10]
            push ebp
            push ecx
            call ConvertVertex
            mov edx, dword ptr [rend+0x58]
            lea esi, [esp + 0x10]
            mov eax, dword ptr [edx + 0x588]
            mov ebx, dword ptr [eax + 8]
            lea ecx, [ebx + 0x18]
            mov dword ptr [eax + 8], ecx
            mov dword ptr [ebx + 4], 0xd1
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x79c]
            mov dword ptr [ebx + 8], eax
            mov ecx, dword ptr [rend+0x58]
            mov eax, dword ptr [ecx + 0x588]
            mov ecx, 0x10
            mov edx, dword ptr [eax + 8]
            mov edi, edx
            rep movsd
            mov esi, dword ptr [eax + 8]
            add esi, 0x40
            mov dword ptr [eax + 8], esi
            mov dword ptr [ebx + 0xc], edx
            mov eax, dword ptr [rend+0x58]
            mov ecx, dword ptr [eax + 0x58c]
            test ecx, ecx
            je L0054761b
            fld dword ptr [ebp + 0x10]
            fstp dword ptr [esp + 0x58]
            mov ecx, dword ptr [eax + 0x584]
            lea edx, [esp + 0x58]
            push edx
            mov edx, dword ptr [eax + 0x598]
            push ecx
            mov ecx, dword ptr [eax + 0x594]
            push edx
            mov edx, dword ptr [eax + 0x590]
            push ecx
            push edx
            push ebx
            call dword ptr [eax + 0x58c]
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret
    L0054761b:
            mov esi, dword ptr [eax + 0x584]
            test byte ptr [esi + 0x1c], 4
            je L00547645
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x584]
            mov ecx, dword ptr [eax]
            mov dword ptr [ecx], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret
    L00547645:
            fld dword ptr [esi + 0xc]
            fsubr dword ptr [esp + 0x58]
            fcom dword ptr [gMatchData_0058c928]
            fnstsw ax
            test ah, 1
            je L0054765f
            fstp st(0)
            xor eax, eax
            jmp L00547678
    L0054765f:
            fld dword ptr [esi + 0x18]
            fmul st(0), st(1)
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            cmp eax, ecx
            fstp st(0)
            jl L00547678
            lea eax, [ecx - 1]
    L00547678:
            mov edx, dword ptr [esi]
            shl eax, 2
            mov ecx, dword ptr [eax + edx]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [edx + 0x584]
            mov edx, dword ptr [ecx]
            mov dword ptr [edx + eax], ebx
    L00547693:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
