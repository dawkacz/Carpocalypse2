/* Original assembly of BrZsSceneRender. render.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00522b70
void C2_NAKED C2_HOOK_CDECL BrZsSceneRender(br_actor* world, br_actor* camera, br_pixelmap* colour_buffer) {
    __asm {
            mov eax, dword ptr [v1db+0xc]
            test eax, eax
            je L00522c6f
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 8]
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            push ebp
            push ebx
            push eax
            push ecx
            push esi
            call BrZsSceneRenderBegin
            mov eax, dword ptr [esi + 0x18]
            mov edx, dword ptr [v1db+0x4b8]
            mov ebx, dword ptr [v1db+0x4bc]
            mov ebp, dword ptr [v1db+0x4c0]
            add esp, 0xc
            mov dword ptr [esp + 0x18], edx
            test eax, eax
            mov byte ptr [esp + 0x1c], 0
            je L00522bbe
            mov dword ptr [esp + 0x18], eax
    L00522bbe:
            mov eax, dword ptr [esi + 0x1c]
            test eax, eax
            je L00522bc7
            mov ebx, eax
    L00522bc7:
            mov eax, dword ptr [esi + 0x24]
            test eax, eax
            je L00522bd0
            mov ebp, eax
    L00522bd0:
            mov al, byte ptr [esi + 0x20]
            test al, al
            je L00522bdb
            mov byte ptr [esp + 0x1c], al
    L00522bdb:
            mov esi, dword ptr [esi + 8]
            test esi, esi
            je L00522c01
            mov edi, dword ptr [esp + 0x1c]
    L00522be6:
            mov ax, word ptr [v1db+0x94]
            mov ecx, dword ptr [esp + 0x18]
            push eax
            push edi
            push ebp
            push ebx
            push ecx
            push esi
            call actorRender
            mov esi, dword ptr [esi]
            test esi, esi
            jne L00522be6
    L00522c01:
            mov ecx, dword ptr [v1db+0x4fc]
            mov eax, dword ptr [v1db+0xc]
            push ecx
            xor esi, esi
            mov edx, dword ptr [eax]
            push 0xf9
            push esi
            push 0x7d
            push eax
            call dword ptr [edx + 0x80]
            mov eax, dword ptr [v1db+0x18]
            add esp, 0x14
            cmp eax, esi
            jne L00522c39
            push 0x6633e0
            call BrFailure
            add esp, 4
    L00522c39:
            cmp dword ptr [v1db+0x4c8], esi
            je L00522c48
            call RenderPrimaryOrderTable
            jmp L00522c4d
    L00522c48:
            call RenderOrderTableList
    L00522c4d:
            mov eax, dword ptr [v1db+0xc]
            push esi
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0xfc]
            add esp, 8
            mov dword ptr [v1db+0x8], esi
            mov dword ptr [v1db+0x98], esi
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00522c6f:
            ret
    }
}
