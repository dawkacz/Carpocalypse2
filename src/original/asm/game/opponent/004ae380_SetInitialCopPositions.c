/* Original assembly of SetInitialCopPositions. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ae380
void C2_NAKED C2_HOOK_FASTCALL SetInitialCopPositions(void) {
    __asm {
            mov eax, dword ptr [gProgram_state+0x1c24]
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            xor ebx, ebx
            cmp eax, edi
            mov dword ptr [gNumber_of_cops_before_faffage], eax
            mov dword ptr [gDefinite_no_cop_pursuit_speed], 0x418f07c8
            mov dword ptr [gCop_pursuit_speed_value_00691730], 0x4232c9ba
            mov dword ptr [gCop_pursuit_speed_percentage_multiplier], 0x406ea4d7
            jle L004ae558
            mov ebp, offset gProgram_state+0x1c34
            mov esi, offset gProgram_state+0x4eb4
    L004ae3c2:
            call PossibleService
            mov ecx, dword ptr [esi - 0x54]
            lea eax, [ebx + 0x300]
            mov edx, 0x384
            mov word ptr [ecx + 0x80], ax
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi - 0x5c], 0x62
            mov dword ptr [esi + 0x10], eax
            mov dword ptr [esi + 0x14], eax
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0xc], edi
            xor ecx, ecx
            mov dword ptr [esi], edi
            call IRandomBetween
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            lea edx, [eax + ecx + 0x1388]
            add ecx, 0x1f4
            mov dword ptr [esi + 4], edx
            mov dword ptr [esi - 0x10], ecx
            mov eax, dword ptr [esi + 0x54]
            mov edx, 1
            and eax, 0xfffff7c9
            or al, 8
            mov dword ptr [esi + 0x54], eax
            mov word ptr [esi + 0x1c], 0xffff
            mov dword ptr [esi + 0x20], edi
            mov ecx, dword ptr [esi + 0x54]
            or ecx, edx
            mov dword ptr [esi + 0x54], ecx
            mov ecx, dword ptr [gCurrent_race+0x98]
            mov dword ptr [esi - 0x58], edi
            mov eax, dword ptr [esi + 0x54]
            and ah, 0xf8
            mov dword ptr [esi + 0x54], eax
            fld dword ptr [ecx + 0x180]
            fild dword ptr [gProgram_state+0x20]
            fmul qword ptr [gCop_nastiness_skill_adjustment]
            fsubp st(1), st(0)
            fsub qword ptr [gCop_nastiness_bias]
            fmul qword ptr [gCop_nastiness_divisor]
            fmul dword ptr [gOpponent_nastyness_frigger]
            fstp dword ptr [esi - 0x3188]
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [esi - 0x40], eax
            mov ecx, dword ptr [ebp]
            mov dword ptr [esi - 0x3c], ecx
            mov eax, dword ptr [ebp + 4]
            mov dword ptr [esi - 0x38], eax
            mov ecx, dword ptr [ebp + 0x74]
            mov dword ptr [esi - 0x34], ecx
            mov eax, dword ptr [ebp + 0x78]
            mov dword ptr [esi - 0x30], eax
            mov ecx, dword ptr [ebp + 0x7c]
            mov dword ptr [esi - 0x2c], ecx
            mov ecx, dword ptr [gNum_viewable_cars]
            mov dword ptr [esi - 0x28], edi
            mov dword ptr [esi - 0x24], edi
            mov dword ptr [esi - 0x20], edi
            mov eax, dword ptr [esi - 0x54]
            mov dword ptr [ecx*4 + gViewable_car_list], eax
            inc ecx
            mov dword ptr [gNum_viewable_cars], ecx
            mov dword ptr [eax + 0x1560], edi
            mov eax, dword ptr [esi - 0x54]
            mov dword ptr [eax + 0x1564], edi
            mov ecx, dword ptr [esi - 0x54]
            mov dword ptr [ecx + 0x1544], edi
            mov eax, dword ptr [esi - 0x54]
            mov dword ptr [eax + 0x1548], edi
            mov ecx, dword ptr [esi - 0x54]
            mov dword ptr [ecx + 0x13f4], edi
            mov eax, dword ptr [esi - 0x54]
            mov ecx, dword ptr [eax + 0x153c]
            or ecx, edx
            mov dword ptr [eax + 0x153c], ecx
            mov eax, dword ptr [esi - 0x5c]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [gOpponents]
            shl edx, 6
            mov byte ptr [edx + eax + 0x1b8], 0xa
            mov ecx, dword ptr [esi - 0x54]
            mov dword ptr [ecx + 0x12b8], edi
            mov edx, dword ptr [esi - 0x54]
            mov dword ptr [edx + 0x12c0], edi
            mov eax, dword ptr [esi - 0x54]
            mov dword ptr [eax + 0x1254], edi
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            lea eax, [ecx + 0xfffffff]
            mov ecx, dword ptr [esi]
            cmp ecx, eax
            jbe L004ae53f
            mov eax, ecx
    L004ae53f:
            mov dword ptr [esi], eax
            mov eax, dword ptr [gProgram_state+0x1c24]
            inc ebx
            add ebp, 0xc
            add esi, 0x1a4
            cmp ebx, eax
            jl L004ae3c2
    L004ae558:
            xor ebp, ebp
            mov esi, offset gProgram_state+0x4e60
            mov ebx, offset gProgram_state+0x1c34
    L004ae564:
            cmp ebp, dword ptr [gNumber_of_cops_before_faffage]
            jge L004ae5c9
            call PossibleService
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [ebx - 4]
            mov eax, dword ptr [edx + 0x10]
            mov dword ptr [eax + 0x50], ecx
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [ebx]
            mov eax, dword ptr [edx + 0x10]
            mov dword ptr [eax + 0x54], ecx
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [ebx + 4]
            mov eax, dword ptr [edx + 0x10]
            lea edx, [ebx + 0x74]
            mov dword ptr [eax + 0x58], ecx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x10]
            call PointActorAlongThisBloodyVector
            mov ecx, dword ptr [esi + 0xa8]
            and ecx, 0xfffffff7
            push edi
            mov dword ptr [esi + 0xa8], ecx
            lea ecx, [esi - 8]
            call RematerialiseOpponent
            mov ecx, dword ptr [esi]
            call InitCarSkidStuff
            inc ebp
            add ebx, 0xc
            add esi, 0x1a4
            jmp L004ae564
    L004ae5c9:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            nop
            nop
    }
}
