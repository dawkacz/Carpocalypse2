/* Original assembly of WallUntexToLinear. world2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00448000
C2_NAKED br_material* C2_HOOK_FASTCALL WallUntexToLinear(br_model* pModel, tU16 pFace) {
    __asm {
            push ecx
            mov ecx, dword ptr [ecx + 0xc]
            mov word ptr [esp], dx
            mov eax, dword ptr [esp]
            push ebx
            and eax, 0xffff
            push ebp
            push esi
            push edi
            lea eax, [eax + eax*4]
            mov ebx, dword ptr [ecx + eax*8 + 8]
            or ecx, 0xffffffff
            xor eax, eax
            mov ebp, dword ptr [ebx + 4]
            mov edi, ebp
            repne scasb
            not ecx
            dec ecx
            mov edi, 0x5913ac
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            test ebp, ebp
            je L00448084
            cmp edx, ecx
            jae L00448047
            xor eax, eax
            jmp L00448084
    L00448047:
            lea eax, [ebp + edx]
            mov esi, 0x5913ac
            sub eax, ecx
    L00448052:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00448076
            test cl, cl
            je L00448072
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00448076
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00448052
    L00448072:
            xor eax, eax
            jmp L0044807b
    L00448076:
            sbb eax, eax
            sbb eax, -1
    L0044807b:
            xor ecx, ecx
            test eax, eax
            sete cl
            mov eax, ecx
    L00448084:
            test eax, eax
            mov edi, ebp
            je L004480e4
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov edi, 0x5913ac
            mov esi, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            push 0xcf
            sub esi, ecx
            lea edx, [esi + 1]
            push edx
            call BrMemAllocate
            add esp, 8
            mov edi, eax
            push ebp
            push esi
            push 0x5913c4
            push edi
            call sprintf
            add esp, 0x10
            push edi
            call BrMaterialFind
            add esp, 4
            mov esi, eax
            push edi
            call BrMemFree
            add esp, 4
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004480e4:
            or ecx, 0xffffffff
            xor eax, eax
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
            je L00448146
            cmp edx, ecx
            jae L00448109
            xor eax, eax
            jmp L00448146
    L00448109:
            lea eax, [ebp + edx]
            mov esi, 0x5913b4
            sub eax, ecx
    L00448114:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00448138
            test cl, cl
            je L00448134
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00448138
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00448114
    L00448134:
            xor eax, eax
            jmp L0044813d
    L00448138:
            sbb eax, eax
            sbb eax, -1
    L0044813d:
            xor ecx, ecx
            test eax, eax
            sete cl
            mov eax, ecx
    L00448146:
            test eax, eax
            je L004481bb
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            push 0xcf
            repne scasb
            not ecx
            dec ecx
            mov edi, 0x5913b4
            mov esi, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            sub esi, ecx
            lea edx, [esi + 1]
            push edx
            call BrMemAllocate
            add esp, 8
            mov edi, eax
            push ebp
            push esi
            push 0x5913c4
            push edi
            call sprintf
            add esp, 0x10
            push edi
            call BrMaterialFind
            add esp, 4
            mov esi, eax
            push edi
            call BrMemFree
            mov eax, dword ptr [esi + 0x40]
            mov esi, dword ptr [ebx + 0x20]
            add esp, 4
            and esi, 0xffffffdf
            mov dword ptr [ebx + 0x40], eax
            mov dword ptr [ebx + 0x20], esi
            push 0x7fff
            push ebx
            call BrMaterialUpdate
            add esp, 8
    L004481bb:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            pop ecx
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
    }
}
