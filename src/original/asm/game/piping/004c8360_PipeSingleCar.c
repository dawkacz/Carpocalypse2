/* Original assembly of PipeSingleCar. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c8360
void C2_NAKED C2_HOOK_FASTCALL PipeSingleCar(int pCar_id, br_matrix34* pMatrix, br_vector3* pV, float pSpeedo_speed, float pRevs, int pGear, int pFrame_collision_flag, undefined4 pArg7) {
    __asm {
            mov eax, dword ptr [esp + 0x18]
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            push esi
            fld dword ptr [esp + 0x14]
            neg ebx
            push edi
            push eax
            sbb ebx, ebx
            mov esi, edx
            mov edi, ecx
            push 0x40
            push 4
            and ebx, 0x800
            call _ftol
            mov ecx, eax
            mov eax, 0x66666667
            imul ecx
            fld dword ptr [esp + 0x20]
            fmul qword ptr [gDouble_0058a908]
            sar edx, 2
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            and edx, 0x7ff
            add ebx, edx
            mov edx, dword ptr [esp + 0x28]
            inc edx
            shl edx, 0xc
            add ebx, edx
            push ebx
            push 0x3e
            push 2
            call _ftol
            push eax
            mov eax, dword ptr [esp + 0x2c]
            push 0x3c
            push 2
            push eax
            push 0x30
            push 0xc
            push esi
            push 0
            push 0x30
            push 5
            push edi
            push 5
            call ARDoSingleVariedSession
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
            nop
            nop
    }
}
