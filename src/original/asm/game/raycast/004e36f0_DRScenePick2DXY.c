/* Original assembly of DRScenePick2DXY. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e36f0
int C2_NAKED C2_HOOK_FASTCALL DRScenePick2DXY(br_actor* world, br_actor* camera, br_pixelmap* viewport, int pick_x, int pick_y, dr_pick2d_cbfn* callback, void* arg) {
    __asm {
            sub esp, 0x34
            push ebx
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            mov ebx, dword ptr [esi + 0x5c]
            cmp esi, edi
            jne L004e3710
            lea eax, [esp + 0x10]
            push eax
            call BrMatrix34Identity
            add esp, 4
            jmp L004e374b
    L004e3710:
            lea ecx, [esi + 0x28]
            lea edx, [esp + 0x10]
            push ecx
            push edx
            call BrTransformToMatrix34
            mov esi, dword ptr [esi + 0xc]
            add esp, 8
            test esi, esi
            je L004e374b
    L004e3728:
            cmp esi, edi
            je L004e374b
            cmp word ptr [esi + 0x28], 6
            lea eax, [esi + 0x28]
            je L004e3744
            push eax
            lea eax, [esp + 0x14]
            push eax
            call BrMatrix34PostTransform
            add esp, 8
    L004e3744:
            mov esi, dword ptr [esi + 0xc]
            test esi, esi
            jne L004e3728
    L004e374b:
            lea ecx, [esp + 0x10]
            push ecx
            push offset gPick_model_to_view__raycast
            call BrMatrix34Inverse
            mov ax, word ptr [ebx + 6]
            add esp, 8
            fld dword ptr [ebx + 0x10]
            shr ax, 1
            and eax, 0xffff
            push 0x3f800000
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_0058ad00]
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fdivp st(1), st(0)
            fstp dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x10]
            push edx
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push offset gPick_model_to_view__raycast
            call BrMatrix34PostScale
            mov ecx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x58]
            xor esi, esi
            mov si, word ptr [eax + 0x36]
            add edx, edx
            neg ecx
            shl ecx, 1
            mov dword ptr [esp + 0x5c], ecx
            mov dword ptr [esp + 0x58], esi
            fild dword ptr [esp + 0x5c]
            fild dword ptr [esp + 0x58]
            xor ecx, ecx
            mov dword ptr [esp + 0x54], edx
            mov cx, word ptr [eax + 0x34]
            add esp, 0x10
            fild dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x4c], ecx
            push ecx
            fild dword ptr [esp + 0x50]
            fxch st(2)
            fdivp st(3), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push offset gPick_model_to_view__raycast
            call BrMatrix34PostShearZ
            mov eax, dword ptr [esp + 0x60]
            add esp, 0xc
            xor edx, edx
            mov ecx, edi
            push eax
            mov eax, dword ptr [esp + 0x54]
            push eax
            mov eax, dword ptr [gBlack_material]
            push eax
            call ActorPick2D
            pop edi
            pop esi
            pop ebx
            add esp, 0x34
            ret 0x14
    }
}
