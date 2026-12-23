/* Original assembly of NetOptions_Cancel. frontend_network_options.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00473550
int C2_NAKED C2_HOOK_FASTCALL NetOptions_Cancel(tFrontend_spec* pFrontend) {
    __asm {
            push esi
            push edi
            mov ecx, 0xc
            mov esi, offset gFrontend_backup_net_options
            mov edi, offset gFrontend_net_options
            xor eax, eax
            rep movsd
            pop edi
            pop esi
            ret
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
