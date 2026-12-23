/* Original assembly of CollideShitMine. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ddc20
void C2_NAKED C2_HOOK_FASTCALL CollideShitMine(tPhysics_object* pObject1, tPhysics_object* pObject2, float pCollision_speed) {
    __asm {
            push ebp
            mov ebp, dword ptr [gNet_mode]
            mov eax, ecx
            push esi
            xor esi, esi
            xor ecx, ecx
            cmp ebp, 3
            push edi
            je L004dddd2
            test eax, eax
            je L004ddc58
            cmp byte ptr [eax + 0x238], 0x40
            jne L004ddc58
            mov esi, dword ptr [eax + 0x23c]
            mov ecx, edx
            test byte ptr [esi], 0x20
            jne L004dddd2
            jmp L004ddc76
    L004ddc58:
            test edx, edx
            je L004ddc76
            cmp byte ptr [edx + 0x238], 0x40
            jne L004ddc76
            mov esi, dword ptr [edx + 0x23c]
            mov ecx, eax
            test byte ptr [esi], 0x20
            jne L004dddd2
    L004ddc76:
            test esi, esi
            je L004ddd65
            test ecx, ecx
            je L004ddd65
            mov edi, dword ptr [ecx + 0x23c]
            test edi, edi
            je L004ddc9d
            cmp byte ptr [ecx + 0x238], 1
            jne L004ddc9d
            mov edx, edi
            jmp L004ddc9f
    L004ddc9d:
            xor edx, edx
    L004ddc9f:
            test edx, edx
            je L004ddcc9
            mov eax, dword ptr [edx + 0xc]
            test eax, eax
            je L004ddcc9
            cmp eax, 4
            je L004ddcb9
            cmp eax, 2
            je L004ddcb9
            cmp eax, 3
            jne L004ddcc9
    L004ddcb9:
            test dword ptr [edx + 0x100], 0x10000
            jne L004ddd65
    L004ddcc9:
            mov al, byte ptr [ecx + 0x238]
            cmp al, 0x40
            jne L004ddcdf
            mov eax, dword ptr [edi]
            or al, 0x20
            mov dword ptr [edi], eax
            pop edi
            pop esi
            pop ebp
            ret 4
    L004ddcdf:
            test edi, edi
            je L004ddd52
            cmp al, 1
            jne L004ddd52
            mov eax, dword ptr [edi + 0xc]
            test eax, eax
            je L004ddcf8
            cmp eax, 2
            je L004ddd52
            cmp eax, 3
            je L004ddd52
    L004ddcf8:
            cmp eax, 5
            jle L004ddd52
            fld dword ptr [edi + 0x4c8]
            fcomp qword ptr [gDOUBLE_0058ac18]
            fnstsw ax
            test ah, 0x41
            je L004ddd86
            test ebp, ebp
            je L004ddd30
            mov ecx, edi
            call NetPlayerFromCar
            test eax, eax
            je L004ddd30
            mov ecx, edi
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x80]
            test ecx, ecx
            jne L004ddd86
    L004ddd30:
            fld dword ptr [edi + 0x18d0]
            mov eax, dword ptr [esi]
            mov dword ptr [esi + 0x28], edi
            fmul qword ptr [gDOUBLE_0058ac48]
            or al, 0x80
            mov dword ptr [esi], eax
            or al, 0x20
            fstp dword ptr [esi + 0x2c]
            mov dword ptr [esi], eax
            pop edi
            pop esi
            pop ebp
            ret 4
    L004ddd52:
            xor edx, edx
            call FUN_004d9d00
            mov eax, dword ptr [esi]
            or al, 0x20
            mov dword ptr [esi], eax
            pop edi
            pop esi
            pop ebp
            ret 4
    L004ddd65:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esi + 0x1c]
            fnstsw ax
            test ah, 0x41
            jne L004ddd92
            fld dword ptr [gPinball_factor]
            fcomp dword ptr [gFLOAT_0058ac0c]
            fnstsw ax
            test ah, 0x40
            je L004ddd92
    L004ddd86:
            mov eax, dword ptr [esi]
            or al, 0x20
            mov dword ptr [esi], eax
            pop edi
            pop esi
            pop ebp
            ret 4
    L004ddd92:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058ac88]
            fnstsw ax
            test ah, 0x41
            jne L004dddd2
            mov eax, dword ptr [esi + 8]
            push 0x10000
            push 0x10000
            push 0xff
            mov ecx, dword ptr [eax]
            push 1
            add ecx, 0x50
            push offset gZero_v__car
            push ecx
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x151b
            call DRS3StartSound3D
    L004dddd2:
            pop edi
            pop esi
            pop ebp
            ret 4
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
