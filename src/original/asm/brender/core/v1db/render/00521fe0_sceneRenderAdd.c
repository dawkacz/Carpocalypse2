/* Original assembly of sceneRenderAdd. render.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00521fe0
void C2_NAKED C2_HOOK_STDCALL sceneRenderAdd(br_actor* tree) {
    __asm {
            sub esp, 0x3c
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x4c]
            xor ebp, ebp
            push edi
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x10], ebp
            cmp eax, ebp
            mov dword ptr [esp + 0x14], ebp
            mov byte ptr [esp + 0x18], 0
            jne L0052202d
            mov ax, word ptr [v1db+0x94]
            mov ecx, dword ptr [v1db+0x4c0]
            mov edx, dword ptr [v1db+0x4bc]
            push eax
            mov eax, dword ptr [v1db+0x4b8]
            push ebp
            push ecx
            push edx
            push eax
            push esi
            call actorRender
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 4
    L0052202d:
            lea ecx, [esp + 0x1c]
            mov ebx, 6
            push ecx
            call BrMatrix34Identity
            mov esi, dword ptr [esi + 0xc]
            add esp, 4
            cmp esi, ebp
            je L005220c0
    L00522046:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jne L00522059
            mov eax, dword ptr [esi + 0x1c]
            test eax, eax
            je L00522059
            mov dword ptr [esp + 0x10], eax
    L00522059:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jne L0052206c
            mov eax, dword ptr [esi + 0x18]
            test eax, eax
            je L0052206c
            mov dword ptr [esp + 0x14], eax
    L0052206c:
            test ebp, ebp
            jne L00522079
            mov eax, dword ptr [esi + 0x24]
            test eax, eax
            je L00522079
            mov ebp, eax
    L00522079:
            mov al, byte ptr [esi + 0x20]
            test al, al
            je L00522084
            mov byte ptr [esp + 0x18], al
    L00522084:
            cmp esi, dword ptr [v1db+0x98]
            je L005220c0
            cmp word ptr [esi + 0x28], 6
            lea edi, [esi + 0x28]
            je L005220b9
            lea edx, [esp + 0x1c]
            push edi
            push edx
            call BrMatrix34PostTransform
            mov eax, ebx
            xor ecx, ecx
            mov cx, word ptr [edi]
            add esp, 8
            shl eax, 3
            sub eax, ebx
            xor ebx, ebx
            mov bl, byte ptr [eax + ecx + _CombineTransforms]
    L005220b9:
            mov esi, dword ptr [esi + 0xc]
            test esi, esi
            jne L00522046
    L005220c0:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jne L005220d2
            mov edx, dword ptr [v1db+0x4bc]
            mov dword ptr [esp + 0x10], edx
    L005220d2:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jne L005220e3
            mov eax, dword ptr [v1db+0x4b8]
            mov dword ptr [esp + 0x14], eax
    L005220e3:
            test ebp, ebp
            jne L005220ed
            mov ebp, dword ptr [v1db+0x4c0]
    L005220ed:
            cmp ebx, 6
            jne L0052211e
            mov cx, word ptr [v1db+0x94]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x58]
            push ebp
            push eax
            push ecx
            push edx
            call actorRender
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 4
    L0052211e:
            mov eax, dword ptr [v1db+0xc]
            push 2
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0xb8]
            mov eax, dword ptr [v1db+0xc]
            mov esi, dword ptr [v1db+0x94]
            add esp, 8
            lea ecx, [esp + 0x1c]
            mov edx, dword ptr [eax]
            push ecx
            push eax
            call dword ptr [edx + 0xa4]
            and esi, 0xffff
            and ebx, 0xffff
            mov edx, esi
            add esp, 8
            shl edx, 3
            sub edx, esi
            mov eax, dword ptr [v1db+0xc]
            movzx si, byte ptr [edx + ebx + _CombineTransforms]
            mov dx, si
            mov ecx, dword ptr [eax]
            neg dx
            sbb edx, edx
            and edx, 0xec
            inc edx
            push edx
            push 0xec
            push 0
            push 0x76
            push eax
            call dword ptr [ecx + 0x80]
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x28]
            add esp, 0x14
            and esi, 0xffff
            push esi
            push eax
            mov eax, dword ptr [esp + 0x58]
            push ebp
            push ecx
            push edx
            push eax
            call actorRender
            mov eax, dword ptr [v1db+0xc]
            push 2
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0xbc]
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 4
    }
}
