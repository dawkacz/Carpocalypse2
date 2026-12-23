/* Original assembly of PHILGetObjectProperty. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b6530
float C2_NAKED C2_HOOK_FASTCALL PHILGetObjectProperty(tPhysics_object *pCollision_info, int pParam) {
    __asm {
            push ecx
            mov eax, dword ptr [gPHIL_enabled]
            test eax, eax
            jne L004b6604
            mov al, byte ptr [ecx + 0x239]
            cmp al, 2
            mov eax, dword ptr [ecx + 0x240]
            test eax, eax
            je L004b6604
            test edx, edx
            jl L004b65fc
            cmp edx, 9
            jge L004b65fc
            cmp edx, 8
            ja L004b6604
            jmp dword ptr [edx*4 + 0x4b660c]
            fld dword ptr [eax + 0x10]
            pop ecx
            ret
            mov al, byte ptr [eax + 4]
            and eax, 1
            mov dword ptr [esp], eax
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
            fld dword ptr [eax + 0xc]
            pop ecx
            ret
            mov ecx, dword ptr [ecx + 0x19c]
            shr ecx, 6
            and ecx, 1
            mov dword ptr [esp], ecx
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
            mov edx, dword ptr [ecx + 0x19c]
            shr edx, 3
            and edx, 1
            mov dword ptr [esp], edx
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
            mov eax, dword ptr [ecx + 0x19c]
            shr eax, 4
            and eax, 1
            mov dword ptr [esp], eax
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
            mov cl, byte ptr [eax + 4]
            shr cl, 2
            and ecx, 1
            mov dword ptr [esp], ecx
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
            mov dl, byte ptr [eax + 4]
            shr dl, 3
            and edx, 1
            mov dword ptr [esp], edx
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
            fld dword ptr [eax + 0x14]
            pop ecx
            ret
    L004b65fc:
            fld dword ptr [gMatchFloat_0058a704]
            pop ecx
            ret
    L004b6604:
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0xa7
        _emit 0x58
        _emit 0x00
            pop ecx
            ret
            _emit 0x75
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0x7a
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0x8a
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0x8f
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0xa5
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0xbb
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0xd1
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0xe4
            _emit 0x65
            _emit 0x4b
            _emit 0x00
            _emit 0xf7
            _emit 0x65
            _emit 0x4b
            _emit 0x00
    }
}
