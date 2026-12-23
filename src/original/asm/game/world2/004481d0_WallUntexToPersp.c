/* Original assembly of WallUntexToPersp. world2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004481d0
C2_NAKED br_material* C2_HOOK_FASTCALL WallUntexToPersp(br_model* pModel, tU16 pFace) {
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
            mov eax, dword ptr [ecx + eax*8 + 8]
            or ecx, 0xffffffff
            mov ebp, dword ptr [eax + 4]
            xor eax, eax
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
            je L00448258
            cmp edx, ecx
            jae L00448217
            xor eax, eax
            jmp L00448258
    L00448217:
            lea eax, [ebp + edx]
            mov esi, 0x5913ac
            sub eax, ecx
    L00448222:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0044824a
            test cl, cl
            je L00448246
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0044824a
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00448222
    L00448246:
            xor eax, eax
            jmp L0044824f
    L0044824a:
            sbb eax, eax
            sbb eax, -1
    L0044824f:
            xor ecx, ecx
            test eax, eax
            sete cl
            mov eax, ecx
    L00448258:
            test eax, eax
            mov edi, ebp
            je L004482b8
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
    L004482b8:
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
            je L0044831e
            cmp edx, ecx
            jae L004482dd
            xor eax, eax
            jmp L0044831e
    L004482dd:
            lea eax, [ebp + edx]
            mov esi, 0x5913b4
            sub eax, ecx
    L004482e8:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00448310
            test cl, cl
            je L0044830c
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00448310
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004482e8
    L0044830c:
            xor eax, eax
            jmp L00448315
    L00448310:
            sbb eax, eax
            sbb eax, -1
    L00448315:
            xor ecx, ecx
            test eax, eax
            sete cl
            mov eax, ecx
    L0044831e:
            test eax, eax
            je L0044837e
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
            add esp, 4
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L0044837e:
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
    }
}
