/* Original assembly of ProcessTintedPoly. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d84a0
void C2_NAKED C2_HOOK_FASTCALL ProcessTintedPoly(int pIndex) {
    __asm {
            push ecx
            push esi
            push edi
            mov edi, ecx
            lea eax, [edi + edi*4]
            shl eax, 6
            add eax, edi
            lea esi, [eax + eax*4]
            shl esi, 4
            mov eax, dword ptr [esi + gTintedPolys+0x30]
            test eax, eax
            je L004d85c9
            mov eax, dword ptr [esi + gTintedPolys+0x38]
            add eax, -2
            cmp eax, 4
            ja L004d85c9
            jmp dword ptr [eax*4 + 0x4d8618]
            mov eax, dword ptr [gCar_to_view]
            mov ecx, dword ptr [eax + 8]
            mov eax, dword ptr [ecx + 0x258]
            test eax, eax
            je L004d84ff
            fld dword ptr [eax + 0x88]
            _emit 0xd8
        _emit 0x1d
        _emit 0xd0
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L004d850c
    L004d84ff:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004d85c9
    L004d850c:
            mov ecx, edi
            call UpdateTintedPolyByMaterial
            pop edi
            pop esi
            pop ecx
            ret
            mov ecx, edi
            call UpdatePulsePoly
            pop edi
            pop esi
            pop ecx
            ret
            mov ecx, 0x20
            call PDKeyDown
            test eax, eax
            jne L004d8540
            mov eax, dword ptr [gINT_006a0444]
            test eax, eax
            jle L004d8547
            cmp eax, 0xc8
            jg L004d8547
    L004d8540:
            mov ecx, edi
            call UpdateFirePoly
    L004d8547:
            mov ecx, 0x23
            call PDKeyDown
            test eax, eax
            jne L004d8565
            mov eax, dword ptr [gINT_006a0444]
            test eax, eax
            jle L004d85c9
            cmp eax, 0xc8
            jg L004d85c9
    L004d8565:
            mov ecx, edi
            mov dword ptr [gINT_006a0448], 1
            call UpdateFirePoly
            pop edi
            pop esi
            pop ecx
            ret
            mov eax, dword ptr [esi + gTintedPolys+0x34]
            test eax, eax
            je L004d85c9
            mov eax, dword ptr [esi + gTintedPolys+0x24]
            sub eax, 0
            je L004d85cd
            dec eax
            jne L004d8599
            mov ecx, edi
            call UpdatePulsePoly
    L004d8599:
            mov ecx, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 8]
            mov edi, dword ptr [esp + 8]
    L004d85a5:
            mov eax, dword ptr [esi + gTintedPolys+0x4]
            push 4
            shl ecx, 8
            or ecx, edx
            shl ecx, 8
            or ecx, edi
            mov dword ptr [eax + 8], ecx
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            push ecx
            call BrMaterialUpdate
            add esp, 8
    L004d85c9:
            pop edi
            pop esi
            pop ecx
            ret
    L004d85cd:
            call GetTotalTime
            mov ecx, dword ptr [esi + gTintedPolys+0x40]
            shr eax, cl
            and eax, 0x1ff
            cmp eax, 0xff
            jae L004d85ed
            and eax, 0xff
            jmp L004d85fc
    L004d85ed:
            mov edx, 0xfffffffe
            sub edx, eax
            and edx, 0xff
            mov eax, edx
    L004d85fc:
            mov ecx, dword ptr [esi + gTintedPolys+0x18]
            mov edx, dword ptr [esi + gTintedPolys+0x1c]
            mov edi, dword ptr [esi + gTintedPolys+0x20]
            and ecx, eax
            and edx, eax
            and edi, eax
            jmp L004d85a5
            mov edi, edi
            _emit 0xda
            _emit 0x84
            _emit 0x4d
            _emit 0x00
            _emit 0x17
            _emit 0x85
            _emit 0x4d
            _emit 0x00
            _emit 0x22
            _emit 0x85
            _emit 0x4d
            _emit 0x00
            _emit 0xc9
            _emit 0x85
            _emit 0x4d
            _emit 0x00
            _emit 0x7a
            _emit 0x85
            _emit 0x4d
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
