/* Original assembly of SmoothificatePowerupMaterial. lighting.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6a20
void C2_NAKED C2_HOOK_FASTCALL SmoothificatePowerupMaterial(br_material* pMaterial) {
    __asm {
            fld dword ptr [ecx + 0x10]
            fcomp qword ptr [gMatchDouble_0058afd0]
            xor edx, edx
            mov dword ptr [ecx + 0x94], 0x5ba0
            fnstsw ax
            test ah, 0x41
            je L004f6a41
            mov edx, 1
    L004f6a41:
            mov eax, 0x3f800000
            mov dword ptr [ecx + 0x10], eax
            mov dword ptr [ecx + 0x14], eax
            mov eax, dword ptr [ecx + 0x20]
            test al, 4
            jne L004f6a58
            mov edx, 1
    L004f6a58:
            or al, 4
            test al, 1
            mov dword ptr [ecx + 0x20], eax
            jne L004f6a66
            mov edx, 1
    L004f6a66:
            or al, 1
            test al, 2
            mov dword ptr [ecx + 0x20], eax
            je L004f6a74
            mov edx, 1
    L004f6a74:
            and al, 0xfd
            test edx, edx
            mov dword ptr [ecx + 0x20], eax
            je L004f6a88
            push 6
            push ecx
            call BrMaterialUpdate
            add esp, 8
    L004f6a88:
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
