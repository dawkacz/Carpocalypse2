/* Original assembly of UpdateTintedPolys. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d8a20
void C2_NAKED C2_HOOK_FASTCALL UpdateTintedPolys(void) {
    __asm {
            push ecx
            push ebx
            xor ecx, ecx
            push ebp
            push esi
            mov dword ptr [esp + 0xc], ecx
            push edi
            mov edi, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x10]
            mov esi, offset gTintedPolys+0x38
    L004d8a3c:
            mov eax, dword ptr [esi - 8]
            test eax, eax
            je L004d8b78
            mov eax, dword ptr [esi]
            add eax, -2
            cmp eax, 4
            ja L004d8b78
            jmp dword ptr [eax*4 + 0x4d8b9c]
            mov eax, dword ptr [gCar_to_view]
            mov edx, dword ptr [eax + 8]
            mov eax, dword ptr [edx + 0x258]
            test eax, eax
            je L004d8a81
            fld dword ptr [eax + 0x88]
            _emit 0xd8
        _emit 0x1d
        _emit 0xd0
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L004d8a8e
    L004d8a81:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004d8b78
    L004d8a8e:
            call UpdateTintedPolyByMaterial
            jmp L004d8b78
            call UpdatePulsePoly
            jmp L004d8b78
            mov ecx, 0x20
            call PDKeyDown
            test eax, eax
            jne L004d8ac0
            mov eax, dword ptr [gINT_006a0444]
            test eax, eax
            jle L004d8ac9
            cmp eax, 0xc8
            jg L004d8ac9
    L004d8ac0:
            mov ecx, dword ptr [esp + 0x10]
            call UpdateFirePoly
    L004d8ac9:
            mov ecx, 0x23
            call PDKeyDown
            test eax, eax
            jne L004d8aef
            mov eax, dword ptr [gINT_006a0444]
            test eax, eax
            jle L004d8b78
            cmp eax, 0xc8
            jg L004d8b78
    L004d8aef:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [gINT_006a0448], 1
            call UpdateFirePoly
            jmp L004d8b78
            mov eax, dword ptr [esi - 4]
            test eax, eax
            je L004d8b78
            mov eax, dword ptr [esi - 0x14]
            sub eax, 0
            je L004d8b1d
            dec eax
            jne L004d8b58
            call UpdatePulsePoly
            jmp L004d8b58
    L004d8b1d:
            call GetTotalTime
            mov ecx, dword ptr [esi + 8]
            shr eax, cl
            and eax, 0x1ff
            cmp eax, 0xff
            jae L004d8b3a
            and eax, 0xff
            jmp L004d8b49
    L004d8b3a:
            mov ecx, 0xfffffffe
            sub ecx, eax
            and ecx, 0xff
            mov eax, ecx
    L004d8b49:
            mov edi, dword ptr [esi - 0x20]
            mov ebx, dword ptr [esi - 0x1c]
            mov ebp, dword ptr [esi - 0x18]
            and edi, eax
            and ebx, eax
            and ebp, eax
    L004d8b58:
            mov eax, dword ptr [esi - 0x34]
            mov edx, edi
            shl edx, 8
            or edx, ebx
            push 4
            shl edx, 8
            or edx, ebp
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [esi - 0x34]
            push ecx
            call BrMaterialUpdate
            add esp, 8
    L004d8b78:
            mov ecx, dword ptr [esp + 0x10]
            add esi, 0x6450
            inc ecx
            cmp esi, offset gPickup_respawn_min_time_ms
            mov dword ptr [esp + 0x10], ecx
            jl L004d8a3c
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
            lea ecx, [ecx]
            _emit 0x5c
            _emit 0x8a
            _emit 0x4d
            _emit 0x00
            _emit 0x98
            _emit 0x8a
            _emit 0x4d
            _emit 0x00
            _emit 0xa2
            _emit 0x8a
            _emit 0x4d
            _emit 0x00
            _emit 0x78
            _emit 0x8b
            _emit 0x4d
            _emit 0x00
            _emit 0x04
            _emit 0x8b
            _emit 0x4d
            _emit 0x00
    }
}
