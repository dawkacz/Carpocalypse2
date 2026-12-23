/* Original assembly of AllocateShapeWireframePolyhedron. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c5d30
C2_NAKED tCollision_shape_polyhedron* C2_HOOK_FASTCALL AllocateShapeWireframePolyhedron(int pCount_points, int pType) {
    __asm {
            push esi
            mov esi, ecx
            push edx
            lea eax, [esi + esi*2]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax + 0x70]
            push ecx
            call BrMemAllocate
            lea ecx, [eax + 0x50]
            lea edx, [esi + esi*2]
            mov dword ptr [eax + 0x44], ecx
            add esp, 8
            lea ecx, [ecx + edx*4]
            mov dword ptr [eax + 0x38], esi
            mov dword ptr [eax + 0x48], ecx
            lea ecx, [ecx + esi*2]
            pop esi
            mov dword ptr [eax + 0x4c], ecx
            xor ecx, ecx
            mov dword ptr [eax + 0x3c], ecx
            mov dword ptr [eax + 0x40], ecx
            mov dword ptr [eax], 3
            ret
            nop
    }
}
