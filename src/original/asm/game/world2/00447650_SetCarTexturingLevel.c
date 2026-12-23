/* Original assembly of SetCarTexturingLevel. world2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00447650
    void C2_NAKED C2_HOOK_FASTCALL SetCarTexturingLevel(tCar_texturing_level pLevel) {
    __asm {
            push ecx
            mov eax, ecx
            push ebx
            mov ecx, dword ptr [gCar_texturing_level]
            push ebp
            push esi
            cmp ecx, eax
            push edi
            mov dword ptr [esp + 0x10], eax
            je L004479a8
            mov edx, dword ptr [gOur_car_storage_space+0x4]
            xor edi, edi
            cmp edx, edi
            mov ebx, 0xfffffffd
            mov ebp, 2
            je L0044779d
            sub eax, edi
            je L00447724
            dec eax
            je L004476fb
            dec eax
            jne L0044779d
            mov eax, dword ptr [gOur_car_storage_space+0x8]
            xor esi, esi
            cmp eax, edi
            jle L0044779d
    L004476a4:
            mov eax, dword ptr [gOur_car_storage_space+0x40]
            mov eax, dword ptr [eax + esi*4]
            cmp eax, edi
            je L004476ec
            mov ecx, dword ptr [gOur_car_storage_space+0x38]
            push 0x7fff
            mov edx, dword ptr [ecx + esi*4]
            mov dword ptr [edx + 0x40], eax
            mov eax, dword ptr [gOur_car_storage_space+0x40]
            mov dword ptr [eax + esi*4], edi
            mov ecx, dword ptr [gOur_car_storage_space+0x38]
            mov eax, dword ptr [ecx + esi*4]
            mov ecx, dword ptr [eax + 0x20]
            or ecx, ebp
            mov dword ptr [eax + 0x20], ecx
            mov edx, dword ptr [gOur_car_storage_space+0x38]
            mov eax, dword ptr [edx + esi*4]
            push eax
            call BrMaterialUpdate
            add esp, 8
    L004476ec:
            mov eax, dword ptr [gOur_car_storage_space+0x8]
            inc esi
            cmp esi, eax
            jl L004476a4
            jmp L0044779d
    L004476fb:
            mov eax, ecx
            sub eax, edi
            je L00447718
            sub eax, ebp
            jne L0044779d
            mov ecx, offset gOur_car_storage_space
            call HideStoredOpaqueTextures
            jmp L0044779d
    L00447718:
            mov ecx, offset gOur_car_storage_space
            call RevealStoredTransparentTextures
            jmp L0044779d
    L00447724:
            mov eax, dword ptr [gOur_car_storage_space+0x8]
            xor esi, esi
            cmp eax, edi
            jle L0044779d
    L0044772f:
            mov ecx, dword ptr [gOur_car_storage_space+0x38]
            mov edx, dword ptr [ecx + esi*4]
            mov edx, dword ptr [edx + 0x40]
            cmp edx, edi
            je L00447793
            mov ecx, offset gOur_car_storage_space
            call StorageContainsPixelmap
            test eax, eax
            je L00447793
            mov eax, dword ptr [gOur_car_storage_space+0x38]
            push 0x7fff
            mov ecx, dword ptr [eax + esi*4]
            mov eax, dword ptr [gOur_car_storage_space+0x40]
            mov edx, dword ptr [ecx + 0x40]
            mov dword ptr [eax + esi*4], edx
            mov ecx, dword ptr [gOur_car_storage_space+0x38]
            mov edx, dword ptr [ecx + esi*4]
            mov dword ptr [edx + 0x40], edi
            mov eax, dword ptr [gOur_car_storage_space+0x38]
            mov eax, dword ptr [eax + esi*4]
            mov ecx, dword ptr [eax + 0x20]
            and ecx, ebx
            mov dword ptr [eax + 0x20], ecx
            mov ecx, dword ptr [gOur_car_storage_space+0x38]
            mov edx, dword ptr [ecx + esi*4]
            push edx
            call BrMaterialUpdate
            add esp, 8
    L00447793:
            mov eax, dword ptr [gOur_car_storage_space+0x8]
            inc esi
            cmp esi, eax
            jl L0044772f
    L0044779d:
            cmp dword ptr [gTheir_cars_storage_space+0x4], edi
            je L004478ca
            mov eax, dword ptr [esp + 0x10]
            sub eax, edi
            je L00447851
            dec eax
            je L00447825
            dec eax
            jne L004478ca
            mov eax, dword ptr [gTheir_cars_storage_space+0x8]
            xor esi, esi
            cmp eax, edi
            jle L004478ca
    L004477ce:
            mov eax, dword ptr [gTheir_cars_storage_space+0x40]
            mov eax, dword ptr [eax + esi*4]
            cmp eax, edi
            je L00447816
            mov ecx, dword ptr [gTheir_cars_storage_space+0x38]
            push 0x7fff
            mov edx, dword ptr [ecx + esi*4]
            mov dword ptr [edx + 0x40], eax
            mov eax, dword ptr [gTheir_cars_storage_space+0x40]
            mov dword ptr [eax + esi*4], edi
            mov ecx, dword ptr [gTheir_cars_storage_space+0x38]
            mov eax, dword ptr [ecx + esi*4]
            mov ebx, dword ptr [eax + 0x20]
            or ebx, ebp
            mov dword ptr [eax + 0x20], ebx
            mov edx, dword ptr [gTheir_cars_storage_space+0x38]
            mov eax, dword ptr [edx + esi*4]
            push eax
            call BrMaterialUpdate
            add esp, 8
    L00447816:
            mov eax, dword ptr [gTheir_cars_storage_space+0x8]
            inc esi
            cmp esi, eax
            jl L004477ce
            jmp L004478ca
    L00447825:
            mov eax, dword ptr [gCar_texturing_level]
            sub eax, edi
            je L00447845
            sub eax, ebp
            jne L004478ca
            mov ecx, offset gTheir_cars_storage_space
            call HideStoredOpaqueTextures
            jmp L004478ca
    L00447845:
            mov ecx, offset gTheir_cars_storage_space
            call RevealStoredTransparentTextures
            jmp L004478ca
    L00447851:
            mov eax, dword ptr [gTheir_cars_storage_space+0x8]
            xor esi, esi
            cmp eax, edi
            jle L004478ca
    L0044785c:
            mov ecx, dword ptr [gTheir_cars_storage_space+0x38]
            mov edx, dword ptr [ecx + esi*4]
            mov edx, dword ptr [edx + 0x40]
            cmp edx, edi
            je L004478c0
            mov ecx, offset gTheir_cars_storage_space
            call StorageContainsPixelmap
            test eax, eax
            je L004478c0
            mov eax, dword ptr [gTheir_cars_storage_space+0x38]
            push 0x7fff
            mov ecx, dword ptr [eax + esi*4]
            mov eax, dword ptr [gTheir_cars_storage_space+0x40]
            mov edx, dword ptr [ecx + 0x40]
            mov dword ptr [eax + esi*4], edx
            mov ecx, dword ptr [gTheir_cars_storage_space+0x38]
            mov edx, dword ptr [ecx + esi*4]
            mov dword ptr [edx + 0x40], edi
            mov eax, dword ptr [gTheir_cars_storage_space+0x38]
            mov eax, dword ptr [eax + esi*4]
            mov ecx, dword ptr [eax + 0x20]
            and ecx, ebx
            mov dword ptr [eax + 0x20], ecx
            mov ecx, dword ptr [gTheir_cars_storage_space+0x38]
            mov edx, dword ptr [ecx + esi*4]
            push edx
            call BrMaterialUpdate
            add esp, 8
    L004478c0:
            mov eax, dword ptr [gTheir_cars_storage_space+0x8]
            inc esi
            cmp esi, eax
            jl L0044785c
    L004478ca:
            cmp dword ptr [gNet_cars_storage_space+0x4], edi
            je L004479a8
            mov eax, dword ptr [esp + 0x10]
            sub eax, edi
            je L0044799e
            dec eax
            je L0044795d
            dec eax
            jne L004479a8
            mov eax, dword ptr [gTheir_cars_storage_space+0x8]
            xor esi, esi
            cmp eax, edi
            jle L004479a8
    L004478fb:
            mov eax, dword ptr [gTheir_cars_storage_space+0x40]
            mov eax, dword ptr [eax + esi*4]
            cmp eax, edi
            je L00447943
            mov ecx, dword ptr [gTheir_cars_storage_space+0x38]
            push 0x7fff
            mov edx, dword ptr [ecx + esi*4]
            mov dword ptr [edx + 0x40], eax
            mov eax, dword ptr [gTheir_cars_storage_space+0x40]
            mov dword ptr [eax + esi*4], edi
            mov ecx, dword ptr [gTheir_cars_storage_space+0x38]
            mov eax, dword ptr [ecx + esi*4]
            mov ebx, dword ptr [eax + 0x20]
            or ebx, ebp
            mov dword ptr [eax + 0x20], ebx
            mov edx, dword ptr [gTheir_cars_storage_space+0x38]
            mov eax, dword ptr [edx + esi*4]
            push eax
            call BrMaterialUpdate
            add esp, 8
    L00447943:
            mov eax, dword ptr [gTheir_cars_storage_space+0x8]
            inc esi
            cmp esi, eax
            jl L004478fb
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [gCar_texturing_level], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L0044795d:
            mov eax, dword ptr [gCar_texturing_level]
            sub eax, edi
            je L00447984
            sub eax, ebp
            jne L004479a8
            mov ecx, offset gTheir_cars_storage_space
            call HideStoredOpaqueTextures
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [gCar_texturing_level], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00447984:
            mov ecx, offset gTheir_cars_storage_space
            call RevealStoredTransparentTextures
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [gCar_texturing_level], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L0044799e:
            mov ecx, offset gTheir_cars_storage_space
            call HideStoredTextures
    L004479a8:
            mov ecx, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [gCar_texturing_level], ecx
            pop ebx
            pop ecx
            ret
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
