/* Original assembly of SendNonCar. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00497f10
void C2_NAKED C2_HOOK_FASTCALL SendNonCar(tNon_car_spec* pNon_car, tU32 pPlayer_id) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebp, edx
            mov ecx, dword ptr [esi + 8]
            call GetHierarchyNetworkSize
            mov ebx, eax
            mov cl, 0x11
            lea edx, [ebx + 0x12]
            call NetStartBroadcastContents
            mov edi, eax
            test edi, edi
            je L00497fac
            xor eax, eax
            push 0x48
            mov ax, word ptr [esi + 0x80]
            mov dword ptr [edi + 8], ebp
            mov dword ptr [edi + 4], eax
            mov eax, dword ptr [esi + 0x100]
            mov ecx, eax
            mov edx, dword ptr [esi + 8]
            and ecx, 0xff00
            neg ecx
            sbb ecx, ecx
            neg ecx
            shl ecx, 1
            neg al
            sbb eax, eax
            neg eax
            or ecx, eax
            movzx ax, byte ptr [edx + 0xec]
            mov edx, dword ptr [esi + 0x10]
            shl ecx, 1
            or ecx, eax
            mov eax, dword ptr [edx + 0x14]
            shl ecx, 1
            xor edx, edx
            cmp byte ptr [eax + 3], 0x21
            sete dl
            or ecx, edx
            lea edx, [edi + 0x12]
            mov word ptr [edi + 0x10], cx
            mov ecx, dword ptr [esi + 8]
            call GetHierarchyNetworkStuff
            cmp eax, ebx
            je L00497fa5
            push offset gMatchFloat_00659c4c
            push 0x72
            call FatalError
            add esp, 8
    L00497fa5:
            mov ecx, edi
            call NetBroadcastContents
    L00497fac:
            pop edi
            pop esi
            pop ebp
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
            nop
            nop
            nop
    }
}
