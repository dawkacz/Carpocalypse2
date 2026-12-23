/* Original assembly of ChangedObjectsCallbacks. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b6be0
void C2_NAKED C2_HOOK_FASTCALL ChangedObjectsCallbacks(tPhysics_object* pObjects, tPhysics_callbacks* pCallbacks, tU32 pPeriod) {
    __asm {
            push ebp
            push esi
            mov esi, ecx
            mov ebp, edx
            test esi, esi
            je L004b6cd4
            push edi
            push ebx
            mov ebx, 1
    L004b6bf5:
            mov eax, dword ptr [gPHIL_enabled]
            test eax, eax
            jne L004b6c1c
            mov al, byte ptr [esi + 0x239]
            cmp al, 2
            mov eax, dword ptr [esi + 0x240]
            jne L004b6c13
            mov eax, dword ptr [eax + 8]
            jmp L004b6c1e
    L004b6c13:
            test eax, eax
            je L004b6c1c
            mov eax, dword ptr [eax + 8]
            jmp L004b6c1e
    L004b6c1c:
            xor eax, eax
    L004b6c1e:
            cmp eax, 2
            jne L004b6cc4
            mov al, byte ptr [esi + 0xec]
            test al, al
            je L004b6c8e
            mov eax, dword ptr [esi + 0x240]
            test eax, eax
            je L004b6cc4
            test byte ptr [eax + 4], 2
            je L004b6cc4
            mov eax, dword ptr [ebp + 0x10]
            test eax, eax
            je L004b6c54
            mov ecx, esi
            call eax
            test eax, eax
            je L004b6cc4
    L004b6c54:
            mov eax, dword ptr [gPHIL_enabled]
            test eax, eax
            jne L004b6cc4
            cmp byte ptr [esi + 0x239], 2
            jne L004b6c71
            mov ecx, dword ptr [esi + 0x240]
            mov dword ptr [ecx + 8], ebx
            jmp L004b6cc4
    L004b6c71:
            mov eax, dword ptr [esi + 0x240]
            test eax, eax
            je L004b6cc4
            mov dword ptr [eax + 8], ebx
            mov eax, dword ptr [esi + 0x19c]
            or al, 0x20
            mov dword ptr [esi + 0x19c], eax
            jmp L004b6cc4
    L004b6c8e:
            mov eax, dword ptr [ebp + 0xc]
            test eax, eax
            je L004b6c9d
            mov edx, dword ptr [esp + 0x14]
            mov ecx, esi
            call eax
    L004b6c9d:
            mov eax, dword ptr [esi + 0x240]
            test eax, eax
            je L004b6cc4
            test byte ptr [eax + 4], 4
            je L004b6cc4
            test esi, esi
            mov edi, esi
            je L004b6cc4
    L004b6cb3:
            mov ecx, edi
            call PipeSinglePHILObject
            mov edi, dword ptr [edi + 0x224]
            test edi, edi
            jne L004b6cb3
    L004b6cc4:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004b6bf5
            pop ebx
            pop edi
    L004b6cd4:
            pop esi
            pop ebp
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
