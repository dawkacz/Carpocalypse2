/* Original assembly of MakePedNoise. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cd880
void C2_NAKED C2_HOOK_FASTCALL MakePedNoise(tPedestrian* pPed, int pArg2, int pArg3, tPhysics_object* pCollision_info) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cd9d4
            mov ecx, dword ptr [eax + 0x9c]
            test ecx, ecx
            je L004cd8f5
            mov edx, dword ptr [eax + 0xa0]
            test edx, edx
            jl L004cd8f5
            call DRS3SoundStillPlaying
            test eax, eax
            je L004cd8f5
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [eax + 0xa0]
            cmp ecx, edi
            je L004cd9d4
            mov dl, byte ptr [edi + gPed_noise_table]
            test dl, dl
            jne L004cd9d4
            mov dl, byte ptr [ecx + gPed_noise_table]
            test dl, dl
            je L004cd9d4
            mov ecx, dword ptr [eax + 0x9c]
            call DRS3StopSound
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [eax + 0x9c], 0
    L004cd8f5:
            mov ecx, dword ptr [esi + 0xc]
            mov ebx, dword ptr [esp + 0x14]
            lea eax, [edi + edi*2]
            mov byte ptr [ecx + 0x20], bl
            mov edx, dword ptr [esi + 0xc]
            mov dword ptr [edx + 0xa0], edi
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [edx + 0x64]
            xor edx, edx
            mov dx, word ptr [ecx + eax*4]
            lea ebp, [ecx + eax*4]
            dec edx
            xor ecx, ecx
            call IRandomBetween
            xor edi, edi
            mov di, word ptr [ebp + eax*2 + 2]
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L004cd991
            mov ecx, dword ptr [eax + 0x23c]
            test ecx, ecx
            je L004cd991
            cmp byte ptr [eax + 0x238], 1
            jne L004cd991
            cmp dword ptr [ecx + 0xc], 8
            jne L004cd991
            fld dword ptr [gAverage_ped_scale]
            fdivr qword ptr [gConst_ped_sound_pitch]
            push 0x10000
            call _ftol
            mov ecx, dword ptr [gPedestrians_outlet]
            xor edx, edx
            test ebx, ebx
            push eax
            push 0xff
            sete dl
            push 0xff
            push edx
            mov edx, edi
            call DRS3StartSound2
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [ecx + 0x9c], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L004cd991:
            fld dword ptr [gAverage_ped_scale]
            fdivr qword ptr [gConst_ped_sound_pitch]
            push 0x10000
            call _ftol
            mov ecx, dword ptr [gPedestrians_outlet]
            xor edx, edx
            test ebx, ebx
            push eax
            push 0xff
            sete dl
            push edx
            lea eax, [esi + 0x1c]
            push offset gZero_v__car
            push eax
            mov edx, edi
            call DRS3StartSound3D
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [ecx + 0x9c], eax
    L004cd9d4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    }
}
