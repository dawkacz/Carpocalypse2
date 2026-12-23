/* Original assembly of CreateBillBoard. powerup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e09d0
C2_NAKED br_actor* C2_HOOK_FASTCALL CreateBillBoard(br_pixelmap* pTexture) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            mov ebp, ecx
            xor eax, eax
            push esi
            push edi
            mov ax, word ptr [ebp + 0x34]
            push 2
            mov dword ptr [esp + 0x18], eax
            xor eax, eax
            mov ax, word ptr [ebp + 0x36]
            push 4
            push 0x655a84
            mov dword ptr [esp + 0x1c], eax
            call BrModelAllocate
            add esp, 0xc
            mov esi, eax
            push 0x655a70
            call BrMaterialAllocate
            add esp, 4
            mov edi, eax
            push 0
            push 1
            call BrActorAllocate
            mov ebx, eax
            xor ecx, ecx
            add esp, 8
            mov dword ptr [ebx + 0x14], 0x655a60
            mov dword ptr [ebx + 0x18], esi
            mov dword ptr [ebx + 0x1c], edi
            mov byte ptr [ebx + 0x20], 4
            mov eax, dword ptr [esi + 0xc]
            mov word ptr [eax], cx
            mov edx, dword ptr [esi + 0xc]
            mov eax, 2
            mov word ptr [edx + 2], 1
            mov edx, dword ptr [esi + 0xc]
            mov word ptr [edx + 4], ax
            mov edx, dword ptr [esi + 0xc]
            mov word ptr [edx + 0x28], ax
            mov eax, dword ptr [esi + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov edx, dword ptr [esi + 0xc]
            mov word ptr [edx + 0x2c], cx
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [esi + 0xc]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [edx + 0x30], ecx
            cdq
            sub eax, edx
            sar eax, 1
            neg eax
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esi + 8]
            fild dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x10
            mov eax, dword ptr [esp + 0x10]
            cdq
            sub eax, edx
            mov edx, dword ptr [esi + 8]
            sar eax, 1
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            fst dword ptr [esp + 0x1c]
            fstp dword ptr [edx + 4]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 8], 0xc0000000
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [edx + 0x28]
            cdq
            sub eax, edx
            sar eax, 1
            neg eax
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esi + 8]
            fild dword ptr [esp + 0x18]
            fst dword ptr [eax + 0x2c]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x30], 0xc0000000
            mov eax, dword ptr [esp + 0x14]
            push ebp
            cdq
            sub eax, edx
            sar eax, 1
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esi + 8]
            fild dword ptr [esp + 0x1c]
            fst dword ptr [esp + 0x1c]
            fstp dword ptr [eax + 0x50]
            mov edx, dword ptr [esi + 8]
            fstp dword ptr [edx + 0x54]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x58], 0xc0000000
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [edx + 0x78], eax
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [edx + 0x7c], eax
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x80], 0xc0000000
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0xc], ecx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x10], ecx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x34], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, 0x3f800000
            mov dword ptr [edx + 0x38], eax
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x5c], eax
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x60], eax
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x84], eax
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x88], ecx
            mov dword ptr [edi + 8], ecx
            mov dword ptr [edi + 0x40], ebp
            mov dword ptr [edi + 0x20], 0x2800
            or byte ptr [esi + 0x20], 2
            call BrMapAdd
            add esp, 4
            push edi
            call BrMaterialAdd
            add esp, 4
            push esi
            call BrModelAdd
            add esp, 4
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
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
            nop
            nop
            nop
            nop
            nop
    }
}
