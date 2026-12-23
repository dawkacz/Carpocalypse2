/* Original assembly of NetworkJoinMenuOutfunc. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00468260
int C2_NAKED C2_HOOK_FASTCALL NetworkJoinMenuOutfunc(tFrontend_spec* pFrontend) {
    __asm {
            push ebx
            push esi
            push edi
            call NetEndJoinList
            mov ebx, dword ptr [gLast_graph_sel]
            xor edi, edi
            mov esi, offset gGames_to_join
    L00468275:
            cmp edi, ebx
            je L0046828a
            mov ecx, dword ptr [esi]
            test ecx, ecx
            je L0046828a
            call NetDisposeGameDetails
            mov dword ptr [esi], 0
    L0046828a:
            add esi, 8
            inc edi
            cmp esi, offset gINT_00688748
            jl L00468275
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            ret
            nop
            nop
            nop
            nop
    }
}
