/* Original assembly of BrMatrix34ToTransform. transfrm.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00531c20
void C2_NAKED C2_HOOK_CDECL BrMatrix34ToTransform(br_transform* xform, const br_matrix34* mat) {
    __asm {
            push esi
            mov esi, dword ptr [esp + 8]
            xor eax, eax
            push edi
            mov ax, word ptr [esi]
            cmp eax, 5
            ja L00531d4d
            jmp dword ptr [eax*4 + 0x531d50]
            lea edi, [esi + 4]
            mov esi, dword ptr [esp + 0x10]
            mov ecx, 0xc
            rep movsd
            pop edi
            pop esi
            ret
            lea eax, [esi + 4]
            mov esi, dword ptr [esp + 0x10]
            mov ecx, 0xc
            mov edi, eax
            push eax
            push eax
            rep movsd
            call BrMatrix34LPNormalise
            add esp, 8
            pop edi
            pop esi
            ret
            mov edi, dword ptr [esp + 0x10]
            lea eax, [esi + 4]
            push edi
            push eax
            call BrMatrix34ToQuat
            mov ecx, dword ptr [edi + 0x24]
            add esp, 8
            mov dword ptr [esi + 0x28], ecx
            mov edx, dword ptr [edi + 0x28]
            mov dword ptr [esi + 0x2c], edx
            mov eax, dword ptr [edi + 0x2c]
            mov dword ptr [esi + 0x30], eax
            pop edi
            pop esi
            ret
            mov edi, dword ptr [esp + 0x10]
            lea ecx, [esi + 4]
            push edi
            push ecx
            call BrMatrix34ToEuler
            mov edx, dword ptr [edi + 0x24]
            add esp, 8
            mov dword ptr [esi + 0x28], edx
            mov eax, dword ptr [edi + 0x28]
            mov dword ptr [esi + 0x2c], eax
            mov ecx, dword ptr [edi + 0x2c]
            mov dword ptr [esi + 0x30], ecx
            pop edi
            pop esi
            ret
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [eax + 0x24]
            mov dword ptr [esi + 0x28], edx
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [esi + 0x2c], ecx
            mov edx, dword ptr [eax + 0x2c]
            mov dword ptr [esi + 0x30], edx
            pop edi
            pop esi
            ret
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 0x18]
            mov dword ptr [esi + 4], eax
            mov edx, dword ptr [ecx + 0x1c]
            fld dword ptr [esi + 4]
            mov dword ptr [esi + 8], edx
            mov eax, dword ptr [ecx + 0x20]
            fchs
            fstp dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fchs
            fstp dword ptr [esi + 8]
            mov dword ptr [esi + 0xc], eax
            fld dword ptr [esi + 0xc]
            fchs
            fstp dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fcomp dword ptr [gMatchData_0058b894]
            fnstsw ax
            test ah, 0x40
            je L00531d3b
            fld dword ptr [esi + 0x14]
            fcomp dword ptr [gMatchData_0058b894]
            fnstsw ax
            test ah, 0x40
            je L00531d3b
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gMatchData_0058b894]
            fnstsw ax
            test ah, 0x40
            je L00531d3b
            xor eax, eax
            mov dword ptr [esi + 0x14], 0x3f800000
            mov dword ptr [esi + 0x10], eax
            mov dword ptr [esi + 0x18], eax
    L00531d3b:
            mov edx, dword ptr [ecx + 0x24]
            mov dword ptr [esi + 0x28], edx
            mov eax, dword ptr [ecx + 0x28]
            mov dword ptr [esi + 0x2c], eax
            mov ecx, dword ptr [ecx + 0x2c]
            mov dword ptr [esi + 0x30], ecx
    L00531d4d:
            pop edi
            pop esi
            ret
            _emit 0x3b
            _emit 0x1c
            _emit 0x53
            _emit 0x00
            _emit 0x4c
            _emit 0x1c
            _emit 0x53
            _emit 0x00
            _emit 0x69
            _emit 0x1c
            _emit 0x53
            _emit 0x00
            _emit 0x8f
            _emit 0x1c
            _emit 0x53
            _emit 0x00
            _emit 0xce
            _emit 0x1c
            _emit 0x53
            _emit 0x00
            _emit 0xb5
            _emit 0x1c
            _emit 0x53
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
