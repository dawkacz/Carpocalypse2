/* Original assembly of CalcPlayerConspicuousness. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004adae0
void C2_NAKED C2_HOOK_FASTCALL CalcPlayerConspicuousness(tOpponent_spec* pOpponent_spec)  {
    __asm {
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            sub esp, 0x6c
            push esi
            mov esi, ecx
            push edi
            cmp eax, dword ptr [esi + 0x60]
            jbe L004add40
            mov edx, dword ptr [esi + 0xb0]
            mov ecx, dword ptr [esi + 8]
            and dh, 0xfd
            mov dword ptr [esi + 0xb0], edx
            xor edx, edx
            mov dx, word ptr [ecx + 0x80]
            and dl, 0
            cmp edx, 0x300
            mov edx, 0x384
            jne L004adc28
            xor ecx, ecx
            call IRandomBetween
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gOppo_pursuit_trail_distance]
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            lea edx, [eax + ecx + 0x64]
            fnstsw ax
            mov dword ptr [esi + 0x60], edx
            test ah, 1
            je L004add40
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x44]
            mov ecx, dword ptr [eax + 0x10]
            add ecx, 0x2c
            push ecx
            push edx
            call BrMatrix34LPInverse
            mov ecx, dword ptr [gProgram_state+0xbc]
            add esp, 8
            lea eax, [esp + 0x44]
            add ecx, 0x50
            push eax
            lea edx, [esp + 0x30]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gOppo_render_zero]
            add esp, 0xc
            fnstsw ax
            test ah, 1
            je L004add40
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [gProgram_state+0xbc]
            lea edx, [esp + 0xc]
            lea edi, [esp + 8]
            mov ecx, dword ptr [ecx + 0x10]
            push edx
            add ecx, 0x50
            push edi
            lea edx, [esp + 0x28]
            fld dword ptr [ecx + 4]
            fsub dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x54]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [eax + 0x50]
            fxch st(1)
            fsub dword ptr [eax + 0x58]
            fxch st(3)
            fsub dword ptr [gOppo_pursuit_height_offset]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fsub dword ptr [gOppo_pursuit_height_offset]
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x58]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fxch st(4)
            fstp dword ptr [esp + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            lea eax, [esp + 0x40]
            lea ecx, [esp + 0x1c]
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            push eax
            fstp dword ptr [esp + 0x30]
            call FindFace
            fld dword ptr [esp + 8]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            jne L004add40
            jmp L004add2e
    L004adc28:
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            sub esp, 8
            sub esp, 8
            lea eax, [eax + edx + 0xfa0]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [esi + 0x60], eax
            mov dword ptr [esp + 0x1c], eax
            xor eax, eax
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esp + 0x20], eax
            add edx, 0xec
            fild qword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x1c], ecx
            mov dword ptr [esp + 0x20], eax
            fmul qword ptr [gMatchDouble_0058a538]
            fstp qword ptr [esp + 8]
            fild qword ptr [esp + 0x1c]
            fmul qword ptr [gMatchDouble_0058a538]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edx
            push offset gMatchFloat_0065b5e4
            call DoNotDprintf_opponent
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gOppo_pursuit_cheat_distance]
            add esp, 0x18
            fnstsw ax
            test ah, 1
            je L004add40
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [gProgram_state+0xbc]
            lea edx, [esp + 0xc]
            lea edi, [esp + 8]
            mov ecx, dword ptr [ecx + 0x10]
            push edx
            add ecx, 0x50
            push edi
            lea edx, [esp + 0x28]
            fld dword ptr [ecx + 4]
            fsub dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x54]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [eax + 0x50]
            fxch st(1)
            fsub dword ptr [eax + 0x58]
            fxch st(3)
            fsub dword ptr [gOppo_pursuit_height_offset]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fsub dword ptr [gOppo_pursuit_height_offset]
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x58]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fxch st(4)
            fstp dword ptr [esp + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            lea eax, [esp + 0x40]
            lea ecx, [esp + 0x1c]
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            push eax
            fstp dword ptr [esp + 0x30]
            call FindFace
            fld dword ptr [esp + 8]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            jne L004add40
    L004add2e:
            mov ecx, dword ptr [esi + 0xb0]
            and ch, 0xfb
            or ch, 2
            mov dword ptr [esi + 0xb0], ecx
    L004add40:
            pop edi
            pop esi
            add esp, 0x6c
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
    }
}
