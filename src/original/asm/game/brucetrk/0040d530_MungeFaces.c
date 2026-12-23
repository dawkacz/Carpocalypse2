/* Original assembly of MungeFaces. brucetrk.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040d530
void C2_NAKED C2_HOOK_FASTCALL MungeFaces(br_actor* pActor, br_model* pModel) {
    __asm {
            sub esp, 0x1c
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            xor ebx, ebx
            mov ebp, dword ptr [esi + 0xc]
            xor edi, edi
            cmp word ptr [esi + 0x12], bx
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x28], ecx
            mov dword ptr [esp + 0x10], ebx
            jbe L0040d789
            mov dword ptr [esp + 0x14], ebx
            mov dword ptr [esp + 0x18], 0x28
    L0040d562:
            mov edx, esi
            mov ecx, ebp
            call SpawnPedsOnFace
            mov ecx, dword ptr [ebp + 8]
            mov edx, esi
            call SmashFaceMustBeUpdateable
            test eax, eax
            je L0040d753
            cmp dword ptr [gMr_blendy], ebx
            jne L0040d5db
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gMr_blendy], eax
            mov byte ptr [eax + 0x20], 4
            push 0x7d0
            push 0x7d0
            push ebx
            call BrModelAllocate
            mov ecx, dword ptr [gMr_blendy]
            add esp, 0xc
            mov dword ptr [ecx + 0x18], eax
            mov edx, dword ptr [gMr_blendy]
            mov eax, dword ptr [edx + 0x18]
            mov word ptr [eax + 0x12], bx
            mov ecx, dword ptr [gMr_blendy]
            mov edx, dword ptr [ecx + 0x18]
            mov word ptr [edx + 0x10], bx
            mov eax, dword ptr [gMr_blendy]
            mov eax, dword ptr [eax + 0x18]
            or byte ptr [eax + 0x20], 0x80
    L0040d5db:
            mov ecx, dword ptr [gMr_blendy]
            mov dword ptr [esp + 0x20], 3
            mov ecx, dword ptr [ecx + 0x18]
            mov dx, word ptr [ecx + 0x12]
            mov esi, dword ptr [ecx + 0xc]
            mov eax, edx
            and eax, 0xffff
            inc edx
            mov word ptr [ecx + 0x12], dx
            mov ecx, 0xa
            lea eax, [eax + eax*4]
            lea eax, [esi + eax*8]
            mov esi, ebp
            mov edi, eax
            sub ebp, eax
            rep movsd
            mov ebx, eax
            mov dword ptr [esp + 0x24], ebp
            jmp L0040d61e
    L0040d61a:
            mov ebp, dword ptr [esp + 0x24]
    L0040d61e:
            xor eax, eax
            xor edi, edi
            mov ax, word ptr [ebp + ebx]
            mov ebp, dword ptr [esp + 0x1c]
            mov edx, dword ptr [ebp + 8]
            lea ecx, [eax + eax*4]
            mov eax, dword ptr [gMr_blendy]
            lea esi, [edx + ecx*8]
            xor ecx, ecx
            mov eax, dword ptr [eax + 0x18]
            mov cx, word ptr [eax + 0x10]
            mov edx, dword ptr [eax + 8]
            test ecx, ecx
            jle L0040d697
    L0040d649:
            fld dword ptr [edx]
            fcomp dword ptr [esi]
            fnstsw ax
            test ah, 0x40
            je L0040d688
            fld dword ptr [edx + 4]
            fcomp dword ptr [esi + 4]
            fnstsw ax
            test ah, 0x40
            je L0040d688
            fld dword ptr [edx + 8]
            fcomp dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x40
            je L0040d688
            fld dword ptr [edx + 0xc]
            fcomp dword ptr [esi + 0xc]
            fnstsw ax
            test ah, 0x40
            je L0040d688
            fld dword ptr [edx + 0x10]
            fcomp dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 0x40
            jne L0040d692
    L0040d688:
            inc edi
            add edx, 0x28
            cmp edi, ecx
            jl L0040d649
            jmp L0040d697
    L0040d692:
            mov word ptr [ebx], di
            xor esi, esi
    L0040d697:
            test esi, esi
            je L0040d6d7
            mov ecx, dword ptr [gMr_blendy]
            mov edx, dword ptr [ecx + 0x18]
            mov ax, word ptr [edx + 0x10]
            mov word ptr [ebx], ax
            mov ecx, dword ptr [gMr_blendy]
            xor eax, eax
            mov ecx, dword ptr [ecx + 0x18]
            mov ax, word ptr [ecx + 0x10]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ecx + 8]
            mov ecx, 0xa
            lea edi, [eax + edx*8]
            rep movsd
            mov ecx, dword ptr [gMr_blendy]
            mov eax, dword ptr [ecx + 0x18]
            inc word ptr [eax + 0x10]
    L0040d6d7:
            mov eax, dword ptr [esp + 0x20]
            add ebx, 2
            dec eax
            mov dword ptr [esp + 0x20], eax
            jne L0040d61a
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [ebp + 0x12]
            lea edx, [eax - 1]
            cmp ecx, edx
            jge L0040d71e
            mov ecx, dword ptr [ebp + 0xc]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov edx, eax
            mov eax, dword ptr [esp + 0x18]
            sub edx, eax
            add eax, ecx
            push edx
            push eax
            mov eax, dword ptr [esp + 0x1c]
            add eax, ecx
            push eax
            call memmove
            add esp, 0xc
    L0040d71e:
            mov ecx, dword ptr [esp + 0x18]
            dec word ptr [ebp + 0x12]
            mov ebp, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x10]
            sub ecx, 0x28
            sub ebp, 0x28
            mov dword ptr [esp + 0x18], ecx
            mov ecx, dword ptr [esp + 0x1c]
            dec esi
            mov dword ptr [esp + 0x14], ebp
            mov eax, dword ptr [ecx + 0xc]
            mov dword ptr [esp + 0x10], esi
            add ebp, eax
            mov edi, 1
            xor ebx, ebx
            mov esi, ecx
    L0040d753:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, 0x28
            mov eax, dword ptr [esp + 0x10]
            add edx, ecx
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [esp + 0x18]
            add edx, ecx
            inc eax
            mov dword ptr [esp + 0x18], edx
            xor edx, edx
            mov dx, word ptr [esi + 0x12]
            add ebp, ecx
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L0040d562
            mov ecx, dword ptr [esp + 0x28]
    L0040d789:
            cmp edi, ebx
            je L0040d7b0
            cmp word ptr [esi + 0x12], bx
            je L0040d7a9
            push 0x7fff
            push esi
            call BrModelUpdate
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret
    L0040d7a9:
            mov dword ptr [ecx + 0x18], ebx
            mov byte ptr [ecx + 0x20], 1
    L0040d7b0:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret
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
