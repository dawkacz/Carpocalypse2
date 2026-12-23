/* Original assembly of ReadPowerupSmashables. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004efa00
void C2_NAKED C2_HOOK_FASTCALL ReadPowerupSmashables(FILE* pF) {
    __asm {
            sub esp, 8
            xor eax, eax
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ecx, 0xb8
            mov edi, offset gPowerup_pickup_smashable
            rep stosd
            mov ecx, esi
            call GetAnInt
            xor edi, edi
            mov dword ptr [gPowerup_pickup_smashable+0x18], eax
            test eax, eax
            jle L004efa50
            mov ebx, offset gPowerup_pickup_smashable+0x1c
    L004efa2e:
            mov ecx, esi
            call GetAnInt
            mov edx, eax
            mov ecx, offset gTrack_storage_space
            call LoadSingleSound
            mov dword ptr [ebx], eax
            mov eax, dword ptr [gPowerup_pickup_smashable+0x18]
            inc edi
            add ebx, 4
            cmp edi, eax
            jl L004efa2e
    L004efa50:
            push offset gPowerup_pickup_smashable+0x28
            mov edx, offset gPowerup_pickup_smashable+0x2c
            mov ecx, esi
            call ReadShrapnelSpec
            mov edx, offset gPowerup_pickup_smashable+0x23c
            mov ecx, esi
            call ReadExplosion
            mov edx, offset gPowerup_pickup_smashable+0x244
            mov ecx, esi
            call ReadSpillData
            mov edx, offset gPowerup_pickup_smashable+0x274
            mov ecx, esi
            call ReadNonCarCuboidActivation
            mov edx, offset gPowerup_pickup_smashable+0x27c
            mov ecx, esi
            call ReadShrapnelSideEffects
            mov ecx, esi
            call GetAnInt
            mov dword ptr [gPowerup_pickup_smashable+0x288], eax
            mov al, byte ptr [gPowerup_pickup_smashable+0x288]
            test al, 1
            je L004efab2
            mov ecx, esi
            call GetAnInt
            mov dword ptr [gPowerup_pickup_smashable+0x284], eax
    L004efab2:
            mov ecx, esi
            call GetAnInt
            mov edx, offset gRepeatability_names
            mov ecx, esi
            push 4
            mov dword ptr [gPowerup_pickup_smashable+0x28c], eax
            call GetALineAndInterpretCommand
            test eax, eax
            mov dword ptr [gPowerup_pickup_smashable+0x290], eax
            je L004efb07
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [gPowerup_pickup_smashable+0x294]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [gPowerup_pickup_smashable+0x298]
            mov ecx, esi
            call GetAnInt
            mov ecx, esi
            mov dword ptr [gPowerup_pickup_smashable+0x29c], eax
            call GetAnInt
            mov dword ptr [gPowerup_pickup_smashable+0x2a0], eax
    L004efb07:
            mov ecx, esi
            call GetAnInt
            xor ebp, ebp
            mov byte ptr [gPowerup_pickup_smashable+0x2a8], al
            test al, al
            jbe L004efb52
            mov edi, offset gPowerup_pickup_smashable+0x2aa
    L004efb1e:
            lea eax, [esp + 0x14]
            lea edx, [esp + 0x10]
            push eax
            mov ecx, esi
            call GetPairOfInts
            inc ebp
            add edi, 4
            mov cx, word ptr [esp + 0x10]
            mov dx, word ptr [esp + 0x14]
            mov word ptr [edi - 2], cx
            mov word ptr [edi - 4], dx
            mov eax, dword ptr [gPowerup_pickup_smashable+0x2a8]
            and eax, 0xff
            cmp ebp, eax
            jl L004efb1e
    L004efb52:
            mov ecx, 0xb8
            xor eax, eax
            mov edi, offset gPowerup_respawn_smashable
            mov ebp, 3
            rep stosd
            mov ecx, esi
            mov dword ptr [gPowerup_pickup_smashable+0x8], ebp
            mov dword ptr [gPowerup_pickup_smashable+0xc], ebp
            call GetAnInt
            xor edi, edi
            mov dword ptr [gPowerup_respawn_sound_count], eax
            test eax, eax
            jle L004efbaa
            mov ebx, offset gPowerup_respawn_sound_ids
    L004efb88:
            mov ecx, esi
            call GetAnInt
            mov edx, eax
            mov ecx, offset gTrack_storage_space
            call LoadSingleSound
            mov dword ptr [ebx], eax
            mov eax, dword ptr [gPowerup_respawn_sound_count]
            inc edi
            add ebx, 4
            cmp edi, eax
            jl L004efb88
    L004efbaa:
            push offset gPowerup_respawn_sound_ids+0xc
            mov edx, offset gPowerup_respawn_sound_ids+0x10
            mov ecx, esi
            call ReadShrapnelSpec
            mov edx, offset gPowerup_respawn_explosion
            mov ecx, esi
            call ReadExplosion
            mov edx, offset gPowerup_respawn_spill_time_offset
            mov ecx, esi
            call ReadSpillData
            mov edx, offset gPowerup_respawn_smashable+0x274
            mov ecx, esi
            call ReadNonCarCuboidActivation
            mov edx, offset gPowerup_respawn_smashable+0x27c
            mov ecx, esi
            call ReadShrapnelSideEffects
            mov ecx, esi
            call GetAnInt
            mov dword ptr [gPowerup_respawn_smashable+0x288], eax
            mov al, byte ptr [gPowerup_respawn_smashable+0x288]
            test al, 1
            je L004efc0c
            mov ecx, esi
            call GetAnInt
            mov dword ptr [gPowerup_respawn_smashable+0x284], eax
    L004efc0c:
            mov ecx, esi
            call GetAnInt
            mov edx, offset gRepeatability_names
            mov ecx, esi
            push 4
            mov dword ptr [gPowerup_respawn_smashable+0x28c], eax
            call GetALineAndInterpretCommand
            test eax, eax
            mov dword ptr [gPowerup_respawn_smashable+0x290], eax
            je L004efc61
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [gPowerup_respawn_smashable+0x294]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [gPowerup_respawn_smashable+0x298]
            mov ecx, esi
            call GetAnInt
            mov ecx, esi
            mov dword ptr [gPowerup_respawn_smashable+0x29c], eax
            call GetAnInt
            mov dword ptr [gPowerup_respawn_smashable+0x2a0], eax
    L004efc61:
            mov ecx, esi
            call GetAnInt
            xor ebx, ebx
            mov byte ptr [gPowerup_respawn_smashable+0x2a8], al
            test al, al
            jbe L004efcae
            mov edi, offset gPowerup_respawn_smashable+0x2aa
    L004efc78:
            lea ecx, [esp + 0x10]
            lea edx, [esp + 0x14]
            push ecx
            mov ecx, esi
            call GetPairOfInts
            inc ebx
            add edi, 4
            mov dx, word ptr [esp + 0x14]
            mov ax, word ptr [esp + 0x10]
            mov word ptr [edi - 2], dx
            mov word ptr [edi - 4], ax
            mov ecx, dword ptr [gPowerup_respawn_smashable+0x2a8]
            and ecx, 0xff
            cmp ebx, ecx
            jl L004efc78
    L004efcae:
            mov ecx, 0xb8
            xor eax, eax
            mov edi, offset gUnknown_smashable_006a3660
            mov dword ptr [gPowerup_respawn_smashable+0x8], ebp
            rep stosd
            pop edi
            mov dword ptr [gPowerup_respawn_smashable+0xc], ebp
            mov dword ptr [gUnknown_smashable_006a3660+0x8], ebp
            mov dword ptr [gUnknown_smashable_006a3660+0xc], ebp
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
            nop
            nop
            nop
            nop
    }
}
