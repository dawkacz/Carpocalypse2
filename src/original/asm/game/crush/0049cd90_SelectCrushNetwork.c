/* Original assembly of SelectCrushNetwork. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049cd90
int C2_NAKED C2_HOOK_FASTCALL SelectCrushNetwork(undefined4* pField, tPhysics_object* pObject, int pMode) {
    __asm {
    L0049cd90:
            push ecx
            push ebx
            push ebp
            push esi
            mov ebx, edx
            mov esi, ecx
            push edi
            test ebx, ebx
            mov dword ptr [esp + 0x10], esi
            je L0049cdbd
            mov al, byte ptr [esi + 1]
            mov cl, byte ptr [ebx + 0x190]
            cmp al, cl
            je L0049cdbd
            mov edx, 0x659d18
            mov ecx, 9
            call PhysicsError
    L0049cdbd:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, ebx
            push ecx
            mov ecx, esi
            call SetObjectNetworkStuff
            mov ebp, eax
            mov al, byte ptr [esi]
            test al, 0x80
            je L0049ce4c
            jmp L0049cdd9
    L0049cdd5:
            mov esi, dword ptr [esp + 0x10]
    L0049cdd9:
            test ebx, ebx
            lea edi, [ebp + esi]
            je L0049ce00
            mov eax, dword ptr [ebx + 0x224]
            test eax, eax
            je L0049ce00
            mov cl, byte ptr [edi + 1]
    L0049cdee:
            cmp byte ptr [eax + 0x190], cl
            je L0049ce56
            mov eax, dword ptr [eax + 0x220]
            test eax, eax
            jne L0049cdee
    L0049ce00:
            xor esi, esi
    L0049ce02:
            test ebx, ebx
            je L0049ce25
            mov eax, dword ptr [ebx + 0x224]
            test eax, eax
            je L0049ce25
            mov cl, byte ptr [edi + 1]
    L0049ce13:
            cmp byte ptr [eax + 0x190], cl
            je L0049ce27
            mov eax, dword ptr [eax + 0x220]
            test eax, eax
            jne L0049ce13
    L0049ce25:
            xor eax, eax
    L0049ce27:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, edi
            push edx
            mov edx, eax
            call L0049cd90
            add ebp, eax
            test esi, esi
            je L0049ce47
            mov eax, dword ptr [ebx + 0xf0]
            mov dword ptr [esi + 0xf0], eax
    L0049ce47:
            test byte ptr [edi], 0x40
            jne L0049cdd5
    L0049ce4c:
            pop edi
            mov eax, ebp
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
    L0049ce56:
            mov esi, eax
            jmp L0049ce02
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
