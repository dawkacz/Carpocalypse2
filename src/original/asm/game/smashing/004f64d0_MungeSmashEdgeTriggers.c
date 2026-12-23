/* Original assembly of MungeSmashEdgeTriggers. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f64d0
void C2_NAKED C2_HOOK_FASTCALL MungeSmashEdgeTriggers(tU32 pTime) {
    __asm {
            mov eax, dword ptr [gLast_munge_smash_edge_triggers]
            mov edx, dword ptr [gPHIL_last_physics_tick]
            cmp eax, edx
            push esi
            je L004f6514
            mov eax, dword ptr [gCount_track_smashable_environment_specs]
            xor esi, esi
            test eax, eax
            jle L004f6514
            mov edx, dword ptr [gTrack_smashable_environment_specs]
            lea eax, [edx + 0x10]
    L004f64f4:
            mov edx, dword ptr [eax]
            test edx, edx
            je L004f6504
            cmp edx, ecx
            je L004f6504
            mov dword ptr [eax], 0
    L004f6504:
            mov edx, dword ptr [gCount_track_smashable_environment_specs]
            inc esi
            add eax, 0x2e0
            cmp esi, edx
            jl L004f64f4
    L004f6514:
            mov eax, dword ptr [gPHIL_last_physics_tick]
            pop esi
            mov dword ptr [gLast_munge_smash_edge_triggers], eax
            ret
    }
}
