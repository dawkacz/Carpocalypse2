/* Original assembly of DfBlockSizeText. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c780
int C2_NAKED C2_HOOK_STDCALL DfBlockSizeText(br_datafile* df, void* base, int block_size, int block_stride, int block_count, int size) {
    __asm {
            mov eax, dword ptr [esp + 0x18]
            imul eax, dword ptr [esp + 0x14]
            imul eax, dword ptr [esp + 0xc]
            add eax, 0x1f
            cdq
            and edx, 0x1f
            add eax, edx
            sar eax, 5
            add eax, 2
            ret 0x18
    }
}
