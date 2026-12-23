/* Original assembly of InitDroneSpec. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00451210
void C2_NAKED C2_HOOK_FASTCALL InitDroneSpec(tDrone_spec* pDrone_spec, int pNode) {
    __asm {
            push ebx
            push esi
            push edi
            mov ebx, edx
            mov esi, ecx
            push offset gMatchData_00595114
            call DoNotDprintf
            mov ecx, 0x176
            xor eax, eax
            mov edi, esi
            or edx, 0xffffffff
            rep stosd
            lea eax, [ebx + ebx*8]
            xor ecx, ecx
            mov word ptr [esi + 0xa], bx
            mov word ptr [esi + 8], bx
            lea eax, [ebx + eax*2]
            mov word ptr [esi + 0xe], dx
            mov word ptr [esi + 0xc], dx
            mov dword ptr [esi + 0x18], ecx
            lea eax, [ebx + eax*4]
            mov dword ptr [esi + 0x1c], ecx
            mov dword ptr [esi + 0x20], ecx
            mov edi, dword ptr [gDrone_path_nodes]
            shl eax, 2
            add esp, 4
            mov edi, dword ptr [edi + eax]
            mov dword ptr [esi + 0x24], edi
            mov edi, dword ptr [gDrone_path_nodes]
            mov edi, dword ptr [edi + eax + 4]
            mov dword ptr [esi + 0x28], edi
            mov edi, dword ptr [gDrone_path_nodes]
            mov edi, dword ptr [edi + eax + 8]
            mov dword ptr [esi + 0xdc], ecx
            mov dword ptr [esi + 0x2c], edi
            mov edi, dword ptr [gDrone_path_nodes]
            movsx eax, word ptr [edi + eax + 0x130]
            mov edi, eax
            mov dword ptr [esi + 0xf4], edx
            shl edi, 4
            add edi, eax
            mov dword ptr [esi + 0x38], ecx
            mov dword ptr [esi + 0x5d4], ecx
            lea eax, [edi*8 + gDrone_forms]
            pop edi
            mov dword ptr [esi + 4], eax
            mov eax, 0x3f800000
            mov dword ptr [esi + 0xe4], eax
            mov dword ptr [esi + 0x48], eax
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
    }
}
