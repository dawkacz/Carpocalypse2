/* Original assembly of FUN_004ddde0. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ddde0
void C2_NAKED C2_HOOK_FASTCALL FUN_004ddde0(tCar_spec* pCar) {
    __asm {
            push ebx
            push esi
            push edi
            mov edi, ecx
            mov esi, offset gShit_mines+0x30
            xor ebx, ebx
    L004dddec:
            mov al, byte ptr [esi - 0x30]
            lea ecx, [esi - 0x30]
            test al, 1
            je L004dde09
            cmp dword ptr [esi - 8], edi
            jne L004dddfe
            mov dword ptr [esi - 8], ebx
    L004dddfe:
            cmp dword ptr [esi], edi
            jne L004dde09
            mov dword ptr [esi], ebx
            call MineExplode
    L004dde09:
            add esi, 0x38
            cmp esi, offset gPickedup_powerups+0x10
            jl L004dddec
            pop edi
            pop esi
            pop ebx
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
