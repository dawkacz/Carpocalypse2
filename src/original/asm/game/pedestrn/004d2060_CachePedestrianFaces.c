/* Original assembly of CachePedestrianFaces. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d2060
void C2_NAKED C2_HOOK_FASTCALL CachePedestrianFaces(tPedestrian* pPed, br_vector3* pHit_pos, tU32 pCache_key) {
    __asm {
            sub esp, 0x78
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov dword ptr [esp + 0x10], edx
            mov al, byte ptr [ebp + 4]
            test al, al
            jg L004d20a1
            mov eax, dword ptr [gBOOL_00744804]
            test eax, eax
            jne L004d20a1
            push 6
            call GetTotalTime
            mov edx, 0x5e
            mov ecx, ebp
            push eax
            push 1
            push 0
            push -1
            call SetPedMove
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x78
            ret 4
    L004d20a1:
            mov ecx, dword ptr [ebp]
            call GetCharacterMatrixPtr
            mov edx, dword ptr [ebp]
            fld dword ptr [gPed_face_bounds_min_x]
            mov ecx, dword ptr [edx + 0x5c]
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [edx + 0x60]
            mov dword ptr [esp + 0x18], ecx
            mov ecx, dword ptr [edx + 0x64]
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [edx + 0x68]
            mov dword ptr [esp + 0x20], ecx
            mov ecx, dword ptr [edx + 0x6c]
            mov dword ptr [esp + 0x24], ecx
            mov esi, dword ptr [edx + 0x70]
            mov dword ptr [esp + 0x28], esi
            mov esi, dword ptr [edx + 0x74]
            mov dword ptr [esp + 0x2c], esi
            mov esi, dword ptr [edx + 0x78]
            fld dword ptr [gPed_face_bounds_min_z]
            mov dword ptr [esp + 0x30], esi
            mov esi, dword ptr [edx + 0x7c]
            fld dword ptr [gPed_face_bounds_max_x]
            mov dword ptr [esp + 0x34], esi
            mov esi, dword ptr [eax + 0x24]
            fld dword ptr [gPed_face_bounds_max_z]
            fxch st(3)
            mov dword ptr [esp + 0x38], esi
            mov esi, dword ptr [eax + 0x28]
            mov dword ptr [esp + 0x3c], esi
            mov eax, dword ptr [eax + 0x2c]
            fstp dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x40], eax
            lea eax, [esp + 0x14]
            mov dword ptr [esp + 0x44], eax
            mov eax, dword ptr [edx]
            lea ecx, [esp + 0x44]
            fld dword ptr [eax + 0x50]
            fsubr qword ptr [gPed_face_bounds_vertical_margin]
            fxch st(2)
            fstp dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x4c]
            mov edx, dword ptr [edx]
            fld dword ptr [edx + 0x50]
            fsub qword ptr [gPed_face_bounds_vertical_margin]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            fstp dword ptr [esp + 0x58]
            call FillInBounds
            fld dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x80]
            fld dword ptr [esp + 0x84]
            fxch st(5)
            fstp dword ptr [esp + 0x48]
            fxch st(3)
            fstp dword ptr [esp + 0x4c]
            mov eax, dword ptr [gPed_cache_sizes_2+0xc]
            mov edx, dword ptr [gPed_face_cache]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            inc eax
            push offset gWorld_callbacks
            fstp dword ptr [esp + 0x58]
            push eax
            lea ecx, [esp + 0x4c]
            fstp dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x4c], 0x65e568
            fstp dword ptr [esp + 0x64]
            call FindFacesInBox
            mov ecx, dword ptr [gPed_cache_sizes_2+0xc]
            cmp eax, ecx
            jle L004d21d4
            mov eax, dword ptr [gPed_face_cache_flags]
            or al, 2
            mov dword ptr [gPed_face_cache_flags], eax
            mov eax, ecx
    L004d21d4:
            xor esi, esi
            mov ecx, offset gPed_cache_sizes_2
    L004d21db:
            cmp eax, dword ptr [ecx]
            jle L004d21eb
            add ecx, 4
            inc esi
            cmp ecx, offset gPed_cache_sizes_1
            jl L004d21db
    L004d21eb:
            mov ecx, dword ptr [ebp + 0xc]
            mov edx, dword ptr [ecx + 0xb0]
            test edx, edx
            je L004d220c
            lea ecx, [esi*4]
            xor ebx, ebx
            mov bl, byte ptr [edx + 5]
            cmp ebx, dword ptr [ecx + gPed_cache_sizes_2]
            je L004d2245
    L004d220c:
            xor edi, edi
            cmp edx, edi
            je L004d2215
            mov dword ptr [edx + 0x14], edi
    L004d2215:
            lea ecx, [esi*4]
            mov edx, dword ptr [ecx + gPed_face_caches]
            mov esi, dword ptr [edx + 0x14]
            cmp esi, edi
            je L004d2245
            mov esi, dword ptr [esi + 0xc]
            mov dword ptr [esi + 0xb0], edi
            mov esi, dword ptr [edx + 8]
            cmp esi, dword ptr [esp + 0x8c]
            jne L004d2245
            or dword ptr [gPed_face_cache_flags], 1
    L004d2245:
            mov esi, dword ptr [ecx + gPed_face_caches]
            cmp edx, esi
            jne L004d225a
            mov esi, dword ptr [esi + 0xc]
            mov dword ptr [ecx + gPed_face_caches], esi
            jmp L004d2296
    L004d225a:
            mov esi, dword ptr [edx + 0xc]
            mov edi, dword ptr [edx + 0x10]
            mov dword ptr [esi + 0x10], edi
            mov esi, dword ptr [edx + 0x10]
            mov edi, dword ptr [edx + 0xc]
            mov dword ptr [esi + 0xc], edi
            mov esi, dword ptr [ecx + gPed_face_caches]
            mov esi, dword ptr [esi + 0x10]
            mov dword ptr [edx + 0x10], esi
            mov esi, dword ptr [ecx + gPed_face_caches]
            mov dword ptr [edx + 0xc], esi
            mov esi, dword ptr [ecx + gPed_face_caches]
            mov esi, dword ptr [esi + 0x10]
            mov dword ptr [esi + 0xc], edx
            mov ecx, dword ptr [ecx + gPed_face_caches]
            mov dword ptr [ecx + 0x10], edx
    L004d2296:
            mov esi, dword ptr [gPed_face_cache]
            mov edi, dword ptr [edx]
            lea ecx, [eax + eax*4]
            shl ecx, 4
            mov ebx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [esp + 0x8c]
            lea edi, [edx + 0x18]
            mov dword ptr [edx + 8], ecx
            mov ecx, 6
            lea esi, [esp + 0x70]
            mov dword ptr [edx + 0x14], ebp
            mov byte ptr [edx + 4], al
            rep movsd
            mov eax, dword ptr [ebp + 0xc]
            mov dword ptr [eax + 0xb0], edx
            mov eax, dword ptr [ebp + 0xc]
            test eax, eax
            je L004d2316
            mov ecx, dword ptr [ebp]
            mov esi, dword ptr [eax + 0xb0]
            call GetCharacterMatrixPtr
            mov ecx, dword ptr [esp + 0x10]
            xor edx, edx
            push ecx
            mov ecx, dword ptr [ebp]
            mov edi, eax
            call GetClearanceFromCharacterInstance
            xor edx, edx
            mov dl, byte ptr [esi + 4]
            push ecx
            lea ecx, [edi + 0x24]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            mov edx, dword ptr [esi]
            call CastRayDownThruFaces
            mov dword ptr [esi + 0x30], eax
    L004d2316:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x78
            ret 4
    }
}
