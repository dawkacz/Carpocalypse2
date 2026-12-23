/* Original assembly of InitSoundSources. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00455bb0
void C2_NAKED C2_HOOK_FASTCALL InitSoundSources(void) {
    __asm {
            push ecx
            mov eax, dword ptr [gSound_available]
            mov dword ptr [esp], 0
            test eax, eax
            je L00455dda
            mov eax, dword ptr [gSound_enabled]
            push edi
            push esi
            push ebp
            test eax, eax
            push ebx
            jne L00455be6
            call S3Enable
            mov eax, 1
            mov dword ptr [gSound_enabled], eax
            mov dword ptr [esp + 0x10], eax
    L00455be6:
            fld dword ptr [gCamera_to_world]
            fld dword ptr [gCamera_to_world+0x4]
            fld dword ptr [gCamera_to_world+0x8]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589e90]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589e90]
            fld dword ptr [gCamera_to_world+0x28]
            fxch st(3)
            fmul dword ptr [gMatchFloat_00589e90]
            fxch st(3)
            fstp dword ptr [gCamera_position+0x4]
            mov ecx, dword ptr [gCamera_to_world+0x2c]
            mov eax, dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fstp dword ptr [gCamera_left]
            mov dword ptr [gCamera_position+0x8], ecx
            mov ecx, offset gCamera_position
            fstp dword ptr [gCamera_left+0x4]
            mov dword ptr [gCamera_position], eax
            fstp dword ptr [gCamera_left+0x8]
            call S3BindListenerPositionBRender
            mov ecx, offset gCamera_velocity
            call S3BindListenerVelocityBRender
            mov ecx, offset gCamera_left
            call S3BindListenerLeftBRender
            mov eax, dword ptr [gSound_sources_inited]
            test eax, eax
            jne L00455d91
            mov edi, 3
    L00455c78:
            test edi, edi
            jne L00455c83
            mov ebp, 1
            jmp L00455c8c
    L00455c83:
            mov ecx, edi
            call GetCarCount
            mov ebp, eax
    L00455c8c:
            xor ebx, ebx
            test ebp, ebp
            jle L00455d24
    L00455c96:
            call PossibleService
            test edi, edi
            jne L00455ca6
            mov esi, offset gProgram_state+0xac
            jmp L00455cb1
    L00455ca6:
            mov edx, ebx
            mov ecx, edi
            call GetCarSpec
            mov esi, eax
    L00455cb1:
            test esi, esi
            je L00455cbb
            cmp dword ptr [esi + 0xc], 8
            je L00455cc9
    L00455cbb:
            cmp dword ptr [gSound_detail_level], 3
            jge L00455cc9
            cmp edi, 3
            jne L00455d1b
    L00455cc9:
            mov edx, dword ptr [gEngine_outlet]
            lea ecx, [esi + 0x4c]
            push edx
            lea edx, [esi + 0x13cc]
            call S3CreateSoundSourceBR
            test eax, eax
            mov dword ptr [esi + 0x1370], eax
            je L00455d1b
            cmp edi, 3
            je L00455cf5
            mov edx, dword ptr [esi + 0x470]
            jmp L00455cfa
    L00455cf5:
            mov edx, 0x14e6
    L00455cfa:
            mov ecx, dword ptr [gEngine_outlet]
            push 0x10000
            push 0x10000
            push 0
            push 0
            push 0
            push 0x437a0000
            push eax
            call S3BindAmbientSoundToOutlet
    L00455d1b:
            inc ebx
            cmp ebx, ebp
            jl L00455c96
    L00455d24:
            dec edi
            jns L00455c78
            mov esi, offset gEnvironment_sound_sources
    L00455d30:
            lea ecx, [esi + 4]
            mov dword ptr [ecx + 0xc], 0
            mov eax, dword ptr [esi]
            test eax, eax
            jne L00455d7c
            mov eax, dword ptr [gCar_outlet]
            mov edx, offset gZero_v__car
            push eax
            call S3CreateSoundSourceBR
            test eax, eax
            mov dword ptr [esi], eax
            je L00455d7c
            mov ecx, dword ptr [gCar_outlet]
            push 0x10000
            push 0x10000
            push 0
            push 0
            push 0
            push 0x42c80000
            push eax
            mov edx, 0x14e6
            call S3BindAmbientSoundToOutlet
    L00455d7c:
            add esi, 0x1c
            cmp esi, offset gEffects_outlet
            jl L00455d30
            mov dword ptr [gSound_sources_inited], 1
    L00455d91:
            mov eax, dword ptr [esp + 0x10]
            xor esi, esi
            cmp eax, esi
            je L00455dc4
            cmp dword ptr [gSound_enabled], esi
            je L00455db5
            call S3StopAllOutletSounds
            call S3Disable
            mov dword ptr [gSound_enabled], esi
            jmp L00455dc4
    L00455db5:
            call S3Enable
            mov dword ptr [gSound_enabled], 1
    L00455dc4:
            pop ebx
            mov dword ptr [gCount_environmental_sound_sources], esi
            mov dword ptr [gEnvironmental_sound_sources_buffer_index], esi
            mov dword ptr [gNext_sound_generator_munging], esi
            pop ebp
            pop esi
            pop edi
    L00455dda:
            pop ecx
            ret
            nop
            nop
            nop
            nop
    }
}
