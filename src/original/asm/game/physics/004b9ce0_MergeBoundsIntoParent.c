/* Original assembly of MergeBoundsIntoParent. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b9ce0
void C2_NAKED C2_HOOK_FASTCALL MergeBoundsIntoParent(tPhysics_object* pObject, br_bounds3* pBox) {
    __asm {
    L004b9ce0:
            sub esp, 0x1c
            push ebx
            push ebp
            mov ebx, ecx
            push esi
            push edi
            mov dword ptr [esp + 0x10], edx
            lea edi, [ebx + 0x24]
            lea esi, [ebx + 0xf4]
            lea eax, [ebx + 0x8c]
            mov edx, edi
            push eax
            mov ecx, esi
            call GetNewBoundingBox
            mov ecx, dword ptr [ebx]
            mov edx, edi
            add ecx, 0x2c
            push ecx
            lea ecx, [esp + 0x18]
            call GetNewBoundingBox
            lea edx, [esp + 0x20]
            lea ecx, [ebx + 0x100]
            mov edi, 3
    L004b9d26:
            fld dword ptr [ecx - 0xc]
            fcomp dword ptr [edx - 0xc]
            fnstsw ax
            test ah, 0x41
            jne L004b9d39
            mov eax, dword ptr [edx - 0xc]
            mov dword ptr [ecx - 0xc], eax
    L004b9d39:
            fld dword ptr [ecx]
            fcomp dword ptr [edx]
            fnstsw ax
            test ah, 1
            je L004b9d48
            mov eax, dword ptr [edx]
            mov dword ptr [ecx], eax
    L004b9d48:
            fld dword ptr [ecx - 0xc]
            fsub qword ptr [gDOUBLE_0058a788]
            add edx, 4
            add ecx, 4
            dec edi
            fstp dword ptr [ecx - 0x10]
            fld dword ptr [ecx - 4]
            fsub qword ptr [gDOUBLE_0058a790]
            fstp dword ptr [ecx - 4]
            jne L004b9d26
            lea ebp, [ebx + 0x10c]
            mov ecx, 6
            mov edi, ebp
            rep movsd
            mov esi, dword ptr [ebx + 0x224]
            test esi, esi
            je L004b9d95
    L004b9d82:
            mov edx, ebp
            mov ecx, esi
            call L004b9ce0
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004b9d82
    L004b9d95:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L004b9dde
            mov edx, ebp
            lea ecx, [eax + 0xc]
            mov esi, edx
            mov edi, 3
            sub esi, eax
    L004b9dab:
            fld dword ptr [edx]
            fcomp dword ptr [ecx - 0xc]
            fnstsw ax
            test ah, 1
            je L004b9dbc
            mov eax, dword ptr [edx]
            mov dword ptr [ecx - 0xc], eax
    L004b9dbc:
            fld dword ptr [esi + ecx]
            fcomp dword ptr [ecx]
            fnstsw ax
            test ah, 0x41
            jne L004b9dcd
            mov eax, dword ptr [esi + ecx]
            mov dword ptr [ecx], eax
    L004b9dcd:
            add edx, 4
            add ecx, 4
            dec edi
            jne L004b9dab
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret
    L004b9dde:
            fld dword ptr [ebx + 0x118]
            fsub dword ptr [ebx + 0xb0]
            fld dword ptr [gFLOAT_00692dd0]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            je L004b9e01
            fstp dword ptr [gFLOAT_00692dd0]
            jmp L004b9e03
    L004b9e01:
            fstp st(0)
    L004b9e03:
            fld dword ptr [ebp]
            fsub dword ptr [ebx + 0xb0]
            fld dword ptr [gFLOAT_00692dd4]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            jne L004b9e29
            fstp dword ptr [gFLOAT_00692dd4]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret
    L004b9e29:
            pop edi
            pop esi
            pop ebp
            pop ebx
            fstp st(0)
            add esp, 0x1c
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
            nop
            nop
            nop
            nop
    }
}
