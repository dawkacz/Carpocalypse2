/* Original assembly of FlameAnimate. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fbdd0
void C2_NAKED C2_HOOK_FASTCALL FlameAnimate(int pColumn, const br_vector3* pPos, tU32 pTime) {
    __asm {
            sub esp, 0xc
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [gCamera_to_world+0x20]
            mov eax, ebx
            push ebp
            push esi
            shl eax, 5
            push edi
            sub eax, ebx
            mov edi, edx
            push ecx
            mov edx, dword ptr [gCamera_to_world+0x18]
            mov esi, dword ptr [eax*4 + gSmoke_column+0x24]
            lea ebp, [eax*4 + gSmoke_column]
            push edx
            mov dword ptr [esp + 0x18], ebp
            call FastScalarArcTan2Angle
            mov edx, eax
            lea ecx, [esi + 0x2c]
            call DRMatrix34RotateY
            mov eax, dword ptr [edi]
            mov dword ptr [esi + 0x50], eax
            mov ecx, dword ptr [edi + 4]
            mov dword ptr [esi + 0x54], ecx
            mov edx, dword ptr [edi + 8]
            mov edi, dword ptr [esi + 8]
            mov dword ptr [esi + 0x58], edx
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004fbee1
            lea esi, [ebp + 0x28]
            mov ebx, 3
    L004fbe3a:
            call ARGetReplayRate
            fiadd dword ptr [esi]
            call _ftol
            test eax, eax
            mov dword ptr [esi], eax
            jl L004fbec7
            cmp eax, 0x14
            jge L004fbec7
            mov ecx, dword ptr [edi + 0x1c]
            mov byte ptr [edi + 0x12], 1
            mov eax, dword ptr [esi]
            push 0x7fff
            mov edx, dword ptr [eax*4 + gFlame_map]
            mov dword ptr [ecx + 0x40], edx
            mov eax, dword ptr [edi + 0x1c]
            push eax
            call BrMaterialUpdate
            mov ecx, dword ptr [esi]
            xor edx, edx
            add esp, 8
            mov eax, dword ptr [ecx*4 + gFlame_map]
            push 0x3f800000
            push ecx
            mov dx, word ptr [eax + 0x36]
            xor ecx, ecx
            mov dword ptr [esp + 0x28], edx
            mov cx, word ptr [eax + 0x34]
            fild dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x28], ecx
            lea edx, [edi + 0x2c]
            fmul dword ptr [esi + 0x24]
            fstp dword ptr [esp]
            fild dword ptr [esp + 0x28]
            push ecx
            fmul dword ptr [esi + 0x18]
            fstp dword ptr [esp]
            push edx
            call BrMatrix34Scale
            mov eax, dword ptr [esi + 0x30]
            add esp, 0x10
            mov dword ptr [edi + 0x50], eax
            mov ecx, dword ptr [esi + 0x3c]
            mov dword ptr [edi + 0x58], ecx
            jmp L004fbecb
    L004fbec7:
            mov byte ptr [edi + 0x12], 0
    L004fbecb:
            mov edi, dword ptr [edi]
            add esi, 4
            dec ebx
            jne L004fbe3a
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
    L004fbee1:
            mov edx, dword ptr [esp + 0x10]
            xor ebp, ebp
            lea esi, [edx + 0x28]
    L004fbeea:
            mov ecx, dword ptr [esi]
            inc ecx
            mov eax, ecx
            mov dword ptr [esi], ecx
            cmp eax, 0x14
            jl L004fbfa7
            mov ecx, 0x12
            call ARStartPipingSession
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [esi + 0x30]
            mov edx, dword ptr [esi + 0x24]
            push eax
            mov eax, dword ptr [esi + 0x18]
            push ecx
            mov ecx, ebx
            push edx
            mov edx, dword ptr [esi]
            push eax
            shl ecx, 4
            inc edx
            add ecx, ebp
            call AddFlameToPipingSession
            call AREndPipingSession
            or edx, 0xffffffff
            mov ecx, 0xfffffffb
            call IRandomBetween
            mov dword ptr [esi], eax
            push 0x3fc00000
            push 0x3f800000
            call SRandomBetween
            fmul dword ptr [gFLOAT_0058b0d8]
            mov edx, 1
            xor ecx, ecx
            fstp dword ptr [esp + 0x18]
            call IRandomBetween
            lea ecx, [eax + eax - 1]
            mov dword ptr [esp + 0x14], ecx
            push 0x3f800000
            fild dword ptr [esp + 0x18]
            push 0x3f000000
            fmul dword ptr [esp + 0x20]
            fstp dword ptr [esi + 0x18]
            call SRandomBetween
            fmul dword ptr [gFLOAT_0058b0d8]
            push 0x3cf5c28f
            fstp dword ptr [esi + 0x24]
            call SRandomPosNeg
            fstp dword ptr [esi + 0x30]
            push 0
            push 0xbcf5c28f
            call SRandomBetween
            fstp dword ptr [esi + 0x3c]
            mov byte ptr [edi + 0x12], 0
    L004fbfa7:
            cmp dword ptr [esi], 0
            jne L004fc049
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 4]
            test eax, eax
            je L004fbffc
            mov eax, dword ptr [eax + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gDOUBLE_0058b0e0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004fc043
    L004fbffc:
            mov eax, dword ptr [esp + 0x20]
            lea eax, [eax + eax*2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ecx + 0x14]
            shl edx, 1
            cmp eax, edx
            jbe L004fc043
            mov ecx, 0x12
            mov byte ptr [edi + 0x12], 1
            call ARStartPipingSession
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [esi + 0x30]
            mov edx, dword ptr [esi + 0x24]
            push eax
            mov eax, dword ptr [esi + 0x18]
            push ecx
            mov ecx, ebx
            push edx
            mov edx, dword ptr [esi]
            push eax
            shl ecx, 4
            dec edx
            add ecx, ebp
            call AddFlameToPipingSession
            call AREndPipingSession
            jmp L004fc049
    L004fc043:
            mov dword ptr [esi], 0xfffffffb
    L004fc049:
            mov eax, dword ptr [esi]
            test eax, eax
            jl L004fc0bc
            mov ecx, dword ptr [edi + 0x1c]
            mov edx, dword ptr [eax*4 + gFlame_map]
            push 0x7fff
            mov dword ptr [ecx + 0x40], edx
            mov eax, dword ptr [edi + 0x1c]
            push eax
            call BrMaterialUpdate
            mov eax, dword ptr [esi]
            xor ecx, ecx
            shl eax, 1
            add esp, 8
            xor edx, edx
            mov cl, byte ptr [eax + gFlame_frame_size+0x1]
            mov dl, byte ptr [eax + gFlame_frame_size]
            mov dword ptr [esp + 0x18], ecx
            push 0x3f800000
            fild dword ptr [esp + 0x1c]
            push ecx
            mov dword ptr [esp + 0x20], edx
            lea eax, [edi + 0x2c]
            fmul dword ptr [esi + 0x24]
            fstp dword ptr [esp]
            fild dword ptr [esp + 0x20]
            push ecx
            fmul dword ptr [esi + 0x18]
            fstp dword ptr [esp]
            push eax
            call BrMatrix34Scale
            mov ecx, dword ptr [esi + 0x30]
            add esp, 0x10
            mov dword ptr [edi + 0x50], ecx
            mov edx, dword ptr [esi + 0x3c]
            mov dword ptr [edi + 0x58], edx
    L004fc0bc:
            mov edi, dword ptr [edi]
            inc ebp
            add esi, 4
            cmp ebp, 3
            jl L004fbeea
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
    }
}
