/* Original assembly of ReinitSmashing. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f5750
void C2_NAKED C2_HOOK_FASTCALL ReinitSmashing(void) {
    __asm {
            mov eax, offset gSmash_glass_fragments+0x8
            xor ecx, ecx
    L004f5757:
            mov dword ptr [eax], ecx
            add eax, 0x38
            cmp eax, offset gSmashable_track_indexable_triggers+0x8
            jl L004f5757
            mov eax, offset gDecals+0x4
    L004f5768:
            mov dword ptr [eax], ecx
            add eax, 8
            cmp eax, offset gCount_queued_smashes
            jl L004f5768
            mov eax, offset gQueued_net_smashes+0x4
    L004f5779:
            mov dword ptr [eax], ecx
            add eax, 0x38
            cmp eax, offset gPowerup_queue+0x4
            jl L004f5779
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [gSize_powerup_queue], ecx
            cmp eax, 2
            mov dword ptr [gCount_host_smashes], ecx
            jne L004f57b2
            push 0xd1
            push 0xdac0
            call BrMemAllocate
            add esp, 8
            mov dword ptr [gNet_host_smashes], eax
    L004f57b2:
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
            nop
            nop
            nop
            nop
    }
}
