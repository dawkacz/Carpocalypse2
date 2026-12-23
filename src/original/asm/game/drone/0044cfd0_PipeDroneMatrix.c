/* Original assembly of PipeDroneMatrix. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044cfd0
void C2_NAKED C2_HOOK_FASTCALL PipeDroneMatrix(tDrone_spec* pDrone) {
    __asm {
            sub esp, 0x20
            push esi
            mov esi, ecx
            push 0x3f800000
            push 0xbf800000
            mov eax, dword ptr [esi + 0xec]
            mov ecx, dword ptr [eax + 0x2c]
            push ecx
            call DRScalarToU16
            mov edx, dword ptr [esi + 0xec]
            mov word ptr [esp + 0xc], ax
            push 0x3f800000
            mov eax, dword ptr [edx + 0x30]
            push 0xbf800000
            push eax
            call DRScalarToU16
            mov ecx, dword ptr [esi + 0xec]
            mov word ptr [esp + 0xe], ax
            push 0x3f800000
            mov edx, dword ptr [ecx + 0x34]
            push 0xbf800000
            push edx
            call DRScalarToU16
            mov word ptr [esp + 0x10], ax
            mov eax, dword ptr [esi + 0xec]
            push 0x3f800000
            push 0xbf800000
            mov ecx, dword ptr [eax + 0x38]
            push ecx
            call DRScalarToU16
            mov edx, dword ptr [esi + 0xec]
            mov word ptr [esp + 0x12], ax
            push 0x3f800000
            mov eax, dword ptr [edx + 0x3c]
            push 0xbf800000
            push eax
            call DRScalarToU16
            mov ecx, dword ptr [esi + 0xec]
            mov word ptr [esp + 0x14], ax
            push 0x3f800000
            mov edx, dword ptr [ecx + 0x40]
            push 0xbf800000
            push edx
            call DRScalarToU16
            mov word ptr [esp + 0x16], ax
            mov eax, dword ptr [esi + 0xec]
            push 0x3f800000
            push 0xbf800000
            mov ecx, dword ptr [eax + 0x44]
            push ecx
            call DRScalarToU16
            mov edx, dword ptr [esi + 0xec]
            mov word ptr [esp + 0x18], ax
            push 0x3f800000
            mov eax, dword ptr [edx + 0x48]
            push 0xbf800000
            push eax
            call DRScalarToU16
            mov ecx, dword ptr [esi + 0xec]
            mov word ptr [esp + 0x1a], ax
            push 0x3f800000
            mov edx, dword ptr [ecx + 0x4c]
            push 0xbf800000
            push edx
            call DRScalarToU16
            mov word ptr [esp + 0x1c], ax
            mov eax, dword ptr [esi + 0xec]
            push 0x447a0000
            push 0xc47a0000
            mov ecx, dword ptr [eax + 0x50]
            push ecx
            call DRScalarToU16
            mov edx, dword ptr [esi + 0xec]
            mov word ptr [esp + 0x1e], ax
            push 0x447a0000
            mov eax, dword ptr [edx + 0x54]
            push 0xc47a0000
            push eax
            call DRScalarToU16
            push 0x447a0000
            mov word ptr [esp + 0x24], ax
            push 0xc47a0000
            mov ecx, dword ptr [esi + 0xec]
            mov edx, dword ptr [ecx + 0x58]
            push edx
            call DRScalarToU16
            fld dword ptr [esi + 0x70]
            fcomp dword ptr [gMatchFloat_00589dc0]
            mov word ptr [esp + 0x22], ax
            fnstsw ax
            test ah, 1
            je L0044d157
            fld dword ptr [esi + 0x70]
            fstp dword ptr [esp + 4]
            jmp L0044d15f
    L0044d157:
            mov dword ptr [esp + 4], 0x42c80000
    L0044d15f:
            mov al, byte ptr [esi + 0xd8]
            test al, al
            je L0044d172
            mov eax, dword ptr [esi + 0x48]
            mov dword ptr [esp + 8], eax
            jmp L0044d17b
    L0044d172:
            fld dword ptr [esi + 0x48]
            fchs
            fstp dword ptr [esp + 8]
    L0044d17b:
            mov edx, dword ptr [esp + 4]
            lea ecx, [esp + 0xc]
            push ecx
            push 0x42c80000
            push 0
            push edx
            call DRScalarToU16
            push eax
            mov eax, dword ptr [esi + 0x74]
            push 0x3f800000
            push 0
            push eax
            call DRScalarToU16
            mov ecx, dword ptr [esp + 0x10]
            push eax
            push 0x43fa0000
            push 0xc3fa0000
            push ecx
            call DRScalarToU16
            mov edx, eax
            mov ecx, esi
            call PipeSingleDroneCornerPos
            pop esi
            add esp, 0x20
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
    }
}
