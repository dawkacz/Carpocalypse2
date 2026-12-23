/* Original assembly of CBPassiveCollision. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cdc00
undefined4 C2_NAKED C2_HOOK_FASTCALL CBPassiveCollision(tPed_character_instance* pCharacter, tPhysics_object* pObject, tPhysics_object* pCollision_info) {
    __asm {
            sub esp, 0x18
            push esi
            push edi
            mov dword ptr [esp + 0xc], edx
            mov esi, ecx
            call GetTotalTime
            mov edi, dword ptr [esi + 0xe4]
            mov dword ptr [esp + 8], eax
            xor eax, eax
            mov cl, byte ptr [edi + 4]
            test cl, cl
            setg al
            mov dword ptr [esp + 0x10], eax
            mov al, byte ptr [edi + 8]
            test al, 0x40
            jne L004cdc39
            xor eax, eax
            pop edi
            pop esi
            add esp, 0x18
            ret 4
    L004cdc39:
            mov eax, dword ptr [edi + 0xc]
            inc word ptr [edi + 6]
            test eax, eax
            push ebp
            je L004cdc49
            mov byte ptr [eax + 0x19], 0
    L004cdc49:
            mov eax, dword ptr [edi + 0xc]
            mov ebp, dword ptr [esp + 0x28]
            mov edx, ebp
            mov ecx, edi
            mov dword ptr [eax + 0x6c], 0
            call PedProcessContact
            mov ecx, dword ptr [esi]
            fld dword ptr [esi + 0xd8]
            fld dword ptr [ecx + 0x4c]
            fld dword ptr [esi + 0xdc]
            fld dword ptr [esi + 0xe0]
            fxch st(2)
            fchs
            fxch st(3)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            test ebp, ebp
            fstp dword ptr [esp + 0x20]
            je L004cdcc9
            fld dword ptr [ebp + 0x68]
            fld dword ptr [ebp + 0x6c]
            fld dword ptr [ebp + 0x70]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 4]
            fxch st(2)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fxch st(3)
            faddp st(4), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x20]
            jmp L004cdcd1
    L004cdcc9:
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
    L004cdcd1:
            fld st(2)
            fld st(2)
            fxch st(1)
            fmulp st(4), st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(4), st(0)
            test ebp, ebp
            faddp st(3), st(0)
            fstp st(0)
            fstp st(0)
            je L004cdd1a
            mov eax, dword ptr [ebp + 0x23c]
            test eax, eax
            je L004cdd1a
            cmp byte ptr [ebp + 0x238], 0x20
            jne L004cdd1a
            fld dword ptr [ebp + 4]
            fcomp dword ptr [gMass_mutant_tail_ball]
            fnstsw ax
            test ah, 0x40
            je L004cdd1a
            fmul dword ptr [gPed_mutant_tail_impact_multiplier]
    L004cdd1a:
            mov eax, dword ptr [gExploding_pedestrians]
            test eax, eax
            je L004cdd35
            mov eax, dword ptr [gPed_severing_damage]
            lea edx, [eax + eax*4]
            mov dword ptr [esp + 0x28], edx
            fild dword ptr [esp + 0x28]
            jmp L004cdd43
    L004cdd35:
            fld st(0)
            fdiv dword ptr [gPed_max_survivable_impact]
            fmul dword ptr [gMatchFloat_0058aa64]
    L004cdd43:
            fstp dword ptr [esp + 0x28]
            fcomp qword ptr [gMatchDouble_0058aa68]
            fnstsw ax
            test ah, 1
            mov eax, 0x5b
            jne L004cdd5e
            mov eax, 0x5c
    L004cdd5e:
            fld dword ptr [esp + 0x28]
            push ebp
            push eax
            push 0x5a
            call _ftol
            mov edx, eax
            mov ecx, edi
            call SetPedFall
            mov al, byte ptr [edi + 4]
            fld dword ptr [esp + 0x28]
            test al, al
            jg L004cddbb
            fcomp dword ptr [gMatchFloat_0058aa70]
            push ebp
            push 0
            mov edx, 2
            fnstsw ax
            test ah, 0x41
            je L004cdd99
            mov edx, 1
    L004cdd99:
            mov ecx, edi
            call MakePedNoise
            mov edx, 0x5e
            mov ecx, edi
            mov eax, dword ptr [esp + 0xc]
            push 6
            push eax
            push 0
            push 0
            push -1
            call SetPedMove
            jmp L004cdddb
    L004cddbb:
            fcomp dword ptr [gMatchFloat_0058aa74]
            push ebp
            push 0
            fnstsw ax
            test ah, 0x41
            jne L004cddd2
            mov edx, 1
            jmp L004cddd4
    L004cddd2:
            xor edx, edx
    L004cddd4:
            mov ecx, edi
            call MakePedNoise
    L004cdddb:
            mov ecx, dword ptr [esp + 0x10]
            cmp byte ptr [ecx + 0x238], 5
            jne L004cddfb
            mov eax, 0x40000
            mov dword ptr [ecx + 0x1a0], eax
            mov dword ptr [ecx + 0x1a4], eax
            jmp L004cde0f
    L004cddfb:
            mov dword ptr [ecx + 0x1a0], 0x20000
            mov dword ptr [ecx + 0x1a4], 0x40000
    L004cde0f:
            mov al, byte ptr [esi + 5]
            lea edx, [esi + 0x8c]
            mov cl, byte ptr [esi + 4]
            push edx
            lea edx, [esi + 0xcc]
            push edx
            lea edx, [esi + 0xc0]
            push edx
            push eax
            push eax
            push ecx
            push ecx
            mov ecx, dword ptr [esi + 0xe4]
            push 5
            push 1
            push -1
            or dl, 0xff
            call PipeSinglePedStatus
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L004cde95
            test ebp, ebp
            je L004cde67
            mov eax, dword ptr [ebp + 0x23c]
            test eax, eax
            je L004cde67
            cmp byte ptr [ebp + 0x238], 1
            jne L004cde67
            cmp dword ptr [eax + 0xc], 8
            je L004cde8b
    L004cde67:
            cmp byte ptr [ebp + 0x238], 0x20
            jne L004cde95
            cmp dword ptr [gMutant_tail_state], 2
            je L004cde8b
            call GetTotalTime
            sub eax, dword ptr [gINT_00705b70]
            cmp eax, 0x1d4c
            jae L004cde95
    L004cde8b:
            mov edx, dword ptr [ebp]
            mov ecx, edi
            call PipeSinglePedIncident
    L004cde95:
            pop ebp
            pop edi
            mov eax, 1
            pop esi
            add esp, 0x18
            ret 4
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
