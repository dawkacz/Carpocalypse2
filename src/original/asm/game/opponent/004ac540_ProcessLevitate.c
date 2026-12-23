/* Original assembly of ProcessLevitate. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ac540
void C2_NAKED C2_HOOK_FASTCALL ProcessLevitate(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    __asm {
            sub esp, 8
            mov eax, edx
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            mov esi, ecx
            sub eax, edi
            je L004ac82e
            dec eax
            jne L004ac87c
            mov ebx, dword ptr [esi + 0x18c]
            test bl, 1
            je L004ac72c
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edx + 8]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcomp dword ptr [gMatchFloat_0058a528]
            fnstsw ax
            test ah, 1
            je L004ac5f1
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 1
            jne L004ac605
    L004ac5f1:
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ebp, dword ptr [esi + 0x188]
            sub eax, ebp
            cmp eax, 0xfa0
            jbe L004ac65a
    L004ac605:
            and ebx, 0xfffffffe
            mov dword ptr [esi + 0x18c], ebx
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0x188], ecx
            mov eax, dword ptr [edx + 0x10]
            mov ecx, dword ptr [eax + 0x54]
            mov dword ptr [esi + 0x184], ecx
            mov eax, dword ptr [edx + 0x1cc]
            cmp eax, edi
            je L004ac72c
            mov ecx, 0xaa
            call GetMiscString
            mov edx, 0xfa
            mov ecx, 4
            push eax
            push -4
            push 0x1388
            call NewTextHeadupSlot
            jmp L004ac72c
    L004ac65a:
            fld dword ptr [ecx + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            fld qword ptr [gMatchDouble_0058a530]
            fxch st(1)
            fstp dword ptr [edx + 0x12c0]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [edx + 0x12b8], edi
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [gFrame_period_for_this_munging]
            mov ebp, dword ptr [eax + 8]
            mov dword ptr [esp + 0x10], ecx
            fld dword ptr [ebp + 0x74]
            fild qword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_0058a538]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            call _CIpow
            fst dword ptr [esp + 0x10]
            fdivp st(1), st(0)
            mov dword ptr [esp + 0x14], edi
            fstp dword ptr [ebp + 0x74]
            mov eax, dword ptr [gFrame_period_for_this_munging]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x10], eax
            fild qword ptr [esp + 0x10]
            fld qword ptr [gMatchDouble_0058a530]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a538]
            mov ebp, dword ptr [edx + 8]
            fld dword ptr [ebp + 0x78]
            fxch st(1)
            fxch st(1)
            fxch st(2)
            fxch st(1)
            call _CIpow
            fst dword ptr [esp + 0x10]
            fdivp st(1), st(0)
            mov dword ptr [esp + 0x14], edi
            fstp dword ptr [ebp + 0x78]
            mov edx, dword ptr [gFrame_period_for_this_munging]
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x10], edx
            fild qword ptr [esp + 0x10]
            fld qword ptr [gMatchDouble_0058a530]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a538]
            mov ebp, dword ptr [ecx + 8]
            fld dword ptr [ebp + 0x7c]
            fxch st(1)
            fxch st(1)
            fxch st(2)
            fxch st(1)
            call _CIpow
            fst dword ptr [esp + 0x10]
            fdivp st(1), st(0)
            fstp dword ptr [ebp + 0x7c]
    L004ac72c:
            test byte ptr [esi + 0x18c], 1
            jne L004ac87c
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [eax + 0x12b8], edi
            mov dword ptr [eax + 0x12c0], edi
            mov dword ptr [eax + 0x1254], edi
            mov dword ptr [eax + 0x135c], edi
            mov dword ptr [eax + 0x1340], edi
            mov dword ptr [ecx + 0x74], edi
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], edi
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x7c], edi
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x68], edi
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x6c], edi
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x70], edi
            mov eax, dword ptr [esi + 0xb0]
            test al, 8
            je L004ac7ad
            and al, 0xf7
            xor edx, edx
            mov dword ptr [esi + 0xb0], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x10]
            mov byte ptr [ecx + 0x20], 1
            mov ecx, esi
            call PipeSingleOppoRenderage
            mov dword ptr [gActive_car_list_rebuild_required], 1
    L004ac7ad:
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov eax, dword ptr [esi + 0x188]
            sub edx, eax
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x10], edx
            fild qword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_0058a538]
            fcom dword ptr [gOppo_pursuit_trail_distance]
            fnstsw ax
            test ah, 1
            je L004ac7e6
            fld st(0)
            fmulp st(1), st(0)
            fmul dword ptr [gMatchFloat_0058a540]
            jmp L004ac7f8
    L004ac7e6:
            fsub dword ptr [gOppo_pursuit_trail_distance]
            fmul qword ptr [gMatchDouble_0058a548]
            fsub qword ptr [gMatchDouble_0058a550]
    L004ac7f8:
            fcom dword ptr [gMatchFloat_0058a558]
            fld dword ptr [esi + 0x184]
            mov eax, dword ptr [esi + 8]
            fadd st(0), st(1)
            mov ecx, dword ptr [eax + 0x10]
            fnstsw ax
            fstp dword ptr [ecx + 0x54]
            test ah, 0x41
            fstp st(0)
            jne L004ac87c
            mov eax, dword ptr [esi + 0xb0]
            or al, 2
            mov dword ptr [esi + 0xb0], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004ac82e:
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065b108
            call DoNotDprintf_opponent
            mov eax, dword ptr [esi + 0x18c]
            add esp, 8
            or al, 1
            mov dword ptr [esi + 0x18c], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            fld dword ptr [ecx + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            fstp dword ptr [eax + 0x12c0]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x12b8], edi
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0x188], eax
    L004ac87c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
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
    }
}
