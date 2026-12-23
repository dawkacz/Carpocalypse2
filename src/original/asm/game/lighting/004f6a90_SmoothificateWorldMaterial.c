/* Original assembly of SmoothificateWorldMaterial. lighting.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6a90
void C2_NAKED C2_HOOK_FASTCALL SmoothificateWorldMaterial(br_material* pMaterial) {
    __asm {
            cmp dword ptr [gNbPixelBits], 0x10
            jne L004f6b48
            mov edx, dword ptr [ecx + 0x94]
            mov eax, 0x5ba0
            cmp edx, eax
            jne L004f6b11
            fld dword ptr [ecx + 0x10]
            fcomp qword ptr [gMatchDouble_0058afd0]
            mov dword ptr [ecx + 0x94], eax
            xor edx, edx
            fnstsw ax
            test ah, 0x41
            je L004f6ac9
            mov edx, 1
    L004f6ac9:
            mov eax, 0x3f800000
            mov dword ptr [ecx + 0x10], eax
            mov dword ptr [ecx + 0x14], eax
            mov eax, dword ptr [ecx + 0x20]
            test al, 4
            jne L004f6ae0
            mov edx, 1
    L004f6ae0:
            or al, 4
            test al, 1
            mov dword ptr [ecx + 0x20], eax
            jne L004f6aee
            mov edx, 1
    L004f6aee:
            or al, 1
            test al, 2
            mov dword ptr [ecx + 0x20], eax
            je L004f6afc
            mov edx, 1
    L004f6afc:
            and al, 0xfd
            test edx, edx
            mov dword ptr [ecx + 0x20], eax
            je L004f6b48
            push 6
            push ecx
            call BrMaterialUpdate
            add esp, 8
            ret
    L004f6b11:
            mov dword ptr [ecx + 0x94], 0
            mov eax, dword ptr [gLighting_data+0xc]
            mov dword ptr [ecx + 0x10], eax
            mov eax, dword ptr [ecx + 0x20]
            mov edx, dword ptr [gLighting_data+0x10]
            and al, 0xfd
            or al, 5
            push 6
            push ecx
            mov dword ptr [ecx + 0x14], edx
            mov dword ptr [ecx + 0x18], 0
            mov dword ptr [ecx + 0x20], eax
            call BrMaterialUpdate
            add esp, 8
    L004f6b48:
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
