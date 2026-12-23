/* Original assembly of RemoveCarFromEffects. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fe2c0
void C2_NAKED C2_HOOK_FASTCALL RemoveCarFromEffects(tCar_spec* pCar) {
    __asm {
            push ebx
            push esi
            push edi
            mov edi, ecx
            mov eax, offset gSmoke_column+0x4
            xor ebx, ebx
    L004fe2cc:
            cmp dword ptr [eax], edi
            jne L004fe2d8
            mov dword ptr [eax + 0x10], ebx
            mov dword ptr [eax], ebx
            mov dword ptr [eax + 8], ebx
    L004fe2d8:
            add eax, 0x7c
            cmp eax, offset gSparks+0x4
            jl L004fe2cc
            mov esi, dword ptr [gSpark_flags]
            xor ecx, ecx
            mov edx, offset gSparks
    L004fe2ef:
            mov eax, 1
            shl eax, cl
            test esi, eax
            je L004fe305
            cmp dword ptr [edx + 0x38], edi
            jne L004fe305
            not eax
            mov dword ptr [edx], ebx
            and esi, eax
    L004fe305:
            add edx, 0x40
            inc ecx
            cmp edx, offset gLollipop_model
            jl L004fe2ef
            mov eax, dword ptr [gCar_to_view]
            mov dword ptr [gSpark_flags], esi
            cmp edi, eax
            jne L004fe34d
            mov esi, offset gProgram_state+0xac
            mov word ptr [gCamera_yaw], bx
            mov dword ptr [gCar_to_view], esi
            call InitialiseExternalCamera
            mov ecx, dword ptr [gCar_to_view]
            mov edx, 0xc8
            call PositionExternalCamera
            mov dword ptr [gCar_to_view], esi
    L004fe34d:
            pop edi
            pop esi
            pop ebx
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
