/* Original assembly of S3Service. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00564358
void C2_NAKED C2_HOOK_FASTCALL S3Service(int pInside_cockpit, int pThings_moved) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x18
            mov dword ptr [ebp - 0x18], edx
            mov dword ptr [ebp - 0x14], ecx
            mov dword ptr [ebp - 4], 0
            mov eax, dword ptr [ebp - 0x14]
            mov dword ptr [gS3_inside_cockpit], eax
            cmp dword ptr [gS3_enabled], 0
            je L00564561
            call PDGetTotalTime
            mov dword ptr [ebp - 0x10], eax
            mov ecx, dword ptr [ebp - 0x10]
            sub ecx, dword ptr [gS3_last_service_time]
            mov dword ptr [gS3_delta_time], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [gS3_last_service_time], edx
            mov ecx, dword ptr [gS3_delta_time]
            call PDS3ServiceCDA
            cmp dword ptr [ebp - 0x18], 1
            jne L005643bb
            call S3UpdateListenerVectors
            call S3UpdateSourceVectors
    L005643bb:
            mov eax, dword ptr [gS3_state+0xc]
            mov dword ptr [ebp - 8], eax
            jmp L005643ce
    L005643c5:
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ecx + 0x18]
            mov dword ptr [ebp - 8], edx
    L005643ce:
            cmp dword ptr [ebp - 8], 0
            je L0056454f
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 0xc], ecx
            jmp L005643ec
    L005643e3:
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x64]
            mov dword ptr [ebp - 0xc], eax
    L005643ec:
            cmp dword ptr [ebp - 0xc], 0
            je L0056454a
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx + 8], 0
            je L0056444c
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx + 8], 0
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x60], 0
            je L0056442b
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ecx + 0x60]
            cmp dword ptr [edx + 0x30], 2
            jne L0056442b
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x60]
            mov ecx, dword ptr [ecx]
            call S3ReleaseSound
    L0056442b:
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx], 0
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x20], 1
            je L00564447
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [ecx + 0x1c], 0
    L00564447:
            jmp L00564511
    L0056444c:
            mov edx, dword ptr [ebp - 0xc]
            cmp dword ptr [edx + 0x14], 0
            je L005644f8
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax], 0
            je L005644f8
            mov ecx, dword ptr [ebp - 0xc]
            call S3Service3D
            test eax, eax
            jne L005644b2
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx + 0x74], 0
            je L005644a8
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x74]
            cmp dword ptr [eax + 0x1c], 0
            je L005644a6
            push -1
            push -1
            push 0
            push -1
            push -1
            push 0xbf800000
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ecx + 0x74]
            push edx
            or edx, 0xffffffff
            xor ecx, ecx
            call S3UpdateSoundSource
    L005644a6:
            jmp L005644b0
    L005644a8:
            mov ecx, dword ptr [ebp - 0xc]
            call S3StopChannel
    L005644b0:
            jmp L005644f6
    L005644b2:
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x74], 0
            je L005644f6
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ecx + 0x74]
            cmp dword ptr [edx + 0x1c], 0
            je L005644f6
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x1c]
            call S3SoundStillPlaying
            test eax, eax
            jne L005644f6
            push -1
            push -1
            push 0
            push -1
            push -1
            push 0xbf800000
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ecx + 0x74]
            push edx
            or edx, 0xffffffff
            xor ecx, ecx
            call S3UpdateSoundSource
    L005644f6:
            jmp L00564511
    L005644f8:
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x20], 1
            jne L00564511
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx], 0
            je L00564511
            mov ecx, dword ptr [ebp - 0xc]
            call S3ServiceMIDIChannel
    L00564511:
            cmp dword ptr [ebp - 0x18], 2
            jge L00564545
            mov edx, dword ptr [gS3_last_service_time_spatial]
            cmp edx, dword ptr [gS3_last_service_time]
            jae L00564545
            mov dword ptr [ebp - 4], 1
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax], 0
            jne L00564545
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx + 0x14], 2
            jne L00564545
            mov ecx, dword ptr [ebp - 0xc]
            call S3ServiceSpatialSound
    L00564545:
            jmp L005643e3
    L0056454a:
            jmp L005643c5
    L0056454f:
            cmp dword ptr [ebp - 4], 0
            je L00564561
            mov edx, dword ptr [gS3_last_service_time]
            mov dword ptr [gS3_last_service_time_spatial], edx
    L00564561:
            mov esp, ebp
            pop ebp
            ret
    }
}
