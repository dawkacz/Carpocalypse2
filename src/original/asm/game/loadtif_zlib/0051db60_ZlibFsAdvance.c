/* Original assembly of ZlibFsAdvance. loadtif_zlib.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051db60
void C2_NAKED C2_HOOK_CDECL ZlibFsAdvance(br_size_t advance, void* context) {
    __asm {
            mov eax, dword ptr [esp + 4]
            mov ecx, eax
            dec eax
            test ecx, ecx
            je L0051db86
            push edi
            mov edi, dword ptr [esp + 0xc]
            push esi
            lea esi, [eax + 1]
    L0051db74:
            push 1
            lea edx, [esp + 0x10]
            mov ecx, edi
            call gzread
            dec esi
            jne L0051db74
            pop esi
            pop edi
    L0051db86:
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
    }
}
