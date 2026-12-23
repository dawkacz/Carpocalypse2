/* Original assembly of FindBestY. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e3bc0
void C2_NAKED C2_HOOK_FASTCALL FindBestY(br_vector3* pPosition, br_actor* pWorld, br_scalar pStarting_height, br_scalar* pNearest_y_above, br_scalar* pNearest_y_below, br_model** pNearest_above_model, br_model** pNearest_below_model, int* pNearest_above_face_index, int* pNearest_below_face_index) {
    __asm {
            mov eax, dword ptr [gY_picking_camera]
            mov dword ptr [gLowest_y_above], 0x46ea6000
            mov dword ptr [gHighest_y_below], 0xc6ea6000
            sub esp, 0x30
            fld dword ptr [ecx + 4]
            fsub dword ptr [gMatchFloat_0058ad24]
            push ebx
            push esi
            push edi
            mov edi, edx
            add eax, 0x50
            fstp dword ptr [gCurrent_y]
            mov edx, dword ptr [ecx]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 4]
            fld dword ptr [esp + 0x40]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], ecx
            mov eax, dword ptr [gY_picking_camera]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [gY_picking_camera]
            cmp eax, edi
            mov esi, eax
            mov ebx, dword ptr [eax + 0x5c]
            jne L004e3c2f
            lea edx, [esp + 0xc]
            push edx
            call BrMatrix34Identity
            add esp, 4
            jmp L004e3c6a
    L004e3c2f:
            add eax, 0x28
            push eax
            lea eax, [esp + 0x10]
            push eax
            call BrTransformToMatrix34
            mov esi, dword ptr [esi + 0xc]
            add esp, 8
            test esi, esi
            je L004e3c6a
    L004e3c47:
            cmp esi, edi
            je L004e3c6a
            cmp word ptr [esi + 0x28], 6
            lea eax, [esi + 0x28]
            je L004e3c63
            lea ecx, [esp + 0xc]
            push eax
            push ecx
            call BrMatrix34PostTransform
            add esp, 8
    L004e3c63:
            mov esi, dword ptr [esi + 0xc]
            test esi, esi
            jne L004e3c47
    L004e3c6a:
            lea edx, [esp + 0xc]
            push edx
            push offset gPick_model_to_view__raycast
            call BrMatrix34Inverse
            mov ax, word ptr [ebx + 6]
            add esp, 8
            fld dword ptr [ebx + 0x10]
            shr ax, 1
            and eax, 0xffff
            push 0x3f800000
            mov dword ptr [esp + 0x44], eax
            fild dword ptr [esp + 0x44]
            fmul qword ptr [gMatchDouble_0058ad00]
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fdivp st(1), st(0)
            fstp dword ptr [esp + 0x44]
            fdivr dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x44]
            push ecx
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
            push offset FindHighestCallBack__raycast
            push eax
            call ActorPick2D
            fld dword ptr [gLowest_y_above]
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x4c]
            pop edi
            _emit 0xd9
        _emit 0x19
            fld dword ptr [gHighest_y_below]
            pop esi
            pop ebx
            _emit 0xd9
        _emit 0x1a
            mov ecx, dword ptr [gAbove_model]
            mov edx, dword ptr [esp + 0x44]
            mov dword ptr [eax], ecx
            mov eax, dword ptr [gBelow_model]
            mov ecx, dword ptr [esp + 0x48]
            mov dword ptr [edx], eax
            mov edx, dword ptr [gAbove_face_index]
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [ecx], edx
            mov ecx, dword ptr [gBelow_face_index]
            mov dword ptr [eax], ecx
            add esp, 0x30
            ret 0x1c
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
