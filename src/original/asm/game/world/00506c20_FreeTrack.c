/* Original assembly of FreeTrack. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00506c20
void C2_NAKED C2_HOOK_FASTCALL FreeTrack(tTrack_spec* pTrack_spec) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov esi, ecx
            call DisposeSmashableEnvironment
            mov eax, dword ptr [gAdditional_actors]
            xor edi, edi
            cmp eax, edi
            je L00506c4d
            push eax
            call BrActorRemove
            mov eax, dword ptr [gAdditional_actors]
            add esp, 4
            push eax
            call BrActorFree
            add esp, 4
    L00506c4d:
            call PossibleService
            call DisposeTexturingMaterials
            call PossibleService
            mov ecx, dword ptr [esi + 0x14]
            mov edx, offset RemoveBounds
            push edi
            call DRActorEnumRecurse
            call PossibleService
            mov ecx, esi
            call DisposeColumns
            call PossibleService
            mov ecx, 0xfffffffe
            call DisposeFunkotronics
            call PossibleService
            mov ecx, offset gTrack_storage_space
            call ClearOutStorageSpace
            mov dword ptr [gProgram_state+0x1bf8], edi
            call PossibleService
            mov ecx, 0xfffffffe
            call DisposeGroovidelics
            call PossibleService
            call DisposeOpponentPaths
            call PossibleService
            call DisposeKevStuff
            call PossibleService
            mov ecx, dword ptr [esi + 0x14]
            push ecx
            call BrActorRemove
            mov edx, dword ptr [esi + 0x14]
            add esp, 4
            push edx
            call BrActorFree
            mov dword ptr [esi + 0x14], edi
            mov eax, dword ptr [gProgram_state+0x1bfc]
            add esp, 4
            cmp eax, edi
            mov dword ptr [gTrack_actor], edi
            je L00506cfa
            mov eax, dword ptr [gProgram_state+0x1c00]
            push eax
            call BrMemFree
            add esp, 4
    L00506cfa:
            cmp dword ptr [gProgram_state+0x1c18], edi
            je L00506d11
            mov ecx, dword ptr [gProgram_state+0x1c1c]
            push ecx
            call BrMemFree
            add esp, 4
    L00506d11:
            call PossibleService
            mov eax, dword ptr [gProgram_state+0x5ec8]
            mov ecx, 0x28
            add eax, 8
    L00506d23:
            mov edx, dword ptr [eax]
            add eax, 0x104
            dec ecx
            mov dword ptr [edx + 0x20], edi
            mov edx, dword ptr [eax - 0x104]
            mov dword ptr [edx + 0x188], edi
            mov edx, dword ptr [eax - 0x104]
            mov dword ptr [edx + 0x18c], edi
            jne L00506d23
            mov ecx, dword ptr [gProgram_state+0x5ecc]
            mov eax, dword ptr [gProgram_state+0x5ec8]
            xor ebx, ebx
            cmp ecx, edi
            jle L00506da7
            lea esi, [eax + 0x10]
            mov ebp, 4
    L00506d61:
            call PossibleService
            cmp dword ptr [esi - 4], ebp
            jne L00506d8a
            mov eax, dword ptr [esi]
            cmp eax, edi
            je L00506d8a
            cmp dword ptr [eax + 0xc], edi
            je L00506d7f
            push eax
            call BrActorRemove
            add esp, 4
    L00506d7f:
            mov eax, dword ptr [esi]
            push eax
            call BrActorFree
            add esp, 4
    L00506d8a:
            mov ecx, dword ptr [esi - 8]
            call DisposePhysicsObject
            mov eax, dword ptr [gProgram_state+0x5ecc]
            inc ebx
            add esi, 0x104
            cmp ebx, eax
            jl L00506d61
            mov eax, dword ptr [gProgram_state+0x5ec8]
    L00506da7:
            cmp eax, edi
            je L00506db4
            push eax
            call BrMemFree
            add esp, 4
    L00506db4:
            call FreeSmokeShadeTables
            cmp dword ptr [gTrack_flic_buffer], edi
            je L00506e17
            mov ecx, dword ptr [gProgram_state+0x1bdc]
            push ecx
            call BrMapRemove
            mov edx, dword ptr [gTrack_flic_buffer]
            add esp, 4
            push edx
            call BrMemFree
            add esp, 4
            mov ecx, offset gTrack_flic_descriptor
            call EndFlic
            mov eax, dword ptr [gProgram_state+0x1bdc]
            mov ecx, dword ptr [eax + 8]
            push ecx
            call BrMemFree
            mov edx, dword ptr [gProgram_state+0x1bdc]
            add esp, 4
            mov dword ptr [edx + 8], edi
            mov eax, dword ptr [gProgram_state+0x1bdc]
            push eax
            call BrPixelmapFree
            add esp, 4
            mov dword ptr [gTrack_flic_buffer], edi
    L00506e17:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            nop
            nop
            nop
            nop
    }
}
