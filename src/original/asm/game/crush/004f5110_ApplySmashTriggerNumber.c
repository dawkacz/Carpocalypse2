/* Original assembly of ApplySmashTriggerNumber. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f5110
void C2_NAKED C2_HOOK_FASTCALL ApplySmashTriggerNumber(tPhysics_object* pObject, tFace_ref* pFace, br_scalar pSpeed, br_vector3* pPoint, br_vector3* pVelocity, br_vector3* pNormal, int pArg7) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            sub esp, 0xc
            test eax, eax
            push ebp
            push esi
            push edi
            mov ebp, edx
            mov edi, ecx
            je L004f52db
            test edi, edi
            je L004f515b
            mov eax, dword ptr [edi + 0x23c]
            test eax, eax
            je L004f515b
            cmp byte ptr [edi + 0x238], 1
            jne L004f515b
            test eax, eax
            je L004f515b
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, 5
            jle L004f515b
            test eax, eax
            je L004f52db
            cmp ecx, 8
            jne L004f52db
    L004f515b:
            test ebp, ebp
            je L004f51ab
            mov esi, dword ptr [esp + 0x20]
            mov edx, ebp
            mov ecx, esi
            call DistanceFromFace
            fld dword ptr [ebp + 0x34]
            fld dword ptr [ebp + 0x38]
            fld dword ptr [ebp + 0x3c]
            fxch st(3)
            fchs
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fadd dword ptr [esi]
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            jmp L004f51c3
    L004f51ab:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0xc], ecx
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x14], eax
    L004f51c3:
            xor edx, edx
            mov cl, 0x21
            call NetBuildGuaranteedMessage
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov ebp, eax
            add ecx, 0x28
            lea esi, [ebp + 0x18]
            test edi, edi
            mov dword ptr [esi + 4], ecx
            je L004f5232
            mov ecx, dword ptr [edi + 0x23c]
            test ecx, ecx
            je L004f5232
            cmp byte ptr [edi + 0x238], 1
            jne L004f5232
            test ecx, ecx
            je L004f5232
            cmp dword ptr [ecx + 0xc], 5
            jle L004f5232
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004f5227
            call NetPlayerFromCar
            mov ecx, eax
            mov eax, 0x4d4873ed
            sub ecx, offset gNet_players
            imul ecx
            sar edx, 6
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            jmp L004f5235
    L004f5227:
            xor edx, edx
            mov dx, word ptr [ecx + 0x80]
            jmp L004f5235
    L004f5232:
            or edx, 0xffffffff
    L004f5235:
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esi + 8], edx
            mov edx, dword ptr [esp + 0xc]
            mov dword ptr [esi + 0xc], ecx
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esi + 0x14], eax
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [esi + 0x10], edx
            mov dword ptr [esi + 0x18], ecx
            mov ecx, dword ptr [eax]
            lea edx, [esi + 0x1c]
            mov edi, 2
            mov dword ptr [edx], ecx
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [eax + 8]
            lea ecx, [esi + 0x28]
            mov dword ptr [edx + 8], eax
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [edx]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [ecx + 4], eax
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [edx + 8]
            test eax, eax
            mov dword ptr [ecx + 8], edx
            je L004f5294
            mov dword ptr [esi + 0x34], edi
            jmp L004f529b
    L004f5294:
            mov dword ptr [esi + 0x34], 0
    L004f529b:
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            mov edx, ebp
            call NetGuaranteedSendMessageToAllPlayers
            cmp dword ptr [gNet_mode], edi
            jne L004f52db
            mov eax, dword ptr [gCount_host_smashes]
            cmp eax, 0x3e8
            jge L004f52db
            mov edx, dword ptr [gNet_host_smashes]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            inc eax
            mov dword ptr [gCount_host_smashes], eax
            lea edi, [edx + ecx*8]
            mov ecx, 0xe
            rep movsd
    L004f52db:
            pop edi
            pop esi
            pop ebp
            add esp, 0xc
            ret 0x14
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
