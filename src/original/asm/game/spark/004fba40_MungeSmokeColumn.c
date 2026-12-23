/* Original assembly of MungeSmokeColumn. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fba40
void C2_NAKED C2_HOOK_FASTCALL MungeSmokeColumn(tU32 pTime) {
    __asm {
            mov eax, dword ptr [gColumn_flags]
            sub esp, 0x38
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            je L004fbdc6
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004fbaac
            xor esi, esi
            mov edi, offset gSmoke_column+0x34
    L004fba66:
            mov eax, 1
            mov ecx, esi
            shl eax, cl
            mov ecx, dword ptr [gColumn_flags]
            test eax, ecx
            je L004fba98
            lea edx, [esp + 0x18]
            mov ecx, esi
            push edx
            mov edx, ebp
            call DoSmokeColumn
            mov eax, dword ptr [edi - 0x18]
            test eax, eax
            jne L004fba98
            push ebp
            mov edx, edi
            mov ecx, esi
            call FlameAnimate
    L004fba98:
            add edi, 0x7c
            inc esi
            cmp edi, offset gSparks+0x34
            jl L004fba66
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
    L004fbaac:
            xor ebx, ebx
            mov dword ptr [gPHIL_mechanics_time_sync], 1
            mov dword ptr [esp + 0x10], ebx
            mov esi, offset gSmoke_column
    L004fbac1:
            mov eax, dword ptr [gColumn_flags]
            mov edi, 1
            mov ecx, ebx
            shl edi, cl
            test eax, edi
            je L004fbdae
            mov eax, dword ptr [esi + 0x14]
            cmp eax, ebp
            jae L004fbb2f
            cmp dword ptr [esi], 0
            je L004fbb03
            mov ecx, 0x11
            call ARStartPipingSession
            mov eax, dword ptr [esi + 0x1c]
            mov ecx, dword ptr [esi + 0x74]
            push eax
            push ecx
            mov edx, esi
            mov ecx, ebx
            call AddSmokeColumnToPipingSession
            call AREndPipingSession
    L004fbb03:
            mov ecx, dword ptr [gColumn_flags]
            mov eax, dword ptr [esi + 0x1c]
            not edi
            and ecx, edi
            test eax, eax
            mov dword ptr [gColumn_flags], ecx
            jne L004fbdae
            mov edx, dword ptr [esi + 0x24]
            push edx
            call BrActorRemove
            add esp, 4
            jmp L004fbdae
    L004fbb2f:
            mov ecx, dword ptr [esp + 0x10]
            sub eax, ebp
            mov dword ptr [esi + 0x14], eax
            mov edi, dword ptr [esi + 4]
            mov ebx, dword ptr [esi + 8]
            lea eax, [esp + 0x30]
            push eax
            mov edx, ebp
            call DoSmokeColumn
            cmp dword ptr [esi], 1
            jne L004fbb75
            mov ecx, dword ptr [edi + 0x18d4]
            mov al, byte ptr [ecx + 0x4b8]
            test al, al
            je L004fbb75
            lea edx, [esp + 0x30]
            mov ecx, edi
            call IsOnNonCarHalf
            test eax, eax
            je L004fbb75
            mov dword ptr [esi + 0x14], 0
    L004fbb75:
            mov eax, dword ptr [esi + 0x1c]
            test eax, eax
            jne L004fbbd9
            mov ecx, dword ptr [esp + 0x10]
            push ebp
            lea edx, [esi + 0x34]
            call FlameAnimate
            cmp dword ptr [esi], 1
            jne L004fbbd9
            mov eax, dword ptr [esi + 0x70]
            cmp eax, ebp
            jae L004fbbd4
            add eax, 0x7d0
            test edi, edi
            mov dword ptr [esi + 0x70], eax
            je L004fbbd9
            mov edx, dword ptr [esi + 0x74]
            mov ecx, edi
            call SmudgeCar
            mov eax, dword ptr [edi + 0x1d4]
            test eax, eax
            je L004fbbd9
            mov edx, 0xb
            xor ecx, ecx
            call IRandomBetween
            xor edx, edx
            mov ecx, edi
            mov dx, word ptr [edi + eax*2 + 0xac]
            call SmudgeCar
            jmp L004fbbd9
    L004fbbd4:
            sub eax, ebp
            mov dword ptr [esi + 0x70], eax
    L004fbbd9:
            mov edx, dword ptr [esi + 0x10]
            lea eax, [ebp + edx]
            cmp eax, 0xc8
            mov dword ptr [esi + 0x10], eax
            jbe L004fbdae
            sub eax, ebp
            push 0x3cf5c28f
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [esi + 0x18]
            inc edx
            push 0xbcf5c28f
            mov dword ptr [esi + 0x18], edx
            call SRandomBetween
            mov edi, dword ptr [esi + 0x1c]
            xor eax, eax
            fadd dword ptr [esi + 0x34]
            test edi, edi
            sete al
            mov dword ptr [esp + 0x14], eax
            push 0x3cf5c28f
            fstp dword ptr [esp + 0x40]
            fild dword ptr [esp + 0x18]
            push 0xbcf5c28f
            fmul dword ptr [gMatchFloat_0058b0bc]
            fsubr dword ptr [esi + 0x38]
            fstp dword ptr [esp + 0x48]
            call SRandomBetween
            fadd dword ptr [esi + 0x3c]
            test byte ptr [esi + 0x20], 2
            fstp dword ptr [esp + 0x44]
            je L004fbc61
            mov edx, 3
            xor ecx, ecx
            call IRandomBetween
            test eax, eax
            jne L004fbc61
            and dword ptr [esi + 0x20], 1
            jmp L004fbc76
    L004fbc61:
            mov eax, dword ptr [esi + 0x20]
            xor ecx, ecx
            cmp eax, 1
            setge cl
            dec ecx
            and ecx, 0xfffffffd
            add ecx, 2
            mov dword ptr [esi + 0x20], ecx
    L004fbc76:
            mov edi, dword ptr [esi + 0x20]
            xor edx, edx
            test edi, edi
            setg dl
            mov dword ptr [esp + 0x14], edx
            mov eax, dword ptr [esi + 0x14]
            fild dword ptr [esp + 0x14]
            cmp eax, 0xfa0
            fsub dword ptr [gMatchFloat_0058b0c0]
            fmul dword ptr [gFLOAT_0058afec]
            fstp dword ptr [esp + 0x14]
            jae L004fbcc0
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x1c], 0
            fild qword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_0058b074]
            fstp dword ptr [esp + 0x14]
    L004fbcc0:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L004fbd7e
            fld dword ptr [ebx + 0x7c]
            fld dword ptr [ebx + 0x78]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            lea eax, [esp + 0x24]
            lea ecx, [esp + 0x30]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [ebx + 0x74]
            fld dword ptr [ebx + 0x7c]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ebx + 0x78]
            fld dword ptr [ebx + 0x74]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            mov edx, dword ptr [ebx]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [ebx + 0x68]
            fmul qword ptr [gDOUBLE_0058b0c8]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [ebx + 0x6c]
            fmul qword ptr [gDOUBLE_0058b0c8]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fld dword ptr [ebx + 0x70]
            fmul qword ptr [gDOUBLE_0058b0c8]
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fxch st(1)
            fadd dword ptr [esp + 0x44]
            fxch st(1)
            fsub qword ptr [gMatchDouble_0058b0d0]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            add esp, 0xc
            fstp dword ptr [esp + 0x28]
            jmp L004fbd94
    L004fbd7e:
            push 0
            push 0x403981db
            lea eax, [esp + 0x2c]
            push 0
            push eax
            call BrVector3SetFloat
            add esp, 0x10
    L004fbd94:
            mov ecx, dword ptr [esi + 0x1c]
            mov eax, dword ptr [esp + 0x14]
            add ecx, 0x10
            lea edx, [esp + 0x24]
            push ecx
            push eax
            push eax
            lea ecx, [esp + 0x48]
            call CreatePuffOfSmoke
    L004fbdae:
            mov ebx, dword ptr [esp + 0x10]
            add esi, 0x7c
            inc ebx
            cmp esi, offset gSparks
            mov dword ptr [esp + 0x10], ebx
            jl L004fbac1
    L004fbdc6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
            nop
            nop
    }
}
