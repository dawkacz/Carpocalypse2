/* Original assembly of FRONTEND_CreateMenuButton. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046c5c0
void C2_NAKED C2_HOOK_FASTCALL FRONTEND_CreateMenuButton(tFrontend_brender_item* pFrontend_brender_item, tS16 pX, tS16 pY, tS16 pWidth, tS16 pHeight, br_colour pColour, br_pixelmap* pMap, const char* pText) {
    __asm {
            push ecx
            push ebp
            push esi
            xor ebp, ebp
            push edi
            push ebp
            mov word ptr [esp + 0x12], dx
            mov esi, ecx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [esi], eax
            push 2
            push 4
            push offset gMatchString_006557e0
            call BrModelAllocate
            add esp, 0xc
            mov dword ptr [esi + 4], eax
            push offset gMatchString_006557d0
            call BrMaterialAllocate
            mov ecx, dword ptr [esi + 4]
            add esp, 4
            cmp ecx, ebp
            mov dword ptr [esi + 8], eax
            je L0046c60d
            cmp eax, ebp
            je L0046c60d
            cmp dword ptr [esi], ebp
            jne L0046c617
    L0046c60d:
            push 0x5e
            call FatalError
            add esp, 4
    L0046c617:
            mov edi, dword ptr [esp + 0x24]
            push ebp
            cmp edi, ebp
            push ebp
            jne L0046c679
            push 8
            push 8
            push 0x12
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [esi + 0x10], eax
            push 0x80
            push eax
            call BrPixelmapFill
            add esp, 8
            push ebp
            push ebp
            push 8
            push 8
            push 0x12
            call BrPixelmapAllocate
            mov ecx, dword ptr [esi + 0x10]
            add esp, 0x14
            mov dword ptr [esi + 0xc], eax
            push ecx
            push eax
            call BrPixelmapCopy
            mov edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [esi + 0xc]
            add esp, 8
            push edx
            push eax
            call BrResStrDup
            mov ecx, dword ptr [esi + 0xc]
            add esp, 8
            mov dword ptr [ecx + 4], eax
            jmp L0046c6c8
    L0046c679:
            xor eax, eax
            xor ecx, ecx
            mov ax, word ptr [edi + 0x36]
            mov cx, word ptr [edi + 0x34]
            push eax
            push ecx
            push 0x12
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [esi + 0x10], eax
            push edi
            push eax
            call BrPixelmapCopy
            add esp, 8
            xor edx, edx
            mov dx, word ptr [edi + 0x36]
            xor eax, eax
            mov ax, word ptr [edi + 0x34]
            push ebp
            push ebp
            push edx
            push eax
            push 0x12
            call BrPixelmapAllocate
            mov ecx, dword ptr [esi + 0x10]
            add esp, 0x14
            mov dword ptr [esi + 0xc], eax
            push ecx
            push eax
            call BrPixelmapCopy
            add esp, 8
    L0046c6c8:
            mov edx, dword ptr [esi + 0xc]
            push edx
            call BrMapAdd
            mov ecx, dword ptr [esi + 8]
            lea eax, [esi + 0x14]
            mov dword ptr [esi + 0x18], 1
            mov dword ptr [esi + 0x1c], 0xbe
            mov dword ptr [eax], 0x85
            mov dword ptr [esi + 0x20], 0x800000
            mov dword ptr [esi + 0x24], ebp
            mov dword ptr [esi + 0x28], ebp
            mov dword ptr [ecx + 0x58], eax
            mov edx, dword ptr [esi]
            mov eax, dword ptr [esi + 4]
            add esp, 4
            mov dword ptr [edx + 0x18], eax
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esi + 8]
            push offset gMatchString_006557c8
            mov dword ptr [ecx + 0x1c], edx
            mov eax, dword ptr [esi]
            push eax
            call BrResStrDup
            mov ecx, dword ptr [esi]
            add esp, 8
            mov dword ptr [ecx + 0x14], eax
            mov edx, dword ptr [esi + 8]
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esp + 0x24]
            add esp, 4
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [esi + 8]
            push 0x7fff
            mov dword ptr [edx + 0x20], 0x2800
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [eax + 0x40], ecx
            mov edx, dword ptr [esi + 8]
            push edx
            call BrMaterialUpdate
            mov eax, dword ptr [esi + 4]
            add esp, 8
            or byte ptr [eax + 0x20], 2
            mov ecx, dword ptr [esi + 4]
            movsx eax, word ptr [esp + 0xe]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [esi + 4]
            movsx edx, word ptr [esp + 0x14]
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [eax + 8]
            fchs
            fstp dword ptr [ecx + 0x7c]
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [esi + 4]
            movsx ecx, word ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x28]
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [eax + 0x78]
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], ecx
            movsx ecx, word ptr [esp + 0x1c]
            mov edx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x18], ecx
            fild dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x7c]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [eax + 0x54]
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], ecx
            mov edx, dword ptr [esi + 4]
            mov eax, 0xbf8ccccd
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x30], eax
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x58], eax
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x80], eax
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], bp
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], 2
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], 2
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 3
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], bp
            mov edx, dword ptr [esi + 4]
            push edx
            call BrModelAdd
            add esp, 4
            cmp edi, ebp
            je L0046c8b2
            xor ecx, ecx
            mov cx, word ptr [edi + 0x34]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x1c], eax
            xor ecx, ecx
            fild dword ptr [esp + 0x1c]
            mov cx, word ptr [edi + 0x36]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
            jmp L0046c8de
    L0046c8b2:
            mov ecx, 8
            call HighResHeadupWidth
            mov dword ptr [esp + 0x1c], eax
            mov ecx, 8
            fild dword ptr [esp + 0x1c]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            call HighResHeadupWidth
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
    L0046c8de:
            fdivr dword ptr [esp + 0x18]
            mov eax, dword ptr [esi + 4]
            push 0x7fff
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0xc], ebp
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x10], ebp
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x34], ebp
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [eax + 8]
            fst dword ptr [ecx + 0x38]
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x5c], ecx
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 8]
            fstp dword ptr [eax + 0x60]
            mov ecx, dword ptr [esi + 4]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x84], eax
            mov ecx, dword ptr [esi + 4]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x88], ebp
            mov eax, dword ptr [esi + 4]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [gFrontend_actor]
            add esp, 8
            push ecx
            push edx
            call BrActorAdd
            mov eax, dword ptr [esi]
            add esp, 8
            pop edi
            pop esi
            mov byte ptr [eax + 0x20], 1
            pop ebp
            pop ecx
            ret 0x18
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
