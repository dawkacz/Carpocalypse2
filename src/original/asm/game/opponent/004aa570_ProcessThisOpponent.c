/* Original assembly of ProcessThisOpponent. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004aa570
void C2_NAKED C2_HOOK_FASTCALL ProcessThisOpponent(tOpponent_spec* pOpponent_spec) {
    __asm {
            mov eax, dword ptr [gMap_view]
            sub esp, 0x1c
            cmp eax, 2
            push ebp
            push esi
            push edi
            mov esi, ecx
            jne L004aa58f
            mov eax, dword ptr [gShow_opponents]
            test eax, eax
            jne L004aa79d
    L004aa58f:
            mov eax, dword ptr [esi + 0x68]
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            add eax, 0xbb8
            cmp ecx, eax
            jbe L004aa79d
            test byte ptr [esi + 0xb0], 0x20
            jne L004aa831
            mov eax, dword ptr [esi + 8]
            xor ecx, ecx
            mov cx, word ptr [eax + 0x80]
            and cl, 0
            cmp ecx, 0x300
            je L004aa77e
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065a86c
            call DoNotDprintf_opponent
            mov edx, dword ptr [esi + 0xb0]
            mov eax, dword ptr [esi + 4]
            add esp, 8
            or edx, 0x20
            cmp eax, 5
            mov dword ptr [esi + 0xb0], edx
            je L004aa649
            cmp eax, 6
            je L004aa649
            test eax, eax
            je L004aa649
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x1d4]
            test ecx, ecx
            jne L004aa649
            mov edx, dword ptr [eax + 8]
            mov eax, dword ptr [edx + 0x258]
            test eax, eax
            je L004aa62d
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 1
            jne L004aa649
    L004aa62d:
            mov eax, dword ptr [esi + 0xf0]
            test ah, 1
            je L004aa649
            mov eax, dword ptr [esi + 0xbc]
            test eax, eax
            je L004aa649
            mov ecx, esi
            call TimeToStopStruggling
    L004aa649:
            mov eax, dword ptr [esi + 4]
            cmp eax, 1
            je L004aa669
            cmp eax, 2
            je L004aa669
            cmp eax, 3
            je L004aa669
            cmp eax, 4
            je L004aa669
            cmp eax, 9
            jne L004aa831
    L004aa669:
            mov ax, word ptr [esi + 0xe8]
            cmp ax, 0x3a98
            jl L004aa680
            cmp ax, 0x4e20
            jl L004aa831
    L004aa680:
            movsx edi, ax
            sub edi, 0x4e20
            js L004aa831
            mov eax, dword ptr [esi + 0x7c]
            dec eax
            cmp edi, eax
            jge L004aa831
            lea ecx, [esp + 0xc]
            lea edx, [esp + 0x10]
            push ecx
            mov ecx, dword ptr [esi + 8]
            push edx
            lea eax, [esp + 0x24]
            mov edx, dword ptr [ecx + 0x10]
            push eax
            add edx, 0x50
            xor ecx, ecx
            call FindNearestGeneralSection
            movsx edx, word ptr [esi + 0xe8]
            mov ecx, esi
            mov ebp, eax
            call GetOpponentsRealSection
            movsx edx, bp
            cmp edx, eax
            je L004aa831
            mov ecx, dword ptr [esi + 0x7c]
            cmp edi, ecx
            jge L004aa70b
            lea eax, [esi + edi*4 + 0x80]
    L004aa6e3:
            cmp word ptr [eax], bp
            je L004aa6f0
            inc edi
            add eax, 4
            cmp edi, ecx
            jl L004aa6e3
    L004aa6f0:
            cmp edi, ecx
            jge L004aa70b
            mov edx, edi
            mov ecx, esi
            call ShiftOpponentsProjectedRoute
            mov word ptr [esi + 0xe8], 0x4e20
            jmp L004aa831
    L004aa70b:
            mov eax, dword ptr [esi + 8]
            mov word ptr [esi + 0xe8], 0x4e20
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            mov dword ptr [esi + 0x7c], 1
            mov word ptr [esi + 0x80], bp
            mov eax, dword ptr [eax + 0x10]
            fsub dword ptr [eax + 0x50]
            fxch st(1)
            fsub dword ptr [eax + 0x58]
            fld dword ptr [eax + 0x44]
            fld dword ptr [eax + 0x4c]
            fld dword ptr [esp + 0x14]
            fsub dword ptr [eax + 0x54]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x48]
            faddp st(1), st(0)
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            jne L004aa771
            mov eax, 1
            mov byte ptr [esi + 0x82], al
            jmp L004aa831
    L004aa771:
            xor eax, eax
            mov byte ptr [esi + 0x82], al
            jmp L004aa831
    L004aa77e:
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065a840
            call DoNotDprintf_opponent
            add esp, 8
            mov ecx, esi
            call TurnOpponentPhysicsOff
            jmp L004aa82c
    L004aa79d:
            test byte ptr [esi + 0xb0], 0x20
            je L004aa831
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065a814
            call DoNotDprintf_opponent
            mov ebp, dword ptr [esi + 0xb0]
            mov eax, dword ptr [esi + 8]
            and ebp, 0xffffffdf
            xor edx, edx
            mov dword ptr [esi + 0xb0], ebp
            mov dx, word ptr [eax + 0x80]
            and dl, 0
            add esp, 8
            cmp edx, 0x300
            jne L004aa831
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065a7e8
            call DoNotDprintf_opponent
            mov eax, dword ptr [esi + 8]
            add esp, 8
            mov edx, 1
            mov ecx, dword ptr [eax + 0x10]
            mov byte ptr [ecx + 0x20], 0
            mov ecx, esi
            call PipeSingleOppoRenderage
            mov eax, dword ptr [esi + 0xb0]
            test al, 8
            jne L004aa82c
            or al, 8
            mov dword ptr [esi + 0xb0], eax
            mov dword ptr [gActive_car_list_rebuild_required], 1
    L004aa82c:
            call RebuildActiveCarList
    L004aa831:
            mov ecx, esi
            call PossiblyRepairOpponent
            test byte ptr [esi + 0xb0], 1
            jne L004aa852
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov eax, dword ptr [esi + 0x74]
            cmp edx, eax
            ja L004aa852
            xor edx, edx
            jmp L004aa857
    L004aa852:
            mov edx, 1
    L004aa857:
            mov ecx, esi
            call ChooseNewObjective
            mov ecx, dword ptr [esi + 0xb0]
            and ecx, 0xfffffffe
            mov dword ptr [esi + 0xb0], ecx
            mov eax, dword ptr [gCountdown]
            test eax, eax
            jne L004aa87f
            mov eax, dword ptr [gRace_finished]
            test eax, eax
            je L004aa894
    L004aa87f:
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            fld dword ptr [ecx + 4]
            fmul dword ptr [DAT_0058a4ec]
            fstp dword ptr [eax + 0x12c0]
    L004aa894:
            test byte ptr [esi + 0xb0], 2
            jne L004aa8c8
            mov eax, dword ptr [gStop_opponents_moving]
            test eax, eax
            jne L004aa8c8
            mov eax, dword ptr [gRace_finished]
            test eax, eax
            jne L004aa8c8
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov eax, dword ptr [esi + 0x5c]
            cmp edx, eax
            jbe L004aa8c8
            mov edx, 1
            mov ecx, esi
            call ProcessCurrentObjective
    L004aa8c8:
            test byte ptr [esi + 0xb0], 0x20
            je L004aa8f5
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x10]
            mov edx, dword ptr [ecx + 0x50]
            mov dword ptr [eax + 0x4c], edx
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x10]
            mov edx, dword ptr [ecx + 0x54]
            mov dword ptr [eax + 0x50], edx
            mov esi, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [esi + 0x54], ecx
    L004aa8f5:
            pop edi
            pop esi
            pop ebp
            add esp, 0x1c
            ret
            nop
            nop
            nop
            nop
    }
}
