/* Original assembly of DisposePedPersonality. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004077f0
void C2_NAKED C2_HOOK_FASTCALL DisposePedPersonality(tPed_personality* pPersonality) {
    __asm {
            mov eax, dword ptr [gPed_67697c]
            sub esp, 0x10
            mov eax, dword ptr [eax + 0x20]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            test eax, eax
            je L00407807
            call eax
    L00407807:
            mov eax, dword ptr [edi + 0x30]
            test eax, eax
            je L00407817
            push eax
            call BrMemFree
            add esp, 4
    L00407817:
            mov ecx, dword ptr [edi + 0x28]
            mov dword ptr [esp + 0x1c], 0
            mov al, byte ptr [ecx + 0x29]
            test al, al
            jbe L004078ce
            xor ebp, ebp
            mov dword ptr [esp + 0x14], ebp
    L00407833:
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x18], 0
            add ebp, 4
    L00407842:
            mov edx, dword ptr [edi + 0x2c]
            mov eax, dword ptr [esp + 0x10]
            cmp dword ptr [edx + eax], 0
            je L00407896
            mov esi, ebp
            mov ebx, 1
    L00407856:
            mov ecx, dword ptr [edi + 0x2c]
            mov edx, dword ptr [ecx + esi]
            push edx
            call BrModelRemove
            mov eax, dword ptr [edi + 0x2c]
            add esp, 4
            mov ecx, dword ptr [eax + esi]
            push ecx
            call BrModelFree
            add esp, 4
            add esi, 4
            dec ebx
            jne L00407856
            mov eax, dword ptr [esp + 0x18]
            mov esi, dword ptr [esp + 0x10]
            inc eax
            add esi, 8
            add ebp, 8
            cmp eax, 4
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x10], esi
            jl L00407842
    L00407896:
            mov edx, dword ptr [edi + 0x2c]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edx + eax + 0x38]
            test ecx, ecx
            je L004078aa
            call FreePhysicsJoint
    L004078aa:
            mov ecx, dword ptr [edi + 0x28]
            mov eax, dword ptr [esp + 0x1c]
            mov ebp, dword ptr [esp + 0x14]
            xor edx, edx
            mov dl, byte ptr [ecx + 0x29]
            inc eax
            add ebp, 0x3c
            cmp eax, edx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x14], ebp
            jl L00407833
    L004078ce:
            mov eax, dword ptr [edi + 0x2c]
            test eax, eax
            je L004078de
            push eax
            call BrMemFree
            add esp, 4
    L004078de:
            test edi, edi
            je L004078eb
            push edi
            call BrMemFree
            add esp, 4
    L004078eb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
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
    }
}
