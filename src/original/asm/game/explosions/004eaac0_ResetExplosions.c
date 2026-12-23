/* Original assembly of ResetExplosions. explosions.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eaac0
void C2_NAKED C2_HOOK_FASTCALL ResetExplosions(void) {
    __asm {
            mov eax, offset gExplosions+0xa
            xor ecx, ecx
    L004eaac7:
            mov dword ptr [eax - 0xa], ecx
            mov byte ptr [eax], cl
            add eax, 0x78
            cmp eax, offset gSmash_explosions+0x2
            jl L004eaac7
            mov eax, offset gSmash_explosions+0x4
    L004eaadb:
            mov dword ptr [eax], ecx
            add eax, 0xc8
            cmp eax, offset gPowerup_respawn_smashable+0x4
            jl L004eaadb
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
