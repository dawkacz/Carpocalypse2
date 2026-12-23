/* Original assembly of FoundAnActor. brucetrk.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040e290
intptr_t C2_NAKED C2_HOOK_CDECL FoundAnActor(br_actor* pActor, void* pContext) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x14]
            push edi
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 0x10]
            fld dword ptr [edi + 0x50]
            fsub dword ptr [edx]
            fabs
            fcomp dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x41
            je L0040e428
            fld dword ptr [edi + 0x54]
            fsub dword ptr [edx + 4]
            fabs
            fcomp dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x41
            je L0040e428
            fld dword ptr [edi + 0x58]
            fsub dword ptr [edx + 8]
            fabs
            fcomp dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x41
            je L0040e428
            mov cl, byte ptr [edi + 0x12]
            cmp cl, 1
            je L0040e2f2
            test byte ptr [esi + 7], 0x10
            jne L0040e428
    L0040e2f2:
            mov ebp, dword ptr [edi + 0x14]
            mov al, 4
            test ebp, ebp
            jne L0040e308
            test byte ptr [esi + 6], al
            je L0040e428
            test ebp, ebp
            je L0040e32b
    L0040e308:
            cmp byte ptr [ebp], 0x26
            jne L0040e318
            test byte ptr [esi + 6], 3
            je L0040e428
    L0040e318:
            test ebp, ebp
            je L0040e32b
            cmp byte ptr [ebp], 0x26
            je L0040e32b
            test byte ptr [esi + 6], al
            je L0040e428
    L0040e32b:
            cmp dword ptr [esi], 1
            jne L0040e38e
            cmp cl, 1
            jne L0040e428
            mov eax, dword ptr [edi + 0x18]
            test eax, eax
            je L0040e428
            mov edx, dword ptr [eax + 4]
            test edx, edx
            je L0040e428
            mov bl, byte ptr [esi + 5]
            test bl, bl
            jl L0040e36b
            movsx eax, bl
            mov cl, byte ptr [edx + eax]
            mov al, byte ptr [esi + 4]
            cmp cl, al
            jne L0040e428
            test bl, bl
            jge L0040e38e
    L0040e36b:
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            movsx eax, bl
            add edx, ecx
            mov cl, byte ptr [eax + edx]
            mov al, byte ptr [esi + 4]
            cmp cl, al
            jne L0040e428
            mov edi, dword ptr [esp + 0x14]
    L0040e38e:
            cmp dword ptr [esi], 2
            jne L0040e3d3
            test ebp, ebp
            je L0040e428
            mov dl, byte ptr [esi + 5]
            test dl, dl
            jl L0040e3b4
            movsx eax, dl
            mov cl, byte ptr [ebp + eax]
            mov al, byte ptr [esi + 4]
            cmp cl, al
            jne L0040e428
            test dl, dl
            jge L0040e3d3
    L0040e3b4:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            movsx edx, dl
            add ebp, ecx
            mov cl, byte ptr [esi + 4]
            mov al, byte ptr [edx + ebp]
            cmp al, cl
            jne L0040e428
            mov edi, dword ptr [esp + 0x14]
    L0040e3d3:
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 4]
            fld dword ptr [eax]
            fsub dword ptr [edi + 0x50]
            fxch st(1)
            fsub dword ptr [edi + 0x54]
            fld dword ptr [eax + 8]
            fsub dword ptr [edi + 0x58]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [esi + 0xc]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0040e428
            mov edx, dword ptr [esi + 0x18]
            mov ecx, edi
            call dword ptr [esi + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0040e428:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret
            nop
    }
}
