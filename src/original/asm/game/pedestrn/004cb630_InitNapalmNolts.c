/* Original assembly of InitNapalmNolts. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cb630
void C2_NAKED C2_HOOK_FASTCALL InitNapalmNolts(void) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            xor ebp, ebp
            mov edi, offset gBurning_ped_materials
            xor esi, esi
            mov ebx, 0x3f000000
    L004cb642:
            push 2
            push 4
            push ebp
            call BrModelAllocate
            mov dword ptr [esi + gBurning_ped_models], eax
            mov eax, dword ptr [eax + 0xc]
            add esp, 0xc
            mov word ptr [eax], bp
            mov ecx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [ecx + 0xc]
            mov ecx, 2
            mov word ptr [edx + 2], cx
            mov eax, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [eax + 0xc]
            mov eax, 1
            mov word ptr [edx + 4], ax
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 0xc]
            mov dword ptr [edx + 8], ebp
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 6], ax
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x28], bp
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x2c], cx
            mov ecx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [edx + 0x30], ebp
            mov ecx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [ecx + 0xc]
            mov ecx, 0xbf000000
            mov word ptr [edx + 0x2e], ax
            mov eax, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx], ecx
            mov eax, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 8], ebp
            mov eax, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0xc], ebp
            mov eax, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [eax + 8]
            mov eax, 0x3f800000
            mov dword ptr [edx + 0x10], eax
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x28], ecx
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ebx
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], ebp
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x34], ebp
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x38], ebp
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], ebx
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ebx
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x58], ebp
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x5c], eax
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x60], ebp
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x78], ebx
            mov edx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x7c], ecx
            mov ecx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x80], ebp
            mov ecx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov ecx, dword ptr [esi + gBurning_ped_models]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x88], eax
            mov eax, dword ptr [esi + gBurning_ped_models]
            push eax
            call BrModelAdd
            add esp, 4
            push offset gMatchString_0065e63c
            call BrMaterialAllocate
            mov dword ptr [edi], eax
            mov edx, dword ptr [eax + 0x20]
            and edx, 0xfffffffe
            add esp, 4
            mov dword ptr [eax + 0x20], edx
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 0x20]
            or ch, 8
            mov dword ptr [eax + 0x20], ecx
            mov ecx, dword ptr [esi + gBurning_ped_map_names]
            push ecx
            call BrMapFind
            mov edx, dword ptr [edi]
            add esp, 4
            mov dword ptr [edx + 0x40], eax
            mov eax, dword ptr [edi]
            cmp dword ptr [eax + 0x40], ebp
            jne L004cb83d
            mov ecx, dword ptr [esi + gBurning_ped_map_names]
            push ecx
            push 0xa8
            call FatalError
            add esp, 8
    L004cb83d:
            push ebp
            mov edx, 1
            mov ecx, edi
            call GlorifyMaterial
            mov edx, dword ptr [edi]
            push edx
            call BrMaterialAdd
            add edi, 4
            add esp, 4
            add esi, 4
            cmp edi, offset gMatchData_0069fda4
            jl L004cb642
            mov ebx, offset gNapalm_bolts+0x4
    L004cb86c:
            mov dword ptr [ebx - 4], ebp
            mov esi, ebx
            xor edi, edi
    L004cb873:
            push ebp
            push 1
            call BrActorAllocate
            mov ecx, dword ptr [edi + gBurning_ped_materials]
            mov dword ptr [esi], eax
            mov dword ptr [eax + 0x1c], ecx
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edi + gBurning_ped_models]
            add esp, 8
            mov dword ptr [edx + 0x18], eax
            mov ecx, dword ptr [esi]
            mov byte ptr [ecx + 0x20], 1
            mov edx, dword ptr [esi]
            mov eax, dword ptr [gNon_track_actor]
            push edx
            push eax
            call BrActorAdd
            add edi, 4
            add esp, 8
            add esi, 4
            cmp edi, 0x1c
            jl L004cb873
            add ebx, 0x6c
            cmp ebx, offset gPed_slick_material
            jl L004cb86c
            pop edi
            pop esi
            pop ebp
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
    }
}
