/* Original assembly of DisposeSoundSources. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00455de0
void C2_NAKED C2_HOOK_FASTCALL DisposeSoundSources(void) {
    __asm {
            push ecx
            mov eax, dword ptr [gSound_available]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x10], 0
            je L00455f6c
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            jne L00455e16
            call S3Enable
            mov eax, 1
            mov dword ptr [gSound_enabled], eax
            mov dword ptr [esp + 0x10], eax
    L00455e16:
            mov ecx, dword ptr [gSound_sources_inited]
            test ecx, ecx
            je L00455f37
            mov ecx, dword ptr [gEngine_outlet]
            test eax, eax
            je L00455e33
            call S3StopOutletSound
    L00455e33:
            mov eax, dword ptr [gProgram_state+0x4c]
            test eax, eax
            je L00455e4c
            mov eax, dword ptr [gProgram_state+0x50]
            test eax, eax
            jl L00455e4c
            mov ecx, 1
            jmp L00455e4e
    L00455e4c:
            xor ecx, ecx
    L00455e4e:
            xor edx, edx
            call S3Service
            mov ebx, 3
    L00455e5a:
            test ebx, ebx
            jne L00455e65
            mov ebp, 1
            jmp L00455e6e
    L00455e65:
            mov ecx, ebx
            call GetCarCount
            mov ebp, eax
    L00455e6e:
            xor edi, edi
            test ebp, ebp
            jle L00455ee7
    L00455e74:
            test ebx, ebx
            jne L00455e7f
            mov esi, offset gProgram_state+0xac
            jmp L00455e8a
    L00455e7f:
            mov edx, edi
            mov ecx, ebx
            call GetCarSpec
            mov esi, eax
    L00455e8a:
            test esi, esi
            je L00455e94
            cmp dword ptr [esi + 0xc], 8
            je L00455ea2
    L00455e94:
            cmp dword ptr [gSound_detail_level], 3
            je L00455ea2
            cmp ebx, 3
            jne L00455ee2
    L00455ea2:
            mov eax, dword ptr [esi + 0x1370]
            test eax, eax
            je L00455ed8
            mov ecx, dword ptr [gEngine_outlet]
            push 0x10000
            push 0x10000
            push 0
            push 0
            push 0
            push 0
            push eax
            or edx, 0xffffffff
            call S3UpdateSoundSource
            mov ecx, dword ptr [esi + 0x1370]
            call S3ReleaseSoundSource
    L00455ed8:
            mov dword ptr [esi + 0x1370], 0
    L00455ee2:
            inc edi
            cmp edi, ebp
            jl L00455e74
    L00455ee7:
            mov esi, offset gEnvironment_sound_sources
    L00455eec:
            mov eax, dword ptr [esi]
            test eax, eax
            je L00455f16
            mov ecx, dword ptr [gCar_outlet]
            push 0x10000
            push 0x10000
            push 0
            push 0
            push 0
            push 0x42c80000
            push eax
            or edx, 0xffffffff
            call S3BindAmbientSoundToOutlet
    L00455f16:
            add esi, 0x1c
            cmp esi, offset gEffects_outlet
            jl L00455eec
            dec ebx
            jns L00455e5a
            mov eax, dword ptr [gSound_enabled]
            mov dword ptr [gSound_sources_inited], 0
    L00455f37:
            mov ecx, dword ptr [esp + 0x10]
            test ecx, ecx
            je L00455f6c
            test eax, eax
            je L00455f5d
            call S3StopAllOutletSounds
            call S3Disable
            mov dword ptr [gSound_enabled], 0
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00455f5d:
            call S3Enable
            mov dword ptr [gSound_enabled], 1
    L00455f6c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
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
    }
}
