/* Original assembly of LoadCarShrapnelMaterials. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00488f00
void C2_NAKED C2_HOOK_FASTCALL LoadCarShrapnelMaterials(FILE* pF, tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0x100
            push ebx
            push ebp
            push esi
            mov esi, edx
            mov ebp, ecx
            call GetAnInt
            xor ebx, ebx
            mov dword ptr [esi + 0x6c], eax
            test eax, eax
            jle L00488f5a
            push edi
            lea edi, [esi + 0x84]
    L00488f22:
            lea edx, [esp + 0x10]
            mov ecx, ebp
            call GetALineAndDontArgue
            test esi, esi
            je L00488f3e
            mov eax, dword ptr [esi + 0xc]
            mov edx, 2
            cmp eax, 5
            jg L00488f43
    L00488f3e:
            mov edx, 1
    L00488f43:
            lea ecx, [esp + 0x10]
            call GetSimpleMaterial
            mov dword ptr [edi], eax
            mov eax, dword ptr [esi + 0x6c]
            inc ebx
            add edi, 4
            cmp ebx, eax
            jl L00488f22
            pop edi
    L00488f5a:
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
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
