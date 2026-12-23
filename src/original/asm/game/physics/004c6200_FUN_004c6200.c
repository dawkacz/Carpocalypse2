/* Original assembly of FUN_004c6200. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c6200
int C2_NAKED C2_HOOK_FASTCALL FUN_004c6200(tPhysics_object* pObject, tPhysics_object* pBuffer, int pRemaining) {
    __asm {
    L004c6200:
            push ebx
            push ebp
            mov ebp, ecx
            mov ebx, edx
            test ebp, ebp
            je L004c625a
            mov eax, dword ptr [esp + 0xc]
            push edi
            push esi
    L004c6210:
            test eax, eax
            je L004c6249
            mov ecx, 0x136
            mov esi, ebp
            mov edi, ebx
            add ebx, 0x4d8
            rep movsd
            mov ecx, dword ptr [ebp + 0x224]
            dec eax
            test ecx, ecx
            mov esi, eax
            je L004c6249
            push eax
            mov edx, ebx
            call L004c6200
            sub esi, eax
            mov ecx, esi
            shl ecx, 5
            sub ecx, esi
            lea ecx, [ecx + ecx*4]
            lea ebx, [ebx + ecx*8]
    L004c6249:
            mov ebp, dword ptr [ebp + 0x220]
            test ebp, ebp
            jne L004c6210
            pop esi
            pop edi
            pop ebp
            pop ebx
            ret 4
    L004c625a:
            mov eax, dword ptr [esp + 0xc]
            pop ebp
            pop ebx
            ret 4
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
    L004c6270:
            push ebx
            push ebp
            mov ebp, ecx
            mov ebx, edx
            test ebp, ebp
            je L004c62ca
            mov eax, dword ptr [esp + 0xc]
            push edi
            push esi
    L004c6280:
            test eax, eax
            je L004c62b9
            mov ecx, 0x136
            mov esi, ebx
            mov edi, ebp
            add ebx, 0x4d8
            rep movsd
            mov ecx, dword ptr [ebp + 0x224]
            dec eax
            test ecx, ecx
            mov esi, eax
            je L004c62b9
            push eax
            mov edx, ebx
            call L004c6270
            sub esi, eax
            mov ecx, esi
            shl ecx, 5
            sub ecx, esi
            lea ecx, [ecx + ecx*4]
            lea ebx, [ebx + ecx*8]
    L004c62b9:
            mov ebp, dword ptr [ebp + 0x220]
            test ebp, ebp
            jne L004c6280
            pop esi
            pop edi
            pop ebp
            pop ebx
            ret 4
    L004c62ca:
            mov eax, dword ptr [esp + 0xc]
            pop ebp
            pop ebx
            ret 4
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
