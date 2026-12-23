/* Original assembly of FUN_004bddd0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bddd0
void C2_NAKED C2_HOOK_FASTCALL FUN_004bddd0(tPhysics_object* pArg1, tPhysics_object* pArg2) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [ecx + 0x228]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], ecx
            je L004bde0a
    L004bdde9:
            mov ecx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ecx + 0x188]
            test ecx, ecx
            je L004bde0a
            cmp dword ptr [ecx], 0
            je L004bde0a
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [eax + 0x228]
            test eax, eax
            jne L004bdde9
    L004bde0a:
            mov eax, dword ptr [edx + 0x228]
            test eax, eax
            je L004bde35
    L004bde14:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edx + 0x188]
            test ecx, ecx
            je L004bde35
            cmp dword ptr [ecx], 0
            je L004bde35
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [eax + 0x228]
            test eax, eax
            jne L004bde14
    L004bde35:
            mov edx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
            cmp edx, ebp
            je L004be0d8
            mov al, byte ptr [edx + 0x1dc]
            test ebp, ebp
            jne L004bdead
            test al, al
            jne L004be0d8
            mov esi, dword ptr [edx + 0x224]
            mov eax, dword ptr [gINT_006940a0]
            test esi, esi
            mov edi, eax
            mov byte ptr [edx + 0x1dc], al
            je L004bde94
    L004bde6e:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004bde86
            cmp dword ptr [eax], 0
            je L004bde86
            mov edx, edi
            mov ecx, esi
            call DRMatrix33Inverse
    L004bde86:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bde6e
            mov edx, dword ptr [esp + 0x10]
    L004bde94:
            mov dword ptr [edx + 0x1d8], edx
            mov eax, dword ptr [gINT_006940a0]
            inc eax
            mov dword ptr [gINT_006940a0], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004bdead:
            test al, al
            jne L004bdfb2
            mov al, byte ptr [ebp + 0x1dc]
            test al, al
            je L004bdf16
            mov esi, dword ptr [edx + 0x224]
            movsx ebx, al
            test esi, esi
            mov byte ptr [edx + 0x1dc], bl
            je L004bdefc
    L004bded2:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004bdeea
            cmp dword ptr [eax], 0
            je L004bdeea
            mov edx, ebx
            mov ecx, esi
            call DRMatrix33Inverse
    L004bdeea:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bded2
            mov edx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
    L004bdefc:
            mov eax, dword ptr [ebp + 0x1d8]
            mov dword ptr [edx + 0x1d8], eax
            mov dword ptr [ebp + 0x1d8], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004bdf16:
            mov esi, dword ptr [edx + 0x224]
            mov eax, dword ptr [gINT_006940a0]
            test esi, esi
            mov edi, eax
            mov byte ptr [edx + 0x1dc], al
            je L004bdf57
    L004bdf2d:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004bdf45
            cmp dword ptr [eax], 0
            je L004bdf45
            mov edx, edi
            mov ecx, esi
            call DRMatrix33Inverse
    L004bdf45:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bdf2d
            mov edx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
    L004bdf57:
            mov esi, dword ptr [ebp + 0x224]
            mov eax, dword ptr [gINT_006940a0]
            test esi, esi
            mov edi, eax
            mov byte ptr [ebp + 0x1dc], al
            je L004bdf98
    L004bdf6e:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004bdf86
            cmp dword ptr [eax], 0
            je L004bdf86
            mov edx, edi
            mov ecx, esi
            call DRMatrix33Inverse
    L004bdf86:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bdf6e
            mov edx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
    L004bdf98:
            mov dword ptr [edx + 0x1d8], ebp
            mov dword ptr [ebp + 0x1d8], edx
            inc dword ptr [gINT_006940a0]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004bdfb2:
            mov cl, byte ptr [ebp + 0x1dc]
            test cl, cl
            jne L004be013
            mov esi, dword ptr [ebp + 0x224]
            movsx ebx, al
            test esi, esi
            mov byte ptr [ebp + 0x1dc], bl
            je L004bdff9
    L004bdfcf:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004bdfe7
            cmp dword ptr [eax], 0
            je L004bdfe7
            mov edx, ebx
            mov ecx, esi
            call DRMatrix33Inverse
    L004bdfe7:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bdfcf
            mov edx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
    L004bdff9:
            mov ecx, dword ptr [edx + 0x1d8]
            mov dword ptr [ebp + 0x1d8], ecx
            mov dword ptr [edx + 0x1d8], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004be013:
            cmp al, cl
            je L004be0d8
            mov eax, dword ptr [ebp + 0x1d8]
            mov ecx, dword ptr [esp + 0x14]
            mov edi, ebp
            add ebp, 0x1d8
            cmp eax, ecx
            je L004be085
    L004be031:
            movsx ebx, byte ptr [edx + 0x1dc]
            mov esi, dword ptr [edi + 0x224]
            mov byte ptr [edi + 0x1dc], bl
            test esi, esi
            je L004be06e
    L004be048:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004be060
            cmp dword ptr [eax], 0
            je L004be060
            mov edx, ebx
            mov ecx, esi
            call DRMatrix33Inverse
    L004be060:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004be048
            mov edx, dword ptr [esp + 0x10]
    L004be06e:
            mov edi, dword ptr [ebp]
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [edi + 0x1d8]
            lea ebp, [edi + 0x1d8]
            cmp eax, ecx
            jne L004be031
    L004be085:
            movsx ebx, byte ptr [edx + 0x1dc]
            mov esi, dword ptr [edi + 0x224]
            mov byte ptr [edi + 0x1dc], bl
            test esi, esi
            je L004be0c2
    L004be09c:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004be0b4
            cmp dword ptr [eax], 0
            je L004be0b4
            mov edx, ebx
            mov ecx, esi
            call DRMatrix33Inverse
    L004be0b4:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004be09c
            mov edx, dword ptr [esp + 0x10]
    L004be0c2:
            mov eax, dword ptr [edx + 0x1d8]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [edi + 0x1d8], eax
            mov dword ptr [edx + 0x1d8], ecx
    L004be0d8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    }
}
