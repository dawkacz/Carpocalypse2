/* Original assembly of FreeAllTintedPolyActor. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d7d10
void C2_NAKED C2_HOOK_FASTCALL FreeAllTintedPolyActor(void) {
    __asm {
            push esi
            push edi
            mov esi, offset gTintedPolys
            xor edi, edi
    L004d7d19:
            cmp dword ptr [esi + 0x30], edi
            je L004d7d66
            mov eax, dword ptr [esi + 4]
            cmp eax, edi
            je L004d7d2e
            push eax
            call BrMaterialFree
            add esp, 4
    L004d7d2e:
            mov eax, dword ptr [esi + 8]
            cmp eax, edi
            je L004d7d3e
            push eax
            call BrModelFree
            add esp, 4
    L004d7d3e:
            mov eax, dword ptr [esi]
            cmp eax, edi
            je L004d7d5a
            push eax
            call BrActorRemove
            mov eax, dword ptr [esi]
            add esp, 4
            push eax
            call BrActorFree
            add esp, 4
            mov dword ptr [esi], edi
    L004d7d5a:
            mov dword ptr [esi + 0x38], edi
            mov dword ptr [esi + 0x2c], edi
            mov dword ptr [esi + 0x34], edi
            mov dword ptr [esi + 0x30], edi
    L004d7d66:
            add esi, 0x6450
            cmp esi, offset gEthereal_pedestrians
            jl L004d7d19
            pop edi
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
