/* Original assembly of PHILAddObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b5d40
int C2_NAKED C2_HOOK_FASTCALL PHILAddObject(tPhysics_object* pObject) {
    __asm {
            mov eax, dword ptr [gPHIL_enabled]
            xor edx, edx
            push esi
            push edi
            test eax, eax
            mov esi, ecx
            je L004b5d54
            xor eax, eax
            pop edi
            pop esi
            ret
    L004b5d54:
            mov eax, dword ptr [gPHIL_munging_objects]
            test eax, eax
            je L004b5daa
            mov eax, dword ptr [gPHIL_object_added]
            test eax, eax
            jne L004b5daa
            mov eax, dword ptr [gPHIL_count_queued_objects]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 2
            lea ecx, [eax + gPhil_queued_objects]
            mov dword ptr [ecx], esi
            mov dword ptr [eax + gPhil_queued_objects+0x8], 1
            mov byte ptr [eax + gPhil_queued_objects+0x60], 0
            mov dword ptr [esi + 0x240], ecx
            mov byte ptr [esi + 0x239], 2
            mov eax, dword ptr [gPHIL_count_queued_objects]
            inc eax
            mov dword ptr [gPHIL_count_queued_objects], eax
            xor eax, eax
            pop edi
            pop esi
            ret
    L004b5daa:
            mov eax, offset gPhil_queued_objects+0x68
    L004b5daf:
            mov ecx, dword ptr [eax]
            test ecx, ecx
            jne L004b5dbd
            test edx, edx
            jne L004b5dc5
            mov edx, eax
            jmp L004b5dc5
    L004b5dbd:
            cmp esi, ecx
            je L004b5e8f
    L004b5dc5:
            add eax, 0x18
            cmp eax, offset gPHIL_original_activate_passive
            jl L004b5daf
            test edx, edx
            je L004b5e87
            mov ecx, 6
            xor eax, eax
            mov edi, edx
            rep stosd
            mov eax, 1
            mov dword ptr [edx], esi
            mov dword ptr [edx + 8], eax
            mov edi, dword ptr [esi + 0x19c]
            or edi, 0x20
            mov dword ptr [esi + 0x240], edx
            mov dword ptr [esi + 0x19c], edi
            mov byte ptr [esi + 0x239], al
            mov edx, dword ptr [gPHIL_count_list_collision_infos]
            mov eax, dword ptr [gList_collision_infos]
            inc edx
            test eax, eax
            mov dword ptr [gPHIL_count_list_collision_infos], edx
            je L004b5e53
            mov eax, dword ptr [eax + 0x220]
            mov dword ptr [esi + 0x220], eax
            mov ecx, dword ptr [gList_collision_infos]
            mov dword ptr [ecx + 0x220], esi
            mov eax, dword ptr [esi + 0x220]
            mov edx, dword ptr [gList_collision_infos]
            test eax, eax
            mov dword ptr [esi + 0x22c], edx
            je L004b5e6d
            mov dword ptr [eax + 0x22c], esi
            jmp L004b5e6d
    L004b5e53:
            mov dword ptr [gList_collision_infos], esi
            mov dword ptr [esi + 0x220], 0
            mov dword ptr [esi + 0x22c], 0
    L004b5e6d:
            mov eax, dword ptr [gCrush_deferred]
            test eax, eax
            je L004b5e82
            mov edx, offset gList_collision_infos
            mov ecx, esi
            call PrepareObject
    L004b5e82:
            xor eax, eax
            pop edi
            pop esi
            ret
    L004b5e87:
            mov eax, 1
            pop edi
            pop esi
            ret
    L004b5e8f:
            pop edi
            mov eax, 2
            pop esi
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
    }
}
