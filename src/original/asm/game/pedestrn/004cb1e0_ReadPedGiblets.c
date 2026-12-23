/* Original assembly of ReadPedGiblets. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cb1e0
void C2_NAKED C2_HOOK_FASTCALL ReadPedGiblets(FILE* pFile) {
    __asm {
            sub esp, 0x218
            mov eax, dword ptr [gPedsFolder]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            push eax
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x12c]
            call PathCat
            lea edx, [esp + 0x128]
            lea ecx, [esp + 0x128]
            push offset gMatchString_0065e634
            call PathCat
            lea edx, [esp + 0x128]
            mov ecx, offset gMisc_storage_space
            push 3
            call LoadAllStuffInDirectory
            mov ecx, esi
            call GetAnInt
            mov dword ptr [esp + 0x14], eax
            mov edx, offset gGiblet_initial_position
            fild dword ptr [esp + 0x14]
            mov ecx, esi
            fstp dword ptr [gGiblet_scrape_start]
            call ReadSmashableInitialPosition
            mov edx, offset gGiblet_initial_speed
            mov ecx, esi
            call ReadSmashableInitialSpeed
            mov edx, offset gGiblet_min_max_time
            mov ecx, esi
            call ReadMinMaxTimeInMilliseconds
            mov ecx, esi
            call GetAnInt
            lea ecx, [eax + eax*2]
            mov dword ptr [gGiblet_size_count], eax
            shl ecx, 3
            push 0xda
            push ecx
            call BrMemAllocate
            mov ecx, dword ptr [gGiblet_size_count]
            add esp, 8
            test ecx, ecx
            mov dword ptr [gGiblet_sizes], eax
            mov dword ptr [esp + 0x14], 0
            jle L004cb3ea
            lea ebp, [eax + 2]
    L004cb2a5:
            mov ecx, esi
            call GetAnInt
            mov ecx, esi
            mov byte ptr [ebp - 2], al
            call GetAScalar
            fstp dword ptr [ebp + 2]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [ebp + 6]
            mov ecx, esi
            call GetAnInt
            mov ecx, esi
            mov byte ptr [ebp - 1], al
            call GetAnInt
            xor ebx, ebx
            mov byte ptr [ebp], al
            test al, al
            jbe L004cb3d0
            lea edi, [ebp + 0xa]
    L004cb2e4:
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [esp + 0x10]
            mov ecx, esi
            call GetAnInt
            mov dword ptr [esp + 0x24], eax
            lea edx, [esp + 0x20]
            lea eax, [esp + 0x18]
            push edx
            push eax
            lea edx, [esp + 0x24]
            mov ecx, esi
            call GetThreeInts
            lea edx, [esp + 0x28]
            mov ecx, esi
            call GetAString
            lea ecx, [esp + 0x28]
            push ecx
            call BrModelFind
            add esp, 4
            mov dword ptr [edi], eax
            test eax, eax
            jne L004cb33f
            lea edx, [esp + 0x28]
            push edx
            push 0xa9
            call FatalError
            add esp, 8
    L004cb33f:
            mov eax, dword ptr [gGiblet_size_count]
            mov ecx, dword ptr [esp + 0x14]
            dec eax
            cmp ecx, eax
            jne L004cb361
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058a9c0]
            fmul dword ptr [gMatchFloat_0058a9c4]
            fstp dword ptr [esp + 0x10]
    L004cb361:
            mov ecx, dword ptr [esp + 0x10]
            push ecx
            mov ecx, dword ptr [edi]
            call ScaleModel
            mov edx, dword ptr [edi]
            push 0x7fff
            mov eax, dword ptr [edx + 0xc]
            mov dl, byte ptr [esp + 0x28]
            mov ecx, dword ptr [eax + 8]
            mov byte ptr [ecx + 0x3c], dl
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 0xc]
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edx + 0x3d], 1
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x1c]
            shl eax, 8
            or eax, ecx
            mov ecx, dword ptr [esp + 0x24]
            shl eax, 8
            or eax, ecx
            mov ecx, dword ptr [edi]
            mov edx, dword ptr [ecx + 0xc]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [edi]
            mov eax, dword ptr [edx + 0xc]
            mov ecx, dword ptr [eax + 8]
            push ecx
            call BrMaterialUpdate
            xor edx, edx
            add esp, 8
            mov dl, byte ptr [ebp]
            inc ebx
            add edi, 4
            cmp ebx, edx
            jl L004cb2e4
    L004cb3d0:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gGiblet_size_count]
            inc eax
            add ebp, 0x18
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L004cb2a5
    L004cb3ea:
            mov edx, offset gPed_explosion_small_blood_cloud
            mov ecx, esi
            call ReadExplosion
            mov edx, offset gPed_medium_blood_cloud
            mov ecx, esi
            call ReadExplosion
            mov edx, offset gPed_large_blood_cloud
            mov ecx, esi
            call ReadExplosion
            push offset gMatchString_00591224
            call BrMaterialAllocate
            add esp, 4
            mov dword ptr [gPed_slick_material], eax
            push eax
            call BrMaterialAdd
            mov eax, dword ptr [gPed_slick_material]
            add esp, 4
            mov ebp, dword ptr [eax + 0x20]
            or ebp, 1
            mov dword ptr [eax + 0x20], ebp
            mov eax, dword ptr [gPed_slick_material]
            mov ebx, dword ptr [eax + 0x20]
            or ebx, 0x20
            mov dword ptr [eax + 0x20], ebx
            mov eax, dword ptr [gPed_slick_material]
            mov edi, dword ptr [eax + 0x20]
            or edi, 4
            mov dword ptr [eax + 0x20], edi
            mov eax, dword ptr [gPed_slick_material]
            xor edi, edi
            mov dword ptr [eax + 0x10], 0x3f7d70a4
            mov ecx, dword ptr [gPed_slick_material]
            mov dword ptr [ecx + 0x14], edi
            mov edx, dword ptr [gPed_slick_material]
            mov dword ptr [edx + 0x18], edi
            mov eax, dword ptr [gPed_slick_material]
            mov dword ptr [eax + 0x1c], edi
            mov ecx, dword ptr [gPed_slick_material]
            mov byte ptr [ecx + 0x3c], 0
            mov edx, dword ptr [gPed_slick_material]
            mov byte ptr [edx + 0x3d], 0
            mov eax, dword ptr [gPed_slick_material]
            add eax, 0x24
            push eax
            call BrMatrix23Identity
            add esp, 4
            push 0x65a3ac
            call BrTableFind
            mov ecx, dword ptr [gPed_slick_material]
            add esp, 4
            push offset gMatchString_00591224
            mov dword ptr [ecx + 0x48], eax
            call BrMapFind
            mov edx, dword ptr [gPed_slick_material]
            add esp, 4
            mov ecx, offset gPed_slick_material
            mov dword ptr [edx + 0x40], eax
            push edi
            mov edx, 1
            call GlorifyMaterial
            mov eax, dword ptr [gPed_slick_material]
            push 0x7fff
            push eax
            call BrMaterialUpdate
            add esp, 8
            push offset gMatchString_00591218
            call BrMaterialFind
            add esp, 4
            mov edx, offset gPed_slick
            mov ecx, esi
            mov dword ptr [gPed_smear_material], eax
            call ReadSpillData
            mov ecx, esi
            call GetAnInt
            mov ecx, esi
            mov dword ptr [gPed_spurty_lumps_count], eax
            call GetAnInt
            mov ecx, esi
            mov dword ptr [gPed_spurting_period], eax
            call GetAnInt
            mov dword ptr [gPed_dismember_spurting_member_count], eax
            mov edx, offset gPed_spurt_initial_position
            mov ecx, esi
            call ReadSmashableInitialPosition
            mov edx, offset gPed_spurt_initial_speed
            mov ecx, esi
            call ReadSmashableInitialSpeed
            mov edx, offset gPed_spurt_min_max_time
            mov ecx, esi
            call ReadMinMaxTimeInMilliseconds
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [esp + 0x10]
            mov ecx, esi
            call GetAnInt
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x18]
            push ecx
            push edx
            lea edx, [esp + 0x24]
            mov ecx, esi
            mov ebx, eax
            call GetThreeInts
            lea edx, [esp + 0x28]
            mov ecx, esi
            call GetAString
            lea eax, [esp + 0x28]
            push eax
            call BrModelFind
            add esp, 4
            cmp eax, edi
            mov dword ptr [gPed_spurt_model], eax
            jne L004cb5b6
            lea ecx, [esp + 0x28]
            push ecx
            push 0xa9
            call FatalError
            mov eax, dword ptr [gPed_spurt_model]
            add esp, 8
    L004cb5b6:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, eax
            push edx
            call ScaleModel
            mov eax, dword ptr [gPed_spurt_model]
            push 0x7fff
            mov ecx, dword ptr [eax + 0xc]
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edx + 0x3c], bl
            mov eax, dword ptr [gPed_spurt_model]
            mov ecx, dword ptr [eax + 0xc]
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edx + 0x3d], 1
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [gPed_spurt_model]
            mov ebp, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x24]
            mov edx, dword ptr [ecx + 0xc]
            shl eax, 8
            mov ecx, dword ptr [edx + 8]
            or eax, ebp
            shl eax, 8
            or eax, edi
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [gPed_spurt_model]
            mov eax, dword ptr [edx + 0xc]
            mov ecx, dword ptr [eax + 8]
            push ecx
            call BrMaterialUpdate
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x218
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
