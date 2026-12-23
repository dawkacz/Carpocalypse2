/* Original assembly of WallLinearToUntex. world2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00447d50
C2_NAKED br_material* C2_HOOK_FASTCALL WallLinearToUntex(br_model* pModel, tU16 pFace) {
    __asm {
            sub esp, 8
            mov word ptr [esp], dx
            push ebx
            mov eax, dword ptr [esp + 4]
            push ebp
            push esi
            mov esi, ecx
            and eax, 0xffff
            push edi
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x14], esi
            lea eax, [eax + eax*4]
            mov ebx, dword ptr [ecx + eax*8 + 8]
            or ecx, 0xffffffff
            xor eax, eax
            mov ebp, dword ptr [ebx + 4]
            mov edi, ebp
            repne scasb
            not ecx
            dec ecx
            mov edi, 0x5913b4
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            test ebp, ebp
            je L00447de0
            cmp edx, ecx
            jae L00447d9f
            xor eax, eax
            jmp L00447de0
    L00447d9f:
            lea eax, [ebp + edx]
            mov esi, 0x5913b4
            sub eax, ecx
    L00447daa:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00447dce
            test cl, cl
            je L00447dca
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00447dce
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00447daa
    L00447dca:
            xor eax, eax
            jmp L00447dd3
    L00447dce:
            sbb eax, eax
            sbb eax, -1
    L00447dd3:
            mov esi, dword ptr [esp + 0x14]
            xor ecx, ecx
            test eax, eax
            sete cl
            mov eax, ecx
    L00447de0:
            test eax, eax
            je L00447e0a
            mov eax, dword ptr [ebx + 0x40]
            test eax, eax
            je L00447e00
            push 0x7fff
            push ebx
            mov dword ptr [ebx + 0x40], 0
            call BrMaterialUpdate
            add esp, 8
    L00447e00:
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00447e0a:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, esi
            call FUN_00447ef0
            test eax, eax
            jne L00447ed7
            mov edx, dword ptr [ebx + 4]
            test edx, edx
            je L00447ed7
            mov eax, dword ptr [ebx + 0x40]
            test eax, eax
            je L00447ed7
            mov edi, 0x5913ac
            or ecx, 0xffffffff
            xor eax, eax
            push 0xcf
            repne scasb
            not ecx
            dec ecx
            mov edi, edx
            mov esi, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            lea edx, [esi + ecx + 1]
            push edx
            call BrMemAllocate
            add esp, 8
            mov edi, eax
            mov eax, dword ptr [ebx + 4]
            push 0x5913ac
            push eax
            push 0x5913cc
            push edi
            call sprintf
            add esp, 0x10
            push edi
            call BrMaterialFind
            mov esi, eax
            add esp, 4
            test esi, esi
            je L00447e90
            push edi
            call BrMemFree
            jmp L00447eae
    L00447e90:
            push 0
            call BrMaterialAllocate
            mov esi, eax
            add esp, 4
            mov edx, ebx
            mov ecx, esi
            call CopyBrMaterial
            mov dword ptr [esi + 4], edi
            push esi
            call BrMaterialAdd
    L00447eae:
            mov eax, dword ptr [esi + 0x40]
            add esp, 4
            test eax, eax
            je L00447ecd
            push 0x7fff
            push esi
            mov dword ptr [esi + 0x40], 0
            call BrMaterialUpdate
            add esp, 8
    L00447ecd:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00447ed7:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 8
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
