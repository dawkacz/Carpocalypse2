/* Original assembly of SetInitialPosition. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00414510
void C2_NAKED C2_HOOK_FASTCALL SetInitialPosition(tRace_info* pThe_race, int pCar_index, tU32 pGrid_index) {
    __asm {
            sub esp, 0x8c
            push ebx
            mov dword ptr [esp + 0x10], edx
            push ebp
            add edx, 0xcf
            push esi
            mov esi, ecx
            shl edx, 4
            push edi
            mov eax, dword ptr [edx + esi]
            mov dword ptr [esp + 0x20], eax
            mov ebp, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x24], ebp
            lea eax, [ebp + 0x2c]
            push eax
            call BrMatrix34Identity
            mov eax, dword ptr [gNet_mode]
            add esp, 4
            test eax, eax
            mov dword ptr [esp + 0x14], 1
            je L004146ac
            mov eax, dword ptr [gCurrent_net_game]
            mov ecx, dword ptr [eax + 0x5c]
            test ecx, ecx
            jne L004146ac
            mov eax, dword ptr [esi + 0x94]
            test eax, eax
            je L004146ac
            lea edx, [eax - 1]
            xor ecx, ecx
            call IRandomBetween
            mov edi, eax
            mov dword ptr [esp + 0x10], edi
    L00414586:
            call PossibleService
            mov ebx, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            test ebx, ebx
            jle L0041464c
            lea edx, [esi + 0xcf0]
    L004145a1:
            cmp ecx, dword ptr [esp + 0x1c]
            je L00414640
            mov eax, dword ptr [edx]
            mov eax, dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x54]
            fld st(1)
            fcomp dword ptr [gFloat_005895b0]
            fld dword ptr [eax + 0x58]
            fnstsw ax
            test ah, 0x41
            jne L004145e6
            fxch st(2)
            fsub dword ptr [gInitial_position]
            fxch st(1)
            fsub dword ptr [gInitial_position+0x4]
            fxch st(2)
            fsub dword ptr [gInitial_position+0x8]
            fxch st(1)
            fxch st(2)
            fxch st(1)
    L004145e6:
            mov eax, edi
            lea ebp, [edi + 0xa]
            shl eax, 4
            add eax, esi
            fxch st(2)
            fsub dword ptr [eax + 0x9c]
            fxch st(1)
            shl ebp, 4
            fsub dword ptr [ebp + esi]
            fxch st(2)
            fsub dword ptr [eax + 0xa4]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            mov ebp, dword ptr [esp + 0x24]
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gMatchFloat_005895b4]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L0041464c
    L00414640:
            inc ecx
            add edx, 0x10
            cmp ecx, ebx
            jl L004145a1
    L0041464c:
            cmp ecx, ebx
            je L00414668
            mov eax, dword ptr [esi + 0x94]
            inc edi
            cmp edi, eax
            jne L0041465d
            xor edi, edi
    L0041465d:
            cmp edi, dword ptr [esp + 0x10]
            je L004146ac
            jmp L00414586
    L00414668:
            mov ecx, edi
            add edi, 0xa
            shl ecx, 4
            shl edi, 4
            mov edx, dword ptr [ecx + esi + 0x9c]
            lea eax, [ecx + esi]
            mov dword ptr [ebp + 0x50], edx
            mov ecx, dword ptr [edi + esi]
            mov dword ptr [ebp + 0x54], ecx
            mov edx, dword ptr [eax + 0xa4]
            mov dword ptr [ebp + 0x58], edx
            fld dword ptr [eax + 0xa8]
            fmul qword ptr [gMatchDouble_005895b8]
            call _ftol
            mov ebx, eax
            mov dword ptr [esp + 0x14], 0
            jmp L004146b0
    L004146ac:
            mov ebx, dword ptr [esp + 0x10]
    L004146b0:
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [esp + 0xa0]
            test eax, eax
            jne L0041470a
            test edi, edi
            jge L0041470a
            mov ecx, edi
            mov eax, esi
            shl ecx, 4
            sub eax, ecx
            mov ecx, 9
            sub ecx, edi
            mov edx, dword ptr [eax + 0x8c]
            shl ecx, 4
            mov dword ptr [ebp + 0x50], edx
            mov edx, dword ptr [ecx + esi]
            mov dword ptr [ebp + 0x54], edx
            mov ecx, dword ptr [eax + 0x94]
            mov dword ptr [ebp + 0x58], ecx
            fld dword ptr [eax + 0x98]
            fmul qword ptr [gMatchDouble_005895b8]
            call _ftol
            mov ebx, eax
            mov dword ptr [esp + 0x14], 0
    L0041470a:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L004147b6
            fld dword ptr [esi + 0xed0]
            fmul qword ptr [gMatchDouble_005895b8]
            call _ftol
            mov ebx, eax
            lea edx, [esp + 0x6c]
            push ebx
            push edx
            call BrMatrix34RotateY
            mov eax, edi
            add esp, 8
            cdq
            xor eax, edx
            lea ecx, [esp + 0x3c]
            sub eax, edx
            mov dword ptr [esp + 0x40], 0
            and eax, 1
            xor eax, edx
            sub eax, edx
            mov dword ptr [esp + 0x10], eax
            mov eax, edi
            fild dword ptr [esp + 0x10]
            cdq
            fld st(0)
            fchs
            fstp dword ptr [esp + 0x3c]
            sub eax, edx
            lea edi, [ebp + 0x50]
            fmul dword ptr [gFloat_005895c4]
            sar eax, 1
            mov dword ptr [esp + 0x10], eax
            lea eax, [esp + 0x6c]
            fild dword ptr [esp + 0x10]
            push eax
            push ecx
            push edi
            fmul dword ptr [gMatchFloat_005895c8]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x50]
            call BrMatrix34ApplyV
            fld dword ptr [esi + 0xec4]
            _emit 0xd8
        _emit 0x07
            add esp, 0xc
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esi + 0xec8]
            fadd dword ptr [ebp + 0x54]
            fstp dword ptr [ebp + 0x54]
            fld dword ptr [esi + 0xecc]
            fadd dword ptr [ebp + 0x58]
            fstp dword ptr [ebp + 0x58]
    L004147b6:
            mov edx, dword ptr [gTrack_actor]
            test edx, edx
            je L00414826
            lea eax, [esp + 0x50]
            lea ecx, [esp + 0x54]
            push eax
            push ecx
            lea eax, [esp + 0x54]
            lea ecx, [esp + 0x50]
            push eax
            push ecx
            lea eax, [esp + 0x28]
            lea ecx, [esp + 0x38]
            push eax
            push ecx
            push 0x41200000
            lea ecx, [ebp + 0x50]
            call FindBestY
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gMatchFloat_005895cc]
            fnstsw ax
            test ah, 0x40
            jne L00414805
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [ebp + 0x54], edx
            jmp L00414826
    L00414805:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFloat_005895d0]
            fnstsw ax
            test ah, 0x40
            jne L0041481f
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [ebp + 0x54], eax
            jmp L00414826
    L0041481f:
            mov dword ptr [ebp + 0x54], 0
    L00414826:
            lea edi, [ebp + 0x2c]
            push ebx
            push edi
            call BrMatrix34PreRotateY
            mov eax, dword ptr [gNet_mode]
            add esp, 8
            test eax, eax
            je L0041488f
            push edi
            lea edx, [esp + 0x30]
            lea ecx, [esp + 0x5c]
            call CompressMatrix34
            lea edx, [esp + 0x58]
            mov ecx, dword ptr [esp + 0x2c]
            push ecx
            mov ecx, edi
            call ExpandMatrix34
            mov eax, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x20]
            shl eax, 4
            mov edx, dword ptr [edi + 0x10]
            mov esi, dword ptr [eax + esi + 0xce8]
            add edx, 0x2c
            push edx
            lea eax, [esi + esi*2]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, esi
            lea ecx, [eax*4 + gNet_players+0x98]
            push ecx
            call BrMatrix34Copy
            add esp, 8
            jmp L00414893
    L0041488f:
            mov edi, dword ptr [esp + 0x20]
    L00414893:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004148ba
            mov eax, dword ptr [edi + 4]
            test eax, eax
            je L004148ba
            fld dword ptr [ebp + 0x50]
            fcomp dword ptr [gFloat_005895b0]
            fnstsw ax
            test ah, 1
            je L004148ba
            mov ecx, edi
            call DisableCar
    L004148ba:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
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
    }
}
