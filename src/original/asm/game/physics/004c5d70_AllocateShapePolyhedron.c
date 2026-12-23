/* Original assembly of AllocateShapePolyhedron. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c5d70
C2_NAKED tCollision_shape_polyhedron* C2_HOOK_FASTCALL AllocateShapePolyhedron(int pCount_points, int pType) {
    __asm {
            push esi
            mov esi, ecx
            push edi
            push edx
            lea eax, [esi - 2]
            lea ecx, [esi + esi*2]
            lea edi, [eax + eax*2]
            shl eax, 4
            mov edx, edi
            add edx, eax
            lea eax, [edx + ecx*2]
            lea ecx, [eax + eax + 0x50]
            push ecx
            call BrMemAllocate
            lea ecx, [eax + 0x50]
            lea edx, [esi + esi*2]
            mov dword ptr [eax + 0x44], ecx
            add esp, 8
            lea ecx, [ecx + edx*4]
            mov dword ptr [eax + 0x48], ecx
            lea ecx, [ecx + edi*2]
            pop edi
            mov dword ptr [eax + 0x4c], ecx
            xor ecx, ecx
            mov dword ptr [eax + 0x38], ecx
            mov dword ptr [eax + 0x3c], ecx
            mov dword ptr [eax + 0x40], ecx
            mov dword ptr [eax], 1
            pop esi
            ret
            nop
            nop
    }
}
