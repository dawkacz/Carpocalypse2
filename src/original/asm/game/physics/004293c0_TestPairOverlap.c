/* Original assembly of TestPairOverlap. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004293c0
int C2_NAKED C2_HOOK_FASTCALL TestPairOverlap(tPhysics_object* pObj1, tPhysics_object* pObj2) {
    __asm {
    L004293c0:
            push ebx
            push ebp
            mov ebx, edx
            mov ebp, ecx
            push esi
            cmp ebx, ebp
            push edi
            je L0042943d
            cmp dword ptr [ebp + 0x228], ebx
            je L0042943d
            cmp dword ptr [ebx + 0x228], ebp
            je L0042943d
            mov edi, dword ptr [ebp + 0x20]
            mov esi, dword ptr [ebx + 0x20]
            call FlagsAreGo
            test eax, eax
            je L0042943d
            lea edx, [ebx + 0xf4]
            lea ecx, [ebp + 0xf4]
            call BoundsOverlapTest__finteray
            test eax, eax
            je L0042943d
            test edi, edi
            je L0042943d
    L00429404:
            test esi, esi
            je L0042942d
    L00429408:
            push esi
            push edi
            mov edx, ebx
            mov ecx, ebp
            call TestShapeEdgeIntersection
            test eax, eax
            jne L00429436
            push edi
            push esi
            mov edx, ebp
            mov ecx, ebx
            call TestShapeEdgeIntersection
            test eax, eax
            jne L00429436
            mov esi, dword ptr [esi + 0x34]
            test esi, esi
            jne L00429408
    L0042942d:
            mov edi, dword ptr [edi + 0x34]
            test edi, edi
            jne L00429404
            jmp L0042943d
    L00429436:
            mov eax, 1
            jmp L0042943f
    L0042943d:
            xor eax, eax
    L0042943f:
            test eax, eax
            je L0042944d
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0042944d:
            mov ebx, dword ptr [ebx + 0x224]
            test ebx, ebx
            je L0042947d
    L00429457:
            mov edx, ebx
            mov ecx, ebp
            call L004293c0
            test eax, eax
            jne L00429473
            mov ebx, dword ptr [ebx + 0x220]
            test ebx, ebx
            jne L00429457
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00429473:
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0042947d:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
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
            nop
            nop
            nop
            nop
    }
}
