/* Original assembly of DronePhysicsWarning. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00452430
void C2_NAKED C2_HOOK_FASTCALL DronePhysicsWarning(tPhysics_object* pObject) {
    __asm {
            sub esp, 0x18
            push esi
            push edi
            mov edi, ecx
            push offset gMatchString_005953c0
            mov eax, dword ptr [edi]
            mov esi, dword ptr [edi + 0x23c]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [edi + 0xb0]
            fstp dword ptr [esp + 0xc]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [edi + 0xb4]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [edi + 0xb8]
            fstp dword ptr [esp + 0x14]
            call DoNotDprintf
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [gFrame]
            add esp, 4
            push eax
            push ecx
            push offset gMatchFloat_00595394
            call DoNotDprintf
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            add esp, 0xc
            sub esp, 8
            faddp st(1), st(0)
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fsqrt
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_00595380
            call DoNotDprintf
            mov edx, dword ptr [esi + 0x40]
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [esi + 0x38]
            add esp, 0xc
            push edx
            push eax
            push ecx
            push offset gMatchData_00595354
            call DoNotDprintf
            mov edx, dword ptr [edi]
            mov eax, dword ptr [esi + 0xec]
            add esp, 0x10
            cmp edx, eax
            jne L004524e7
            push offset gMatchFloat_00595324
            jmp L004524ec
    L004524e7:
            push offset gMatchFloat_005952f4
    L004524ec:
            call DoNotDprintf
            mov edi, dword ptr [edi]
            add esp, 4
            sub esp, 8
            mov eax, dword ptr [gFrame]
            fld dword ptr [edi + 0x50]
            fsub dword ptr [esi + 0x24]
            sub esp, 8
            sub esp, 8
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [edi + 0x54]
            fsub dword ptr [esi + 0x28]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [edi + 0x58]
            fsub dword ptr [esi + 0x2c]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fstp qword ptr [esp + 0x10]
            fld dword ptr [esp + 0x24]
            fstp qword ptr [esp + 8]
            fld dword ptr [esp + 0x20]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_005952d8
            push eax
            push 0x594870
            call DoNotDprintf
            fld dword ptr [esp + 0x40]
            add esp, 0x24
            mov ecx, dword ptr [gFrame]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esp + 0x20]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esp + 0x24]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_005952c4
            push ecx
            push 0x594870
            call DoNotDprintf
            fld dword ptr [esi + 0x20]
            add esp, 0x24
            mov edx, dword ptr [gFrame]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 0x1c]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 0x18]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_005952ac
            push edx
            push 0x594870
            call DoNotDprintf
            add esp, 0x24
            pop edi
            pop esi
            add esp, 0x18
            ret
            nop
            nop
            nop
    }
}
