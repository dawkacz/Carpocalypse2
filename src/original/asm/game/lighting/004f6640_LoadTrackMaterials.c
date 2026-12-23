/* Original assembly of LoadTrackMaterials. lighting.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6640
void C2_NAKED C2_HOOK_FASTCALL LoadTrackMaterials(tBrender_storage* pStorage, const char* pPath) {
    __asm {
            push ebx
            push esi
            mov eax, edx
            mov esi, ecx
            push edi
            mov edx, offset LoadIfItsAMaterial
            mov ecx, eax
            mov dword ptr [gMaterial_shading_for_callback], 1
            mov dword ptr [gStorage_for_callbacks], esi
            call PFForEveryFile
            mov dword ptr [gMaterial_shading_for_callback], 0xffffffff
            mov eax, dword ptr [esi + 8]
            xor ebx, ebx
            xor edi, edi
            cmp eax, ebx
            jle L004f6739
            push ebp
            mov ebp, 0x3f800000
    L004f6682:
            mov eax, dword ptr [esi + 0x38]
            mov ecx, dword ptr [eax + edi*4]
            mov eax, dword ptr [gNbPixelBits]
            cmp eax, 0x10
            jne L004f672c
            mov edx, dword ptr [ecx + 0x94]
            mov eax, 0x5ba0
            cmp edx, eax
            jne L004f66fb
            fld dword ptr [ecx + 0x10]
            fcomp qword ptr [gMatchDouble_0058afd0]
            mov dword ptr [ecx + 0x94], eax
            xor edx, edx
            fnstsw ax
            test ah, 0x41
            je L004f66c2
            mov edx, 1
    L004f66c2:
            mov eax, dword ptr [ecx + 0x20]
            mov dword ptr [ecx + 0x10], ebp
            test al, 4
            mov dword ptr [ecx + 0x14], ebp
            jne L004f66d4
            mov edx, 1
    L004f66d4:
            or al, 4
            test al, 1
            mov dword ptr [ecx + 0x20], eax
            jne L004f66e2
            mov edx, 1
    L004f66e2:
            or al, 1
            test al, 2
            mov dword ptr [ecx + 0x20], eax
            je L004f66f0
            mov edx, 1
    L004f66f0:
            and al, 0xfd
            cmp edx, ebx
            mov dword ptr [ecx + 0x20], eax
            je L004f672c
            jmp L004f6721
    L004f66fb:
            mov dword ptr [ecx + 0x94], ebx
            mov edx, dword ptr [gLighting_data+0xc]
            mov dword ptr [ecx + 0x10], edx
            mov edx, dword ptr [ecx + 0x20]
            mov eax, dword ptr [gLighting_data+0x10]
            and edx, 0xfffffffd
            or edx, 5
            mov dword ptr [ecx + 0x14], eax
            mov dword ptr [ecx + 0x18], ebx
            mov dword ptr [ecx + 0x20], edx
    L004f6721:
            push 6
            push ecx
            call BrMaterialUpdate
            add esp, 8
    L004f672c:
            mov eax, dword ptr [esi + 8]
            inc edi
            cmp edi, eax
            jl L004f6682
            pop ebp
    L004f6739:
            pop edi
            pop esi
            pop ebx
            ret
            nop
            nop
            nop
    }
}
