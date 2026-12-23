/* Original assembly of NetOptions_Ok. frontend_network_options.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00473470
int C2_NAKED C2_HOOK_FASTCALL NetOptions_Ok(tFrontend_spec* pFrontend) {
    __asm {
            push esi
            push edi
            mov esi, ecx
            mov edx, 1
            call WhichItemIsSelectedIn
            sub eax, 2
            mov edx, 2
            neg eax
            sbb eax, eax
            mov ecx, esi
            inc eax
            mov dword ptr [gFrontend_net_options], eax
            call WhichItemIsSelectedIn
            sub eax, 5
            mov edx, 3
            neg eax
            sbb eax, eax
            mov ecx, esi
            inc eax
            mov dword ptr [gFrontend_net_options+0xc], eax
            call WhichItemIsSelectedIn
            sub eax, 8
            mov edx, 4
            neg eax
            sbb eax, eax
            mov ecx, esi
            inc eax
            mov dword ptr [gFrontend_net_options+0x10], eax
            call WhichItemIsSelectedIn
            sub eax, 0xb
            mov edx, 6
            neg eax
            sbb eax, eax
            mov ecx, esi
            inc eax
            mov dword ptr [gFrontend_net_options+0x18], eax
            call WhichItemIsSelectedIn
            sub eax, 0x11
            mov edx, 5
            neg eax
            sbb eax, eax
            mov ecx, esi
            inc eax
            mov dword ptr [gFrontend_net_options+0x24], eax
            call WhichItemIsSelectedIn
            sub eax, 0xe
            mov edx, 7
            mov ecx, esi
            mov dword ptr [gFrontend_net_options+0x28], eax
            call WhichItemIsSelectedIn
            sub eax, 0x14
            mov ecx, 0xc
            mov dword ptr [gFrontend_net_options+0x2c], eax
            mov eax, dword ptr [gNet_last_game_type]
            mov esi, offset gFrontend_net_options
            mov edi, offset gNet_settings
            rep movsd
            lea edi, [eax + eax*2]
            mov ecx, 0xc
            shl edi, 4
            add edi, offset gNet_settings+0x30
            mov esi, offset gFrontend_net_options
            rep movsd
            call SaveOptions
            xor eax, eax
            pop edi
            pop esi
            ret
            nop
    }
}
