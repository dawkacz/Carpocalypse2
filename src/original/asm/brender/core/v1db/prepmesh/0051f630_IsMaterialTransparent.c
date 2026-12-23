/* Original assembly of IsMaterialTransparent. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051f630
int C2_NAKED C2_HOOK_STDCALL IsMaterialTransparent(const br_material* material) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            test ecx, ecx
            je L0051f697
            mov eax, dword ptr [ecx + 0x40]
            test eax, eax
            je L0051f65e
            mov al, byte ptr [eax + 0x2c]
            cmp al, 0xd
            je L0051f68f
            cmp al, 0xe
            je L0051f68f
            cmp al, 0x12
            je L0051f68f
            cmp al, 0x18
            je L0051f68f
            cmp al, 0x19
            je L0051f68f
            cmp al, 0x1a
            je L0051f68f
            cmp al, 0x1f
            je L0051f68f
    L0051f65e:
            mov eax, dword ptr [ecx + 0x4c]
            test eax, eax
            jne L0051f68f
            mov ecx, dword ptr [ecx + 0x58]
            test ecx, ecx
            je L0051f697
            mov eax, dword ptr [ecx]
            test eax, eax
            je L0051f68a
    L0051f672:
            cmp eax, 0xbe
            je L0051f68a
            cmp eax, 0xbf
            je L0051f68a
            mov eax, dword ptr [ecx + 8]
            add ecx, 8
            test eax, eax
            jne L0051f672
    L0051f68a:
            cmp dword ptr [ecx], 0
            je L0051f697
    L0051f68f:
            mov eax, 1
            ret 4
    L0051f697:
            xor eax, eax
            ret 4
            nop
            nop
            nop
            nop
    }
}
