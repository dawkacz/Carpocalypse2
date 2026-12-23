/* Original assembly of GetAverageCrushLevel. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00441350
int C2_NAKED C2_HOOK_FASTCALL GetAverageCrushLevel(tCar_spec* pCar) {
    __asm {
            mov eax, dword ptr [ecx + 0x1d4]
            push ebx
            push esi
            push edi
            test eax, eax
            je L00441363
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
    L00441363:
            mov eax, dword ptr [ecx + 0x698]
            mov edx, dword ptr [ecx + 0x6c4]
            add eax, edx
            mov edx, dword ptr [ecx + 0x640]
            add eax, edx
            mov edx, dword ptr [ecx + 0x66c]
            mov esi, dword ptr [ecx + 0x4e0]
            mov edi, dword ptr [ecx + 0x50c]
            mov ebx, dword ptr [ecx + 0x538]
            add eax, edx
            cdq
            and edx, 3
            add eax, edx
            mov ecx, eax
            sar ecx, 2
            cmp esi, 0x4b
            jg L004413d9
            cmp edi, 0x4b
            jg L004413d9
            cmp ebx, 0x4b
            jg L004413d9
            cmp ecx, 0x4b
            jg L004413d9
            lea eax, [ecx + ebx]
            add eax, edi
            add eax, esi
            cdq
            and edx, 3
            add eax, edx
            mov ecx, eax
            mov eax, 0x64
            sar ecx, 2
            sub eax, ecx
            cmp eax, 0x19
            jge L00441414
            mov eax, 0x19
            pop edi
            pop esi
            pop ebx
            ret
    L004413d9:
            cmp esi, edi
            jle L004413f0
            cmp esi, ebx
            jle L004413f0
            cmp esi, ecx
            jle L004413f0
            mov eax, 0x64
            sub eax, esi
            pop edi
            pop esi
            pop ebx
            ret
    L004413f0:
            cmp edi, ebx
            jle L00441403
            cmp edi, ecx
            jle L00441403
            mov eax, 0x64
            sub eax, edi
            pop edi
            pop esi
            pop ebx
            ret
    L00441403:
            cmp ebx, ecx
            mov eax, 0x64
            jle L00441412
            sub eax, ebx
            pop edi
            pop esi
            pop ebx
            ret
    L00441412:
            sub eax, ecx
    L00441414:
            pop edi
            pop esi
            pop ebx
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
