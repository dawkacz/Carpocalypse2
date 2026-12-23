/* Original assembly of NapalmPedestrianNearCar. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ce560
int C2_NAKED C2_HOOK_FASTCALL NapalmPedestrianNearCar(tCar_spec* car) {
    __asm {
            sub esp, 0x324
            push ebx
            mov ebx, ecx
            push ebp
            xor ebp, ebp
            mov eax, dword ptr [ebx + 8]
            push esi
            push edi
            mov eax, dword ptr [eax + 0x258]
            cmp eax, ebp
            je L004ce592
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            jne L004ce751
    L004ce592:
            xor esi, esi
            xor ecx, ecx
            mov eax, offset gNapalm_bolts
    L004ce59b:
            cmp dword ptr [eax], ebp
            je L004ce5ac
            add eax, 0x6c
            inc ecx
            cmp eax, offset gPed_severing_chance
            jl L004ce59b
            jmp L004ce5b9
    L004ce5ac:
            lea eax, [ecx + ecx*2]
            lea ecx, [eax + eax*8]
            lea esi, [ecx*4 + gNapalm_bolts]
    L004ce5b9:
            cmp esi, ebp
            je L004ce751
            lea edx, [esp + 0x10]
            push offset AddPedToDistanceList
            push edx
            push 1
            mov edx, 1
            push ebp
            mov ecx, ebx
            mov dword ptr [esp + 0x20], ebp
            call DoToPeds
            test eax, eax
            je L004ce684
            mov eax, dword ptr [esp + 0x10]
            push offset ComparePedestrianDistances
            push 8
            lea ecx, [esp + 0x1c]
            push eax
            push ecx
            call qsort
            mov eax, dword ptr [esp + 0x20]
            add esp, 0x10
            cmp eax, ebp
            jle L004ce684
            lea edi, [esp + 0x18]
    L004ce60b:
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [edx]
            test byte ptr [ecx + 0x14], 1
            je L004ce627
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004ce62c
    L004ce627:
            call GetRootObject
    L004ce62c:
            mov ecx, dword ptr [eax + 0x258]
            test ecx, ecx
            je L004ce75e
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [edx]
            test byte ptr [ecx + 0x14], 1
            je L004ce656
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004ce65b
    L004ce656:
            call GetRootObject
    L004ce65b:
            mov edx, dword ptr [eax + 0x258]
            fld dword ptr [edx + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            je L004ce75e
            mov eax, dword ptr [esp + 0x10]
            inc ebp
            add edi, 8
            cmp ebp, eax
            jl L004ce60b
    L004ce684:
            xor edi, edi
    L004ce686:
            test edi, edi
            je L004ce751
            mov ecx, offset gNapalm_bolts
            mov eax, 0x4bda12f7
            sub ecx, esi
            imul ecx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            lea ecx, [edx + eax - 1]
            mov edx, dword ptr [edi + 0xc]
            mov dword ptr [edx + 0x98], ecx
            call GetTotalTime
            xor ecx, ecx
            mov dword ptr [esi + 0x28], eax
            mov dword ptr [esi + 0x24], ecx
            mov dword ptr [esi + 0x20], 1
            mov dword ptr [esi], edi
            mov dword ptr [esi + 0x68], ebx
            lea eax, [ebx + 0x4c]
            mov dword ptr [esi + 0x2c], ecx
            mov dword ptr [esi + 0x30], ecx
            mov dword ptr [esi + 0x34], ecx
            mov edx, dword ptr [esi + 4]
            mov edi, dword ptr [eax]
            cmp ebx, ecx
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [esi + 4]
            mov edi, dword ptr [ebx + 0x50]
            mov dword ptr [edx + 0x54], edi
            mov edx, dword ptr [esi + 4]
            mov esi, dword ptr [ebx + 0x54]
            mov dword ptr [edx + 0x58], esi
            je L004ce71a
            cmp dword ptr [ebx + 0xc], 8
            jne L004ce71a
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0xe75
            call DRS3StartSound
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x324
            ret
    L004ce71a:
            mov ecx, dword ptr [gXXX_outlet]
            push 0x10000
            push 0x10000
            push 0xff
            push 1
            push offset gZero_v__car
            push eax
            mov edx, 0xe75
            call DRS3StartSound3D
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x324
            ret
    L004ce751:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x324
            ret
    L004ce75e:
            mov edi, dword ptr [esp + ebp*8 + 0x18]
            jmp L004ce686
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
