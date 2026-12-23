/* Original assembly of ARUndoSplitWeld. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043c3d0
void C2_NAKED C2_HOOK_FASTCALL ARUndoSplitWeld(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor ebx, ebx
            mov eax, dword ptr [edi + 0xe0c]
            mov ebp, dword ptr [edi + 0x18d4]
            mov dword ptr [esp + 0x14], ebp
            mov esi, dword ptr [eax + 0x60]
            mov eax, dword ptr [edi + 0xe14]
            test eax, eax
            mov dword ptr [esp + 0x10], esi
            jle L0043c438
            add ebp, 0x4c4
    L0043c402:
            mov eax, dword ptr [esi]
            test eax, eax
            je L0043c41f
            push eax
            call BrModelRemove
            add esp, 4
            push eax
            call BrModelFree
            mov ecx, dword ptr [ebp]
            add esp, 4
            mov dword ptr [esi], ecx
    L0043c41f:
            mov eax, dword ptr [edi + 0xe14]
            inc ebx
            add ebp, 4
            add esi, 4
            cmp ebx, eax
            jl L0043c402
            mov esi, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
    L0043c438:
            mov edx, dword ptr [edi + 0xe0c]
            mov eax, dword ptr [esi]
            mov dword ptr [edx + 0x18], eax
            mov ecx, dword ptr [ebp + 0x4d0]
            mov edx, dword ptr [ecx + 0x18]
            push edx
            call BrModelRemove
            add esp, 4
            push eax
            call BrModelFree
            mov ecx, dword ptr [edi + 0xe0c]
            add esp, 4
            mov edx, offset MakeCarModelsMaterialsSingleSided
            push edi
            call DRActorEnumRecurse
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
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
    }
}
