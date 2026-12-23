/* Original assembly of BrZbsSceneRender. render.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00522f30
void C2_NAKED C2_HOOK_CDECL BrZbsSceneRender(br_actor* world, br_actor* camera, br_pixelmap* colour_buffer, br_pixelmap* depth_buffer) {
    __asm {
            mov eax, dword ptr [v1db+0xc]
            test eax, eax
            je L00523034
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [esp + 8]
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            push ebp
            push ebx
            push eax
            push ecx
            push edx
            push esi
            call BrZbsSceneRenderBegin
            mov eax, dword ptr [v1db+0x4b8]
            mov ebx, dword ptr [v1db+0x4bc]
            mov ebp, dword ptr [v1db+0x4c0]
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [esi + 0x18]
            add esp, 0x10
            test eax, eax
            mov byte ptr [esp + 0x20], 0
            je L00522f82
            mov dword ptr [esp + 0x1c], eax
    L00522f82:
            mov eax, dword ptr [esi + 0x1c]
            test eax, eax
            je L00522f8b
            mov ebx, eax
    L00522f8b:
            mov eax, dword ptr [esi + 0x24]
            test eax, eax
            je L00522f94
            mov ebp, eax
    L00522f94:
            mov al, byte ptr [esi + 0x20]
            test al, al
            je L00522f9f
            mov byte ptr [esp + 0x20], al
    L00522f9f:
            mov esi, dword ptr [esi + 8]
            test esi, esi
            je L00522fc6
            mov edi, dword ptr [esp + 0x20]
    L00522faa:
            mov cx, word ptr [v1db+0x94]
            mov edx, dword ptr [esp + 0x1c]
            push ecx
            push edi
            push ebp
            push ebx
            push edx
            push esi
            call actorRender
            mov esi, dword ptr [esi]
            test esi, esi
            jne L00522faa
    L00522fc6:
            mov edx, dword ptr [v1db+0x4fc]
            mov eax, dword ptr [v1db+0xc]
            push edx
            xor esi, esi
            mov ecx, dword ptr [eax]
            push 0xf9
            push esi
            push 0x7d
            push eax
            call dword ptr [ecx + 0x80]
            mov eax, dword ptr [v1db+0x18]
            add esp, 0x14
            cmp eax, esi
            jne L00522ffe
            push 0x663404
            call BrFailure
            add esp, 4
    L00522ffe:
            cmp dword ptr [v1db+0x4c8], esi
            je L0052300d
            call RenderPrimaryOrderTable
            jmp L00523012
    L0052300d:
            call RenderOrderTableList
    L00523012:
            mov eax, dword ptr [v1db+0xc]
            push esi
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0xfc]
            add esp, 8
            mov dword ptr [v1db+0x8], esi
            mov dword ptr [v1db+0x98], esi
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00523034:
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
    }
}
