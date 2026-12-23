/* Original assembly of PHILAddActiveObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b6210
int C2_NAKED C2_HOOK_FASTCALL PHILAddActiveObject(tPhysics_object* pInfo, undefined4* pArg2, const br_vector3* pArg3, const br_vector3* pArg4) {
    __asm {
            mov eax, dword ptr [gPHIL_enabled]
            push ebx
            push esi
            mov esi, edx
            test eax, eax
            mov ebx, ecx
            je L004b6226
            xor eax, eax
            pop esi
            pop ebx
            ret 8
    L004b6226:
            push edi
            mov ecx, ebx
            call PHILAddObject
            test eax, eax
            jne L004b626f
            test esi, esi
            je L004b625d
            mov eax, dword ptr [gPHIL_enabled]
            test eax, eax
            jne L004b625d
            mov al, byte ptr [ebx + 0x239]
            cmp al, 2
            mov eax, dword ptr [ebx + 0x240]
            jne L004b6275
            lea edi, [eax + 0x30]
            mov ecx, 0xc
            rep movsd
            or byte ptr [eax + 0x60], 4
    L004b625d:
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            push 0
            push ecx
            mov ecx, ebx
            call PHILMakeObjectActive
    L004b626f:
            pop edi
            pop esi
            pop ebx
            ret 8
    L004b6275:
            test eax, eax
            je L004b629a
            cmp dword ptr [eax + 8], 1
            je L004b628a
            mov eax, 4
            pop edi
            pop esi
            pop ebx
            ret 8
    L004b628a:
            mov eax, dword ptr [eax]
            mov ecx, 0xc
            mov edi, dword ptr [eax]
            add edi, 0x2c
            rep movsd
            jmp L004b625d
    L004b629a:
            pop edi
            pop esi
            mov eax, 3
            pop ebx
            ret 8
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
