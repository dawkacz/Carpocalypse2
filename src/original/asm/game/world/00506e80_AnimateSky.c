/* Original assembly of AnimateSky. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00506e80
void C2_NAKED C2_HOOK_FASTCALL AnimateSky(void) {
    __asm {
            push esi
            push edi
            call GetTotalTime
            mov ecx, dword ptr [gTrack_flic_buffer]
            test ecx, ecx
            je L00506f32
            mov ecx, dword ptr [gTrack_flic_descriptor+0x70]
            mov edi, eax
            cmp eax, ecx
            jge L00506ea8
            lea edx, [ecx + ecx]
            sub edx, eax
            mov eax, edx
    L00506ea8:
            test ecx, ecx
            je L00506eca
            sub eax, ecx
            xor edx, edx
            div dword ptr [gTrack_flic_descriptor+0x30]
            mov ecx, dword ptr [gTrack_flic_descriptor+0x4c]
            mov edx, dword ptr [gTrack_flic_descriptor+0x50]
            add ecx, edx
            xor edx, edx
            div ecx
            jmp L00506ecf
    L00506eca:
            mov edx, 1
    L00506ecf:
            test edx, edx
            jle L00506f32
            mov esi, edx
    L00506ed5:
            mov ecx, offset gTrack_flic_descriptor
            call PlayNextFlicFrame
            test eax, eax
            je L00506f24
            mov ecx, offset gTrack_flic_descriptor
            call EndFlic
            mov eax, dword ptr [gTrack_flic_buffer]
            mov ecx, dword ptr [gTrack_flic_buffer_size]
            push 0
            push 0
            push 0
            push 0
            push eax
            push ecx
            push offset gTrack_flic_descriptor
            or edx, 0xffffffff
            mov ecx, offset gTrack_flic_descriptor+0x8
            call StartFlic
            mov edx, dword ptr [gProgram_state+0x1bdc]
            mov ecx, offset gTrack_flic_descriptor
            call AssertFlicPixelmap
    L00506f24:
            mov dword ptr [gTrack_flic_descriptor+0x70], edi
            call SkyTextureChanged
            dec esi
            jne L00506ed5
    L00506f32:
            pop edi
            pop esi
            ret
    }
}
