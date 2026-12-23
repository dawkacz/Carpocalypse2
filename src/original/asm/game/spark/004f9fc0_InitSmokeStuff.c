/* Original assembly of InitSmokeStuff. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f9fc0
void C2_NAKED C2_HOOK_FASTCALL InitSmokeStuff(void) {
    __asm {
            sub esp, 0x104
            push ebx
            push ebp
            push esi
            push edi
            mov edi, 2
            push edi
            push 4
            push offset gMatchString_006601f4
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [gBlend_model], eax
            push 4
            push 6
            push offset gMatchString_006601e4
            call BrModelAllocate
            add esp, 0xc
            xor ebx, ebx
            mov dword ptr [gBlend_model2], eax
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gBlend_actor], eax
            xor ebp, ebp
            mov esi, offset gBR_smoke_structs+0x1c
    L004fa013:
            push offset gMatchString_006601d8
            call BrMaterialAllocate
            add esp, 4
            cmp eax, ebx
            mov dword ptr [esi], eax
            je L004fa032
            add esi, 0x24
            inc ebp
            cmp esi, offset gSmoke+0x18
            jl L004fa013
    L004fa032:
            cmp dword ptr [gBlend_model], ebx
            je L004fa047
            cmp ebp, 0x23
            jne L004fa047
            cmp dword ptr [gBlend_actor], ebx
            jne L004fa051
    L004fa047:
            push 0x5e
            call FatalError
            add esp, 4
    L004fa051:
            mov eax, dword ptr [gBlend_actor]
            mov dword ptr [eax + 0x14], 0x6601c8
            mov edx, dword ptr [gBlend_actor]
            mov ecx, dword ptr [gBlend_model]
            mov dword ptr [edx + 0x18], ecx
            mov eax, dword ptr [gBlend_model]
            mov ecx, dword ptr [eax + 0xc]
            mov eax, 1
            mov word ptr [ecx], bx
            mov edx, dword ptr [gBlend_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx + 2], ax
            mov edx, dword ptr [gBlend_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx + 4], di
            mov edx, dword ptr [gBlend_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx + 0x28], di
            mov edx, dword ptr [gBlend_model]
            mov ecx, 3
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x2a], cx
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx], bx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 2], ax
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 4], di
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x28], di
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x2a], cx
            mov ecx, dword ptr [gBlend_model2]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2c], bx
            mov ecx, dword ptr [gBlend_model2]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x50], ax
            mov ecx, dword ptr [gBlend_model2]
            mov edx, dword ptr [ecx + 0xc]
            mov ecx, 5
            mov word ptr [edx + 0x52], cx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x54], di
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 0xc]
            mov word ptr [edx + 0x78], ax
            mov eax, dword ptr [gBlend_model2]
            mov edx, dword ptr [eax + 0xc]
            mov word ptr [edx + 0x7a], 4
            mov eax, dword ptr [gBlend_model2]
            mov edx, dword ptr [eax + 0xc]
            mov word ptr [edx + 0x7c], cx
            mov eax, dword ptr [gBlend_model]
            mov ecx, 0xbf800000
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx], ecx
            mov eax, dword ptr [gBlend_model]
            mov edx, dword ptr [eax + 8]
            mov eax, 0x3f800000
            mov dword ptr [edx + 4], eax
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 8], ebx
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x28], ecx
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], ebx
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], eax
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ecx
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x58], ebx
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x78], eax
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov edx, dword ptr [gBlend_model]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x80], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx], ecx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 4], eax
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 8], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x28], ecx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x2c], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x30], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x50], eax
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x54], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x58], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x78], eax
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x7c], eax
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x80], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0xa0], ecx
            mov ecx, dword ptr [gBlend_model2]
            mov edx, dword ptr [ecx + 8]
            mov ecx, 0xbe800000
            mov dword ptr [edx + 0xa4], ecx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0xa8], ebx
            mov edx, dword ptr [gBlend_model2]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [edx + 0xc8], eax
            mov eax, dword ptr [gBlend_model2]
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0xcc], ecx
            mov eax, dword ptr [gBlend_model2]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0xd0], ebx
            mov eax, dword ptr [gBlend_model]
            or word ptr [eax + 0x20], di
            mov eax, dword ptr [gBlend_model2]
            or word ptr [eax + 0x20], di
            mov edx, dword ptr [gMatchString_006601bc]
            mov eax, dword ptr [gMatchString_006601c0]
            mov dword ptr [esp + 0x14], edx
            mov cx, word ptr [gMatchData_006601c4]
            mov dword ptr [esp + 0x18], eax
            mov word ptr [esp + 0x1c], cx
            lea ecx, [esp + 0x14]
            call LoadPixelmap
            mov edi, eax
            cmp edi, ebx
            jne L004fa33a
            lea edx, [esp + 0x14]
            push edx
            push 0x4f
            call FatalError
            add esp, 8
    L004fa33a:
            mov eax, dword ptr [gRender_palette]
            push edi
            mov dword ptr [edi + 0x10], eax
            call BrMapAdd
            add esp, 4
            mov esi, offset gBR_smoke_structs+0x1c
            mov ebp, offset gDAT_00660148
    L004fa355:
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x20], 0x27
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x58], ebp
            mov eax, dword ptr [esi]
            mov dword ptr [eax + 0x40], edi
            mov ecx, dword ptr [esi]
            push ecx
            call BrMaterialAdd
            add esi, 0x24
            add esp, 4
            cmp esi, offset gSmoke+0x18
            jl L004fa355
            mov edx, dword ptr [gBlend_model]
            xor ecx, ecx
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0xc], ebx
            mov cx, word ptr [edi + 0x36]
            mov dword ptr [esp + 0x10], ecx
            mov edx, dword ptr [gBlend_model]
            fild dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 8]
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [eax + 0x10]
            mov ecx, dword ptr [gBlend_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x34], ebx
            mov eax, dword ptr [gBlend_model]
            xor edx, edx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x38], ebx
            mov dx, word ptr [edi + 0x34]
            mov dword ptr [esp + 0x10], edx
            mov eax, dword ptr [gBlend_model]
            fild dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 8]
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [ecx + 0x5c]
            mov edx, dword ptr [gBlend_model]
            xor ecx, ecx
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x60], ebx
            mov cx, word ptr [edi + 0x34]
            mov dword ptr [esp + 0x10], ecx
            mov edx, dword ptr [gBlend_model]
            fild dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 8]
            xor ecx, ecx
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [eax + 0x84]
            mov cx, word ptr [edi + 0x36]
            mov edx, dword ptr [gBlend_model]
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 8]
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [eax + 0x88]
            mov ecx, dword ptr [gBlend_model2]
            xor eax, eax
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xc], ebx
            mov ax, word ptr [edi + 0x36]
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gBlend_model2]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [edx + 0x10]
            mov eax, dword ptr [gBlend_model2]
            mov ecx, dword ptr [eax + 8]
            mov eax, 0x3f000000
            mov dword ptr [ecx + 0x34], ebx
            mov edx, dword ptr [gBlend_model2]
            mov ecx, dword ptr [edx + 8]
            xor edx, edx
            mov dword ptr [ecx + 0x38], eax
            mov dx, word ptr [edi + 0x34]
            mov dword ptr [esp + 0x10], edx
            mov ecx, dword ptr [gBlend_model2]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [edx + 0x5c]
            mov ecx, dword ptr [gBlend_model2]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], eax
            xor eax, eax
            mov ax, word ptr [edi + 0x34]
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [gBlend_model2]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            xor eax, eax
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [edx + 0x84]
            mov ax, word ptr [edi + 0x36]
            mov ecx, dword ptr [gBlend_model2]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [edx + 0x88]
            mov eax, dword ptr [gBlend_model2]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0xac], ebx
            mov edx, dword ptr [gBlend_model2]
            xor ecx, ecx
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0xb0], ebx
            mov cx, word ptr [edi + 0x34]
            mov dword ptr [esp + 0x10], ecx
            mov edx, dword ptr [gBlend_model2]
            fild dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 8]
            fdivr dword ptr [gFLOAT_0058afdc]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp dword ptr [eax + 0xd4]
            mov ecx, dword ptr [gBlend_model2]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0xd8], ebx
            mov eax, dword ptr [gBlend_model]
            push eax
            call BrModelAdd
            mov ecx, dword ptr [gBlend_model2]
            add esp, 4
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gBlend_actor]
            mov eax, dword ptr [gDont_render_actor]
            add esp, 4
            push edx
            push eax
            call BrActorAdd
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret
            nop
            nop
    }
}
