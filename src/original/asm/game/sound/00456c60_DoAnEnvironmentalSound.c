/* Original assembly of DoAnEnvironmentalSound. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00456c60
void C2_NAKED C2_HOOK_FASTCALL DoAnEnvironmentalSound(void* pSrc_object, tEnvironment_sound_generator_info* pEnv_info, int pVolume, br_vector3* pPos) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov ebx, ecx
            call GetTotalTime
            mov esi, eax
            mov eax, dword ptr [edi]
            xor ebp, ebp
            sub eax, ebp
            je L00456d62
            dec eax
            je L00456d40
            dec eax
            jne L00456d7c
            or edx, 0xffffffff
            xor eax, eax
            mov esi, offset gEnvironment_sound_sources
    L00456c93:
            mov ecx, dword ptr [esi + 0x10]
            cmp ecx, 1
            jne L00456ca0
            cmp dword ptr [esi + 0x14], ebx
            je L00456caf
    L00456ca0:
            test ecx, ecx
            jne L00456ca6
            mov edx, eax
    L00456ca6:
            inc eax
            add esi, 0x1c
            cmp eax, 5
            jl L00456c93
    L00456caf:
            cmp eax, 5
            jne L00456cd4
            test edx, edx
            jl L00456cd2
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea esi, [eax*4 + gEnvironment_sound_sources]
            mov dword ptr [esi + 0x10], 1
            mov dword ptr [esi + 0x14], ebx
            jmp L00456cd4
    L00456cd2:
            xor esi, esi
    L00456cd4:
            test esi, esi
            je L00456d34
            mov edx, dword ptr [esp + 0x18]
            lea ecx, [esi + 4]
            push -1
            mov eax, dword ptr [edx]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esi + 0x18], 1
            mov dword ptr [ecx + 8], edx
            mov ecx, dword ptr [edi + 0x14]
            call IRandomPosNeg
            mov ecx, dword ptr [esi]
            add eax, 0x10000
            mov edx, dword ptr [edi + 0x10]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            dec edx
            push eax
            push -1
            push -1
            push 0xbf800000
            push ecx
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [gCar_outlet]
            xor edx, edx
            mov dx, word ptr [edi + eax*2 + 0x18]
            call S3UpdateSoundSource
    L00456d34:
            mov dword ptr [gINT_0079e140], 1
            jmp L00456d7c
    L00456d40:
            mov ecx, dword ptr [edi + 0xc]
            cmp esi, ecx
            jb L00456d7c
            mov eax, dword ptr [edi + 4]
            mov edx, esi
            sub edx, ecx
            mov ebp, 1
            cmp edx, eax
            jbe L00456d5e
            add esi, eax
            mov dword ptr [edi + 0xc], esi
            jmp L00456d7c
    L00456d5e:
            add eax, ecx
            jmp L00456d79
    L00456d62:
            cmp esi, dword ptr [edi + 0xc]
            jb L00456d7c
            mov edx, dword ptr [edi + 8]
            mov ecx, dword ptr [edi + 4]
            mov ebp, 1
            call IRandomBetween
            add eax, esi
    L00456d79:
            mov dword ptr [edi + 0xc], eax
    L00456d7c:
            test ebp, ebp
            je L00456e13
            mov ecx, dword ptr [edi + 0x14]
            call IRandomPosNeg
            mov edx, dword ptr [edi + 0x10]
            mov ebx, eax
            add ebx, 0x10000
            dec edx
            xor ecx, ecx
            call IRandomBetween
            xor esi, esi
            mov si, word ptr [edi + eax*2 + 0x18]
            mov eax, dword ptr [gSound_enabled]
            mov edi, dword ptr [gCar_outlet]
            test eax, eax
            je L00456e13
            mov ebp, dword ptr [esp + 0x14]
            test ebp, ebp
            je L00456df7
            cmp esi, 0x3e8
            je L00456df7
            cmp esi, 0xbb8
            jl L00456dd5
            cmp esi, 0xbbf
            jle L00456df7
    L00456dd5:
            cmp esi, 0x14b4
            jl L00456de5
            cmp esi, 0x14c8
            jle L00456df7
    L00456de5:
            mov eax, dword ptr [esp + 0x18]
            mov edx, esi
            push eax
            push ebx
            push 0
            push ebp
            mov ecx, edi
            call PipeSingleSound
    L00456df7:
            mov ecx, dword ptr [esp + 0x18]
            push 0x10000
            push ebx
            push ebp
            push 1
            push offset gZero_v__car
            push ecx
            mov edx, esi
            mov ecx, edi
            call S3StartSound3D
    L00456e13:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
