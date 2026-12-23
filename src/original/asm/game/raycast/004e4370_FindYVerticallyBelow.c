/* Original assembly of FindYVerticallyBelow. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e4370
br_scalar C2_NAKED C2_HOOK_FASTCALL FindYVerticallyBelow(br_vector3* pPosition) {
    __asm {
            sub esp, 0x48
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            push offset gProgram_state+0x1ba0
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi]
            push eax
            push ecx
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x24]
            call XZToColumnXZ
            mov edx, dword ptr [gY_picking_camera]
            mov dword ptr [gHighest_y_below], 0xff7fffff
            mov eax, dword ptr [esi]
            add edx, 0x50
            mov dword ptr [edx], eax
            mov ecx, dword ptr [esi + 4]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [esp + 0x18]
            and ecx, 0xff
            mov edx, dword ptr [esp + 0x20]
            mov ebx, dword ptr [gProgram_state+0x1ba0]
            lea eax, [ecx - 1]
            test eax, eax
            setl cl
            dec ecx
            and ecx, eax
            mov byte ptr [esp + 0x14], cl
    L004e43d8:
            mov eax, dword ptr [esp + 0x18]
            and eax, 0xff
            lea ecx, [eax + 2]
            mov eax, ebx
            and eax, 0xff
            cmp eax, ecx
            jl L004e43f1
            mov eax, ecx
    L004e43f1:
            mov ecx, dword ptr [esp + 0x14]
            and ecx, 0xff
            cmp ecx, eax
            mov dword ptr [esp + 0x24], ecx
            jge L004e455f
            mov ecx, edx
            and ecx, 0xff
            lea eax, [ecx - 1]
            test eax, eax
            setl cl
            dec ecx
            and ecx, eax
            mov byte ptr [esp + 0x10], cl
    L004e441e:
            mov ecx, edx
            xor eax, eax
            and ecx, 0xff
            mov al, bh
            add ecx, 2
            cmp eax, ecx
            jge L004e4433
            mov ecx, eax
    L004e4433:
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            cmp eax, ecx
            jge L004e4556
            mov ecx, dword ptr [esp + 0x24]
            mov esi, dword ptr [gProgram_state+0x1bb8]
            mov eax, dword ptr [esi + eax*4]
            lea ecx, [ecx + ecx*2]
            mov edi, dword ptr [eax + ecx*4]
            test edi, edi
            je L004e454d
            mov eax, dword ptr [gY_picking_camera]
            cmp eax, edi
            mov esi, eax
            mov ebp, dword ptr [eax + 0x5c]
            jne L004e447c
            lea ecx, [esp + 0x28]
            push ecx
            call BrMatrix34Identity
            add esp, 4
            jmp L004e44b7
    L004e447c:
            add eax, 0x28
            lea edx, [esp + 0x28]
            push eax
            push edx
            call BrTransformToMatrix34
            mov esi, dword ptr [esi + 0xc]
            add esp, 8
            test esi, esi
            je L004e44b7
    L004e4494:
            cmp esi, edi
            je L004e44b7
            cmp word ptr [esi + 0x28], 6
            lea eax, [esi + 0x28]
            je L004e44b0
            push eax
            lea eax, [esp + 0x2c]
            push eax
            call BrMatrix34PostTransform
            add esp, 8
    L004e44b0:
            mov esi, dword ptr [esi + 0xc]
            test esi, esi
            jne L004e4494
    L004e44b7:
            lea ecx, [esp + 0x28]
            push ecx
            push offset gPick_model_to_view__raycast
            call BrMatrix34Inverse
            mov dx, word ptr [ebp + 6]
            add esp, 8
            fld dword ptr [ebp + 0x10]
            shr dx, 1
            and edx, 0xffff
            push 0x3f800000
            mov dword ptr [esp + 0x20], edx
            fild dword ptr [esp + 0x20]
            fmul qword ptr [gMatchDouble_0058ad00]
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fdivp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fdivr dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x20]
            push eax
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push offset gPick_model_to_view__raycast
            call BrMatrix34PostScale
            mov eax, dword ptr [gBlack_material]
            add esp, 0x10
            xor edx, edx
            mov ecx, edi
            push edx
            push offset FindYVerticallyBelowCallBack
            push eax
            call ActorPick2D
            mov ebx, dword ptr [gProgram_state+0x1ba0]
            mov edx, dword ptr [esp + 0x20]
    L004e454d:
            inc byte ptr [esp + 0x10]
            jmp L004e441e
    L004e4556:
            inc byte ptr [esp + 0x14]
            jmp L004e43d8
    L004e455f:
            fld dword ptr [gHighest_y_below]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret
            nop
            nop
            nop
    }
}
