/* Original assembly of FUN_004c71e0. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c71e0
void C2_NAKED C2_HOOK_FASTCALL FUN_004c71e0(uintptr_t pOwner, void* pData, undefined4 pArg3, undefined4 pArg4, undefined4 pArg5, undefined4 pArg6, tCar_spec* pArg7, void* pArg8, br_pixelmap* pArg9) {
    __asm {
            mov eax, dword ptr [esp + 4]
            mov dword ptr [gUNK_0069410c], eax
            mov eax, dword ptr [esp + 0x1c]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push 0x50
            push 4
            push eax
            mov eax, dword ptr [esp + 0x24]
            push 0x44
            push 0xc
            push eax
            mov eax, dword ptr [esp + 0x2c]
            push 0x40
            push 4
            push eax
            mov eax, dword ptr [esp + 0x34]
            push 0x3c
            push 4
            push eax
            mov eax, dword ptr [gUNK_0069410c]
            push 0x38
            push 4
            push eax
            push 0x34
            push 4
            push eax
            push 0x30
            push 4
            push edx
            push 0
            push 0x30
            push 8
            push ecx
            push 0x10
            call ARAddVariedDataToSession
            add esp, 0x6c
            ret 0x1c
            nop
            nop
            nop
            nop
            nop
            nop
            call GetTotalTime
            push eax
            push 0
            push 4
            push 1
            push 0
            push 0
            call ARAddVariedDataToSession
            add esp, 0x18
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            mov eax, dword ptr [esp + 0x18]
            push ebx
            push esi
            push edi
            fld dword ptr [esp + 0x18]
            mov edi, ecx
            push eax
            mov ecx, dword ptr [esp + 0x20]
            mov esi, edx
            push 0x40
            push 4
            lea ebx, [ecx + 1]
            shl ebx, 0xc
            call _ftol
            mov ecx, eax
            mov eax, 0x66666667
            imul ecx
            fld dword ptr [esp + 0x20]
            fmul qword ptr [gDouble_0058a908]
            sar edx, 2
            mov ecx, dword ptr [esp + 0x2c]
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            and edx, 0x7ff
            add ebx, edx
            neg ecx
            sbb ecx, ecx
            and ecx, 0x800
            add ebx, ecx
            push ebx
            push 0x3e
            push 2
            call _ftol
            mov edx, dword ptr [esp + 0x28]
            push eax
            push 0x3c
            push 2
            push edx
            push 0x30
            push 0xc
            push esi
            push 0
            push 0x30
            push 5
            push edi
            push 5
            call ARAddVariedDataToSession
            add esp, 0x48
            pop edi
            pop esi
            pop ebx
            ret 0x18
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
