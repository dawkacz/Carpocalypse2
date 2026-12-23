/* Original assembly of ReadNonCarCuboidActivation. shrapnel.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004efce0
void C2_NAKED C2_HOOK_FASTCALL ReadNonCarCuboidActivation(FILE* pF, tNon_car_cuboid_activations* pNon_car_cuboid_activations) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov ebx, edx
            mov esi, ecx
            call GetAnInt
            xor ebp, ebp
            mov dword ptr [ebx], eax
            cmp eax, ebp
            je L004efdef
            shl eax, 6
            push 0x9e
            push eax
            call BrMemAllocate
            mov dword ptr [ebx + 4], eax
            mov eax, dword ptr [ebx]
            add esp, 8
            cmp eax, ebp
            mov dword ptr [esp + 0xc], ebp
            jle L004efdef
            push edi
    L004efd1e:
            lea eax, [esp + 0x18]
            lea edx, [esp + 0x14]
            push eax
            mov ecx, esi
            call GetPairOfInts
            mov edx, dword ptr [ebx + 4]
            mov eax, dword ptr [esp + 0x14]
            push 2
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov word ptr [edx + ebp], cx
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [ebx + 4]
            mov edx, offset gPosition_type_names
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [ecx + ebp + 2], ax
            mov ecx, esi
            call GetALineAndInterpretCommand
            mov edx, dword ptr [ebx + 4]
            mov ecx, esi
            mov dword ptr [edx + ebp + 4], eax
            call GetAnInt
            mov ecx, dword ptr [ebx + 4]
            mov byte ptr [ecx + ebp + 8], al
            mov edx, dword ptr [ebx + 4]
            mov ecx, esi
            lea edx, [edx + ebp + 0xc]
            call LoadMinMax
            mov eax, dword ptr [ebx + 4]
            lea edi, [eax + ebp + 0x24]
            mov edx, edi
            lea ecx, [edi + 4]
            push ecx
            mov ecx, esi
            call GetPairOfFloats
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [edi + 8]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [edi + 0xc]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [edi + 0x10]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [edi + 0x14]
            mov ecx, esi
            call GetAScalar
            _emit 0xd8
        _emit 0x0d
        _emit 0x48
        _emit 0xaf
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0x40
            inc eax
            mov dword ptr [esp + 0x10], eax
            fstp dword ptr [edi + 0x18]
            cmp eax, dword ptr [ebx]
            jl L004efd1e
            pop edi
    L004efdef:
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
    }
}
