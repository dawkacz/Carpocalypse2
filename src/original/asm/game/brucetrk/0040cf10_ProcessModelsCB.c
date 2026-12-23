/* Original assembly of ProcessModelsCB. brucetrk.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040cf10
intptr_t C2_NAKED C2_HOOK_CDECL ProcessModelsCB(br_actor* pActor, void* data) {
    __asm {
            sub esp, 0x10
            lea eax, [esp + 4]
            lea ecx, [esp]
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x20]
            push edi
            push eax
            mov edx, dword ptr [esi + 0x14]
            push ecx
            push offset gMatchString_0058f568
            push edx
            call sscanf
            mov ebp, dword ptr [esp + 0x38]
            add esp, 0x10
            cmp eax, 2
            jne L0040d1cb
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov al, byte ptr [ebp]
            cmp ecx, eax
            jae L0040d1cb
            mov eax, dword ptr [esp + 0x14]
            xor ecx, ecx
            mov cl, byte ptr [ebp + 1]
            cmp eax, ecx
            jae L0040d1cb
            mov edx, dword ptr [gDefault_track_material]
            xor edi, edi
            push edi
            push edi
            mov dword ptr [esi + 0x1c], edx
            call BrActorAllocate
            mov edx, dword ptr [ebp + 0x18]
            mov ecx, dword ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0x1c]
            add esp, 8
            lea ecx, [ecx + ecx*2]
            mov edx, dword ptr [edx + ebx*4]
            mov dword ptr [edx + ecx*4], eax
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ebp + 0x18]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ecx + eax*4]
            mov eax, dword ptr [esi + 0xc]
            mov edx, dword ptr [ecx + edx*4]
            push edx
            push eax
            call BrActorAdd
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [ebp + 0x18]
            add esp, 8
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x14]
            push esi
            mov ecx, dword ptr [ecx + eax*4]
            mov dword ptr [ecx + edx*4 + 4], esi
            mov edx, dword ptr [ebp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [edx + ecx*4]
            lea eax, [eax + eax*2]
            mov dword ptr [edx + eax*4 + 8], edi
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebp + 0x18]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [ecx + eax*4]
            mov edx, dword ptr [ecx + edx*4]
            push edx
            call BrActorRelink_library
            mov dword ptr [gMr_blendy], edi
            mov edx, dword ptr [esi + 0x18]
            add esp, 8
            cmp edx, edi
            je L0040d010
            cmp dword ptr [gAusterity_mode], edi
            jne L0040d010
            mov ecx, esi
            jmp L0040d02c
    L0040d010:
            mov ecx, dword ptr [esi + 8]
            cmp ecx, edi
            je L0040d031
    L0040d017:
            mov eax, dword ptr [ecx + 0x14]
            cmp byte ptr [eax], 0x26
            jne L0040d025
            mov ecx, dword ptr [ecx]
            cmp ecx, edi
            jne L0040d017
    L0040d025:
            cmp ecx, edi
            je L0040d031
            mov edx, dword ptr [ecx + 0x18]
    L0040d02c:
            call MungeFaces
    L0040d031:
            push ebp
            push offset FindNonCarsCB
            push esi
            call BrActorEnum
            mov eax, dword ptr [gMr_blendy]
            add esp, 0xc
            cmp eax, edi
            je L0040d1da
            mov esi, dword ptr [eax + 0x18]
            mov ecx, dword ptr [ebp + 0x18]
            push eax
            mov eax, dword ptr [esp + 0x14]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [ecx + eax*4]
            mov edx, dword ptr [ecx + edx*4]
            push edx
            call BrActorAdd
            mov eax, dword ptr [gMr_blendy]
            add esp, 8
            mov eax, dword ptr [eax + 0x18]
            or byte ptr [eax + 0x20], 0x80
            mov ecx, dword ptr [gMr_blendy]
            mov edx, dword ptr [ecx + 0x18]
            push edx
            call BrModelAdd
            mov ecx, dword ptr [gMr_blendy]
            add esp, 4
            lea eax, [esp + 0x1c]
            lea edx, [esp + 0x18]
            mov ecx, dword ptr [ecx + 0x18]
            push eax
            call GetModelTextureArea
            mov edi, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x18]
            xor eax, eax
            xor ebx, ebx
            mov ax, word ptr [esi + 0x10]
            mov bx, word ptr [esi + 0x12]
            add eax, edi
            add ebx, ecx
            push 4
            lea edx, [eax + eax*4]
            mov eax, dword ptr [gMr_blendy]
            shl edx, 3
            mov ecx, dword ptr [eax + 0x18]
            push edx
            push ecx
            call BrResAllocate
            mov edx, dword ptr [gMr_blendy]
            mov edi, eax
            xor eax, eax
            mov dword ptr [esp + 0x34], edi
            mov edx, dword ptr [edx + 0x18]
            add esp, 0xc
            mov ax, word ptr [edx + 0x10]
            mov esi, dword ptr [edx + 8]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gMr_blendy]
            mov edx, dword ptr [ecx + 0x18]
            mov eax, dword ptr [edx + 8]
            push eax
            call BrResFree
            mov ecx, dword ptr [gMr_blendy]
            mov eax, dword ptr [esp + 0x2c]
            add esp, 4
            mov edx, dword ptr [ecx + 0x18]
            lea ecx, [ebx + ebx*4]
            shl ecx, 3
            mov dword ptr [edx + 8], eax
            mov edx, dword ptr [gMr_blendy]
            push 5
            push ecx
            mov eax, dword ptr [edx + 0x18]
            push eax
            call BrResAllocate
            mov ecx, dword ptr [gMr_blendy]
            add esp, 0xc
            mov ebx, eax
            xor eax, eax
            mov edx, dword ptr [ecx + 0x18]
            mov ax, word ptr [edx + 0x12]
            mov esi, dword ptr [edx + 0xc]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov edx, ecx
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [gMr_blendy]
            mov ecx, dword ptr [eax + 0x18]
            mov edx, dword ptr [ecx + 0xc]
            push edx
            call BrResFree
            mov eax, dword ptr [gMr_blendy]
            add esp, 4
            mov edx, 0x7fff
            mov ecx, dword ptr [eax + 0x18]
            mov dword ptr [ecx + 0xc], ebx
            mov eax, dword ptr [gMr_blendy]
            mov ecx, dword ptr [eax + 0x18]
            call DRModelUpdateAndKevificateMaterials
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ebp + 0x18]
            mov esi, dword ptr [esp + 0x24]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ecx + eax*4]
            mov eax, dword ptr [gMr_blendy]
            mov dword ptr [ecx + edx*4 + 8], eax
            mov ecx, esi
            call SetSmashableModel
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0040d1cb:
            push ebp
            push offset ProcessModelsCB
            push esi
            call BrActorEnum
            add esp, 0xc
    L0040d1da:
            mov ecx, esi
            call SetSmashableModel
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x10
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
