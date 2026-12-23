/* Original assembly of MungeSoundGenerators. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00456ea0
void C2_NAKED C2_HOOK_FASTCALL MungeSoundGenerators(void) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            call GetTotalTime
            mov ecx, dword ptr [gAmbient_sound]
            xor ebx, ebx
            cmp ecx, ebx
            je L00457249
            mov edx, dword ptr [gNext_sound_generator_munging]
            sub eax, edx
            cmp eax, 0xc8
            jb L00457194
            mov ecx, dword ptr [gEnvironmental_sound_sources_buffer_index]
            mov edi, edx
            xor ecx, 1
            add edi, 0xc8
            mov eax, ecx
            mov edx, offset gCamera_to_world+0x24
            shl eax, 3
            sub eax, ecx
            lea ecx, [esp + 0x14]
            push ecx
            push offset FoundSoundSource
            lea eax, [eax + eax*4]
            push 0x1003
            shl eax, 5
            push ebx
            push 0x29
            add eax, offset gEnvironmental_sound_sources_buffer
            push 1
            push 0x41200000
            mov ecx, offset gProgram_state+0x1ba0
            mov dword ptr [gNext_sound_generator_munging], edi
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x34], eax
            call ProcessNearbyActors
            mov eax, dword ptr [gProgram_state+0x1c04]
            mov edx, dword ptr [gProgram_state+0x1c08]
            cmp eax, ebx
            jle L00456feb
    L00456f3b:
            cmp dword ptr [edx], 2
            jne L00456fda
            fld dword ptr [edx + 0x74]
            fld dword ptr [edx + 0x70]
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fld dword ptr [edx + 0x78]
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcomp dword ptr [gMatchFloat_00589f20]
            fnstsw ax
            test ah, 1
            je L00456fda
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x18]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            inc ecx
            mov dword ptr [esp + 0x14], ecx
            mov ecx, 9
            lea eax, [esi + eax*8]
            lea esi, [edx + 4]
            mov edi, eax
            mov dword ptr [eax + 0x24], edx
            rep movsd
            mov esi, dword ptr [edx + 0x70]
            lea ecx, [eax + 0x2c]
            mov dword ptr [eax + 0x2c], esi
            mov esi, dword ptr [edx + 0x74]
            mov dword ptr [ecx + 4], esi
            mov esi, dword ptr [edx + 0x78]
            mov dword ptr [eax + 0x28], 0
            mov dword ptr [ecx + 8], esi
    L00456fda:
            mov eax, dword ptr [gProgram_state+0x1c04]
            inc ebx
            add edx, 0x7c
            cmp ebx, eax
            jl L00456f3b
    L00456feb:
            mov eax, dword ptr [gNum_active_non_cars]
            xor ebp, ebp
            test eax, eax
            jle L004570f2
            mov ebx, offset gActive_non_car_list
    L00456fff:
            mov edi, dword ptr [ebx]
            mov edx, dword ptr [edi + 8]
            mov ecx, dword ptr [edx]
            test ecx, ecx
            je L004570e1
            mov eax, dword ptr [ecx + 0x18]
            test eax, eax
            je L004570e1
            mov eax, dword ptr [eax + 4]
            test eax, eax
            je L004570e1
            cmp byte ptr [eax], 0x29
            jne L004570e1
            fld dword ptr [ecx + 0x54]
            fld dword ptr [ecx + 0x50]
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fld dword ptr [ecx + 0x58]
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gMatchFloat_00589f20]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004570e1
            mov esi, dword ptr [esp + 0x14]
            lea edx, [esp + 0x14]
            call FoundSoundSource
            cmp dword ptr [esp + 0x14], esi
            jle L004570e1
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [ecx + 0x68]
            fcomp dword ptr [gMatchData_00589ea0]
            fnstsw ax
            test ah, 0x40
            je L004570c5
            fld dword ptr [ecx + 0x6c]
            fcomp dword ptr [gMatchData_00589ea0]
            fnstsw ax
            test ah, 0x40
            je L004570c5
            fld dword ptr [ecx + 0x70]
            fcomp dword ptr [gMatchData_00589ea0]
            fnstsw ax
            test ah, 0x40
            jne L004570e1
    L004570c5:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, esi
            shl eax, 3
            sub eax, esi
            mov esi, dword ptr [ecx + eax*8 + 0x24]
            add esi, 0x28
            lea edi, [ecx + eax*8]
            mov ecx, 9
            rep movsd
    L004570e1:
            mov eax, dword ptr [gNum_active_non_cars]
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L00456fff
    L004570f2:
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x10], 0
            test ecx, ecx
            jle L0045717d
            mov edx, dword ptr [esp + 0x18]
            mov esi, dword ptr [gEnvironmental_sound_sources_buffer_index]
            lea edi, [edx + 0x28]
            mov edx, dword ptr [gCount_environmental_sound_sources]
    L00457115:
            mov eax, esi
            xor ecx, ecx
            shl eax, 3
            sub eax, esi
            lea eax, [eax + eax*4]
            shl eax, 5
            add eax, offset gEnvironmental_sound_sources_buffer
            test edx, edx
            jle L00457158
            mov ebx, dword ptr [edi - 4]
    L00457130:
            cmp dword ptr [eax + 0x24], ebx
            jne L0045713c
            mov ebp, dword ptr [eax + 0x28]
            cmp ebp, dword ptr [edi]
            je L00457146
    L0045713c:
            inc ecx
            add eax, 0x38
            cmp ecx, edx
            jl L00457130
            jmp L00457158
    L00457146:
            mov eax, dword ptr [eax + 0xc]
            mov dword ptr [edi - 0x1c], eax
            mov esi, dword ptr [gEnvironmental_sound_sources_buffer_index]
            mov edx, dword ptr [gCount_environmental_sound_sources]
    L00457158:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            inc eax
            add edi, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L00457115
            xor esi, 1
            mov dword ptr [gCount_environmental_sound_sources], ecx
            mov dword ptr [gEnvironmental_sound_sources_buffer_index], esi
            jmp L0045719a
    L0045717d:
            mov esi, dword ptr [gEnvironmental_sound_sources_buffer_index]
            mov dword ptr [gCount_environmental_sound_sources], ecx
            xor esi, 1
            mov dword ptr [gEnvironmental_sound_sources_buffer_index], esi
            jmp L0045719a
    L00457194:
            mov esi, dword ptr [gEnvironmental_sound_sources_buffer_index]
    L0045719a:
            mov eax, esi
            xor ebx, ebx
            shl eax, 3
            sub eax, esi
            lea esi, [eax + eax*4]
            mov eax, dword ptr [gCount_environmental_sound_sources]
            shl esi, 5
            add esi, offset gEnvironmental_sound_sources_buffer
            test eax, eax
            jle L00457249
    L004571bc:
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            lea eax, [esi + 0x2c]
            mov ecx, dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x34]
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            test ecx, ecx
            mov edi, ecx
            fsqrt
            fstp st(1)
            jne L00457212
            mov edi, dword ptr [esi + 0x24]
    L00457212:
            fld dword ptr [gMatchFloat_00589f18]
            fsub st(0), st(1)
            push eax
            fmul dword ptr [gMatchFloat_00589eb0]
            fmul dword ptr [gFLOAT_00589f1c]
            call _ftol
            push eax
            mov edx, esi
            mov ecx, edi
            fstp st(0)
            call DoAnEnvironmentalSound
            mov eax, dword ptr [gCount_environmental_sound_sources]
            inc ebx
            add esi, 0x38
            cmp ebx, eax
            jl L004571bc
    L00457249:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
            nop
            nop
    }
}
