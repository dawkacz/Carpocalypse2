/* Original assembly of MakeObjectListDoSomething. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b9f40
void C2_NAKED C2_HOOK_FASTCALL MakeObjectListDoSomething(tPhysics_object* pObject) {
    __asm {
    L004b9f40:
            push ebx
            push esi
            mov esi, ecx
            xor ebx, ebx
            cmp esi, ebx
            je L004b9f80
    L004b9f4a:
            cmp byte ptr [esi + 0xec], bl
            je L004b9f67
            mov eax, dword ptr [gFace_num__car]
            mov byte ptr [esi + 0xec], bl
            add eax, -2
            mov word ptr [esi + 0x178], ax
    L004b9f67:
            mov ecx, dword ptr [esi + 0x224]
            cmp ecx, ebx
            je L004b9f76
            call L004b9f40
    L004b9f76:
            mov esi, dword ptr [esi + 0x220]
            cmp esi, ebx
            jne L004b9f4a
    L004b9f80:
            pop esi
            pop ebx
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
