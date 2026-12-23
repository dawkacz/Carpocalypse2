/* Original assembly of FUN_004cd9e0. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cd9e0
int C2_NAKED C2_HOOK_FASTCALL FUN_004cd9e0(tPedestrian* pPed, int pBoneIndex) {
    __asm {
    L004cd9e0:
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [ecx]
            mov ebx, edx
            push edi
            mov eax, dword ptr [esi]
            xor ebp, ebp
            xor edi, edi
            mov dword ptr [esp + 0x18], ecx
            mov eax, dword ptr [eax + 0x28]
            mov dword ptr [esp + 0x10], ebp
            mov dl, byte ptr [eax + 0x29]
            test dl, dl
            jbe L004cda54
            mov dword ptr [esp + 0x14], 0x58f2d8
    L004cda0b:
            mov edx, dword ptr [eax + 0x3c]
            movsx eax, byte ptr [edx + ebp + 0x28]
            cmp eax, ebx
            jne L004cda37
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 0xc]
            test dword ptr [eax], edx
            jne L004cda37
            mov edx, edi
            call L004cd9e0
            mov ecx, dword ptr [esp + 0x10]
            add ecx, eax
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [esp + 0x18]
    L004cda37:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi]
            add eax, 4
            inc edi
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [edx + 0x28]
            xor edx, edx
            add ebp, 0x34
            mov dl, byte ptr [eax + 0x29]
            cmp edi, edx
            jl L004cda0b
    L004cda54:
            mov eax, dword ptr [ecx + 0xc]
            mov cl, byte ptr [gPed_dismember_spurting_member_count]
            mov byte ptr [eax + ebx + 0x23], cl
            mov eax, dword ptr [gExploding_pedestrians]
            test eax, eax
            je L004cdb72
            push 0x40400000
            call SRandomPosNeg
            fstp dword ptr [esp + 0x1c]
            push 0x40400000
            push 0
            call SRandomBetween
            fstp dword ptr [esp + 0x20]
            push 0x40400000
            call SRandomPosNeg
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esi + 0xd8]
            fadd dword ptr [esp + 0x1c]
            push 0x41a00000
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0xdc]
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esi + 0xe0]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            call SRandomPosNeg
            fstp dword ptr [esp + 0x28]
            push 0x41a00000
            call SRandomPosNeg
            fstp dword ptr [esp + 0x2c]
            push 0x41a00000
            call SRandomPosNeg
            lea edx, [esp + 0x28]
            lea eax, [esp + 0x1c]
            fstp dword ptr [esp + 0x30]
            movsx edi, byte ptr [esi + 6]
            push edx
            push eax
            mov edx, ebx
            mov ecx, esi
            call MakeCharacterBonePhysicworthy
            mov ebp, eax
            test ebp, ebp
            je L004cdb62
            mov al, byte ptr [esi + 6]
            test al, al
            jl L004cdb62
            mov ecx, dword ptr [esi + 0xe4]
            push eax
            push edi
            mov dl, bl
            call FUN_004c8bf0
            mov edx, dword ptr [esi]
            lea eax, [ebx*4]
            movsx ecx, byte ptr [esi + 4]
            mov edx, dword ptr [edx + 0x28]
            mov edx, dword ptr [edx + 0x30]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov ecx, dword ptr [ecx + eax]
            mov edx, dword ptr [ecx + 0xc]
            test edx, edx
            jne L004cdb62
            test ebx, ebx
            je L004cdb53
            mov edx, dword ptr [eax + gPow2_array]
            mov eax, dword ptr [esi + 0xc]
            test edx, eax
            je L004cdb62
    L004cdb53:
            mov eax, dword ptr [gNon_track_actor]
            push ecx
            push eax
            call BrActorAdd
            add esp, 8
    L004cdb62:
            mov ecx, dword ptr [esp + 0x10]
            lea eax, [ebp + ecx]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L004cdb72:
            movsx edi, byte ptr [esi + 6]
            push 0
            push 0
            mov edx, ebx
            mov ecx, esi
            call MakeCharacterBonePhysicworthy
            mov ebp, eax
            test ebp, ebp
            je L004cdbe1
            mov al, byte ptr [esi + 6]
            test al, al
            jl L004cdbe1
            mov ecx, dword ptr [esi + 0xe4]
            push eax
            push edi
            mov dl, bl
            call FUN_004c8bf0
            mov ecx, dword ptr [esi]
            lea eax, [ebx*4]
            movsx edx, byte ptr [esi + 4]
            mov ecx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [ecx + 0x30]
            mov edx, dword ptr [ecx + edx*8 + 4]
            mov ecx, dword ptr [edx + eax]
            mov edx, dword ptr [ecx + 0xc]
            test edx, edx
            jne L004cdbe1
            test ebx, ebx
            je L004cdbd1
            mov eax, dword ptr [eax + gPow2_array]
            mov edx, dword ptr [esi + 0xc]
            test eax, edx
            je L004cdbe1
    L004cdbd1:
            push ecx
            mov ecx, dword ptr [gNon_track_actor]
            push ecx
            call BrActorAdd
            add esp, 8
    L004cdbe1:
            mov edx, dword ptr [esp + 0x10]
            pop edi
            pop esi
            lea eax, [ebp + edx]
            pop ebp
            pop ebx
            add esp, 0x24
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
