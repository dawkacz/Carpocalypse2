/* Original assembly of PipeSingleOilSpill. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c82e0
void C2_NAKED C2_HOOK_FASTCALL PipeSingleOilSpill(int pIndex, br_matrix34* pMat, br_scalar pFull_size, br_scalar pGrow_rate, tU32 pSpill_time, tU32 pStop_time, tCar_spec* pCar, br_vector3* pOriginal_pos, br_pixelmap* pPixelmap) {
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
            call ARDoSingleVariedSession
            add esp, 0x6c
            ret 0x1c
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
