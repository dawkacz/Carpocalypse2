/* Original assembly of DRS3StopAllOutletSounds. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00455990
int C2_NAKED C2_HOOK_FASTCALL DRS3StopAllOutletSounds(void) {
    __asm {
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L004559dc
            push esi
            call S3StopAllOutletSounds
            mov esi, eax
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L004559d8
            mov eax, dword ptr [gProgram_state+0x4c]
            test eax, eax
            je L004559cc
            mov eax, dword ptr [gProgram_state+0x50]
            test eax, eax
            jl L004559cc
            mov ecx, 1
            mov edx, ecx
            call S3Service
            mov eax, esi
            pop esi
            ret
    L004559cc:
            xor ecx, ecx
            mov edx, 1
            call S3Service
    L004559d8:
            mov eax, esi
            pop esi
            ret
    L004559dc:
            xor eax, eax
            ret
            nop
    }
}
