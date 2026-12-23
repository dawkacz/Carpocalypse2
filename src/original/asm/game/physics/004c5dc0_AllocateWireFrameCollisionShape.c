/* Original assembly of AllocateWireFrameCollisionShape. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c5dc0
C2_NAKED tCollision_shape_wireframe* C2_HOOK_FASTCALL AllocateWireFrameCollisionShape(int pCount_points, int pCount_lines, br_uint_8 pType) {
    __asm {
            mov eax, dword ptr [esp + 4]
            push esi
            mov esi, ecx
            push edi
            push eax
            mov edi, edx
            lea eax, [esi + 6]
            lea ecx, [eax + eax*2]
            lea edx, [edi + ecx*2]
            shl edx, 1
            push edx
            call BrMemAllocate
            lea ecx, [eax + 0x48]
            lea edx, [esi + esi*2]
            add esp, 8
            mov dword ptr [eax + 0x40], ecx
            lea ecx, [ecx + edx*4]
            mov dword ptr [eax + 0x3c], edi
            mov dword ptr [eax + 0x44], ecx
            mov dword ptr [eax + 0x38], esi
            pop edi
            mov dword ptr [eax], 2
            pop esi
            ret 4
            nop
    }
}
