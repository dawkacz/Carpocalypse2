/* Original assembly of PHILActivatePassive. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b71b0
void C2_NAKED C2_HOOK_FASTCALL PHILActivatePassive(tPhysics_object* pObject, tPhysics_object* pActivator) {
    __asm {
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov eax, dword ptr [esi + 0x240]
            test eax, eax
            je L004b7209
            cmp dword ptr [eax + 8], 1
            jne L004b7209
            mov eax, dword ptr [gPHIL_original_activate_passive]
            test eax, eax
            je L004b71d3
            mov ecx, esi
            call eax
    L004b71d3:
            mov eax, dword ptr [gPHIL_callbacks]
            mov eax, dword ptr [eax + 0x14]
            test eax, eax
            je L004b71f9
            mov edx, edi
            mov ecx, esi
            call eax
            test eax, eax
            je L004b7218
            push 1
            push 0
            xor edx, edx
            mov ecx, esi
            call PHILMakeObjectActive
            pop edi
            pop esi
            ret
    L004b71f9:
            push 1
            push 0
            xor edx, edx
            mov ecx, esi
            call PHILMakeObjectActive
            pop edi
            pop esi
            ret
    L004b7209:
            mov eax, dword ptr [esi + 0x19c]
            or ah, 0x10
            mov dword ptr [esi + 0x19c], eax
    L004b7218:
            pop edi
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
