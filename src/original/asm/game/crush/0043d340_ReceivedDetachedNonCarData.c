/* Original assembly of ReceivedDetachedNonCarData. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043d340
void C2_NAKED C2_HOOK_FASTCALL ReceivedDetachedNonCarData(tU8* pMessage) {
    __asm {
            sub esp, 0x28
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov ecx, dword ptr [ebx + 4]
            push edi
            mov dword ptr [esp + 0x14], ebx
            call NetCarFromPlayerID
            mov edi, eax
            test edi, edi
            mov dword ptr [esp + 0x10], edi
            je L0043d58e
            mov ebp, dword ptr [edi + 0x18d4]
            test ebp, ebp
            je L0043d39c
            mov esi, dword ptr [ebp + 0x2b0]
            xor eax, eax
            test esi, esi
            jle L0043d39c
            mov dl, byte ptr [ebx + 8]
            lea ecx, [ebp + 0x2bc]
    L0043d382:
            mov edi, dword ptr [ecx]
            cmp byte ptr [edi + 0x190], dl
            je L0043d596
            inc eax
            add ecx, 0x14
            cmp eax, esi
            jl L0043d382
            mov edi, dword ptr [esp + 0x10]
    L0043d39c:
            xor esi, esi
    L0043d39e:
            test esi, esi
            jne L0043d46d
            test ebp, ebp
            je L0043d3d7
            mov edi, dword ptr [ebp + 0x270]
            xor ecx, ecx
            test edi, edi
            jle L0043d3d1
            mov dl, byte ptr [ebx + 8]
            lea eax, [ebp + 0x27c]
    L0043d3bf:
            mov esi, dword ptr [eax]
            cmp byte ptr [esi + 0x190], dl
            je L0043d3d3
            inc ecx
            add eax, 0x14
            cmp ecx, edi
            jl L0043d3bf
    L0043d3d1:
            xor esi, esi
    L0043d3d3:
            mov edi, dword ptr [esp + 0x10]
    L0043d3d7:
            test esi, esi
            je L0043d3f3
            mov edx, esi
            mov ecx, edi
            call FullyDetachBit
            mov ecx, dword ptr [edi + 0x18d4]
            call MungeDetachLists
            mov esi, dword ptr [esi]
            jmp L0043d46d
    L0043d3f3:
            mov cl, byte ptr [ebx + 8]
            lea edx, [esp + 0x18]
            mov byte ptr [esp + 0x18], cl
            mov ecx, dword ptr [edi + 0xe0c]
            push edx
            mov edx, offset FindActorByCrushEntryID
            mov dword ptr [esp + 0x20], 0
            call DRActorEnumRecurse
            mov esi, eax
            mov ecx, dword ptr [esp + 0x1c]
            neg esi
            sbb esi, esi
            and esi, ecx
            test esi, esi
            je L0043d58e
            push 0x41200000
            push 0xc1200000
            lea edx, [ebx + 0xa]
            lea ecx, [esp + 0x28]
            call ExpandVector3
            lea edx, [ebx + 0x10]
            lea ecx, [esp + 0x2c]
            push 0x41200000
            push 0xc1200000
            call ExpandVector3
            lea eax, [esp + 0x20]
            mov edx, esi
            push eax
            mov ecx, edi
            call DetachBit
            test eax, eax
            je L0043d58e
    L0043d46d:
            mov eax, dword ptr [esi + 0x5c]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            je L0043d58e
            mov esi, dword ptr [esi + 0x60]
            mov edi, dword ptr [eax + 8]
            test esi, esi
            je L0043d58e
            mov esi, dword ptr [esi + 8]
            test esi, esi
            je L0043d58e
            mov ebp, dword ptr [esi + 0x34]
            test ebp, ebp
            je L0043d58e
            mov esi, 0x10
            xor eax, eax
            add ebx, esi
            add ebp, 0x82
    L0043d4af:
            mov cx, word ptr [ebx - 6]
            cmp cx, word ptr [ebp - 6]
            je L0043d4d4
            push 0x41200000
            push 0xc1200000
            call DRU16ToScalar
            mov ecx, dword ptr [edi + 0x20]
            mov eax, 1
            fstp dword ptr [ecx + esi - 0xc]
    L0043d4d4:
            mov cx, word ptr [ebx]
            cmp cx, word ptr [ebp]
            je L0043d4f7
            push 0x41200000
            push 0xc1200000
            call DRU16ToScalar
            mov edx, dword ptr [edi + 0x20]
            mov eax, 1
            fstp dword ptr [edx + esi]
    L0043d4f7:
            add esi, 4
            add ebp, 2
            add ebx, 2
            cmp esi, 0x1c
            jl L0043d4af
            test eax, eax
            je L0043d510
            mov ecx, edi
            call UpdateCollisionObject
    L0043d510:
            mov ebx, dword ptr [esp + 0x14]
            test byte ptr [ebx + 0x20], 2
            jne L0043d56f
            cmp dword ptr [ebx + 0x18], -1
            je L0043d56f
            lea esi, [ebx + 0x22]
            mov ecx, esi
            call GetNetworkDataSize
            mov ecx, eax
            mov eax, dword ptr [esp + 0x10]
            mov edx, ecx
            mov edi, dword ptr [eax + 8]
            add edi, 0x294
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ebx + 0x18]
            mov dword ptr [ecx + 0x268], edx
            mov ecx, dword ptr [eax + 8]
            mov byte ptr [ecx + 0x261], 0x27
            mov edx, dword ptr [eax + 8]
            mov byte ptr [edx + 0xec], 0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x28
            ret
    L0043d56f:
            mov eax, dword ptr [esp + 0x10]
            push 2
            lea ecx, [ebx + 0x22]
            mov edx, dword ptr [eax + 8]
            call SelectCrushNetwork
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edx + 0xec], 1
    L0043d58e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x28
            ret
    L0043d596:
            mov edi, dword ptr [esp + 0x10]
            lea eax, [eax + eax*4]
            mov esi, dword ptr [ebp + eax*4 + 0x2b4]
            jmp L0043d39e
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
