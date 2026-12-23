/* Original assembly of QuickHingeGen. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bd9e0
static int C2_NAKED C2_HOOK_FASTCALL QuickHingeGen(tPhysics_object* pObject, tPhysics_object** ppPartner_list, tCollision_contact* pContacts, int pCount, tWorld_callbacks* pCallbacks, tPhysics_object* pHead) {
    __asm {
    L004bd9e0:
            sub esp, 8
            push ebx
            push ebp
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            mov dword ptr [gReduced_object_list], esi
            mov dword ptr [esp + 0x10], esi
            fld dword ptr [edi + 0x1b4]
            fld dword ptr [edi + 0x1b8]
            fld dword ptr [edi + 0x1bc]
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
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L004bda4a
            mov dword ptr [gINT_006940ac], 1
            xor ebx, ebx
            jmp L004bda52
    L004bda4a:
            xor ebx, ebx
            mov dword ptr [gINT_006940ac], ebx
    L004bda52:
            mov edx, dword ptr [esp + 0x24]
            mov ecx, edi
            call GetFacesInBox
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [gReduced_object_list], ebx
            mov dword ptr [gINT_006940ac], ebx
            mov ebx, dword ptr [esp + 0x20]
            push ebx
            mov ecx, edi
            call CollectPlacementFaces
            mov ebp, eax
            test ebp, ebp
            je L004bdb30
            cmp dword ptr [edi + 0xf0], 2
            jne L004bdb26
            mov ecx, dword ptr [edi + 0x228]
            lea eax, [edi + 0x228]
            test ecx, ecx
            mov esi, edi
            je L004bdac3
    L004bdaa2:
            mov ecx, dword ptr [esi + 0x188]
            test ecx, ecx
            je L004bdac3
            cmp dword ptr [ecx], 0
            je L004bdac3
            mov esi, dword ptr [eax]
            mov ecx, dword ptr [esi + 0x228]
            lea eax, [esi + 0x228]
            test ecx, ecx
            jne L004bdaa2
    L004bdac3:
            mov ebx, dword ptr [esi + 0x224]
            mov dword ptr [esi + 0xf0], 0
            test ebx, ebx
            je L004bdaea
    L004bdad7:
            xor edx, edx
            mov ecx, ebx
            call SetFieldF0Tree
            mov ebx, dword ptr [ebx + 0x220]
            test ebx, ebx
            jne L004bdad7
    L004bdaea:
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L004bdaff
            mov eax, dword ptr [eax + 0x1c]
            test eax, eax
            je L004bdaff
            xor edx, edx
            mov ecx, esi
            call eax
    L004bdaff:
            mov eax, dword ptr [esi + 0x224]
            test eax, eax
            jne L004bdb13
            mov eax, dword ptr [esi + 0x18c]
            test eax, eax
            je L004bdb26
    L004bdb13:
            mov eax, dword ptr [esi + 0x218]
            test eax, eax
            jne L004bdb26
            push 0
            mov ecx, esi
            call MoveJointedObject
    L004bdb26:
            mov ebx, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x10]
            add ebx, ebp
    L004bdb30:
            mov ebp, dword ptr [esi]
            mov dword ptr [esp + 0x20], ebx
            test ebp, ebp
            je L004bdd0b
    L004bdb3e:
            cmp ebp, edi
            je L004bdcfd
            mov al, byte ptr [edi + 0x1dc]
            test al, al
            je L004bdb60
            cmp byte ptr [ebp + 0x1dc], al
            jne L004bdb60
            cmp ebp, edi
            jbe L004bdcfd
    L004bdb60:
            cmp dword ptr [edi + 0x228], ebp
            je L004bdcfd
            cmp dword ptr [ebp + 0x228], edi
            je L004bdcfd
            mov eax, dword ptr [ebp + 0x1a4]
            mov ecx, dword ptr [edi + 0x1a0]
            test eax, ecx
            jne L004bdbae
            mov ecx, dword ptr [ebp + 0x1a0]
            mov eax, dword ptr [edi + 0x1a4]
            test ecx, eax
            jne L004bdbae
            test byte ptr [edi + 0x19c], 4
            jne L004bdbae
            test byte ptr [ebp + 0x19c], 4
            jne L004bdbae
            xor eax, eax
            jmp L004bdbb3
    L004bdbae:
            mov eax, 1
    L004bdbb3:
            test eax, eax
            jne L004bdcfd
            mov edx, dword ptr [esp + 0x1c]
            push ebx
            push edx
            mov edx, ebp
            mov ecx, edi
            call FUN_00425ca0
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            je L004bdcfd
            mov eax, dword ptr [edi + 0xf0]
            mov ebx, 2
            cmp eax, ebx
            jne L004bdc55
            mov eax, dword ptr [edi + 0x228]
            mov esi, edi
            test eax, eax
            je L004bdc10
    L004bdbf1:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004bdc10
            cmp dword ptr [eax], 0
            je L004bdc10
            mov esi, dword ptr [esi + 0x228]
            mov eax, dword ptr [esi + 0x228]
            test eax, eax
            jne L004bdbf1
    L004bdc10:
            xor edx, edx
            mov ecx, esi
            call SetFieldF0Tree
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L004bdc2e
            mov eax, dword ptr [eax + 0x1c]
            test eax, eax
            je L004bdc2e
            mov edx, ebp
            mov ecx, esi
            call eax
    L004bdc2e:
            mov eax, dword ptr [esi + 0x224]
            test eax, eax
            jne L004bdc42
            mov eax, dword ptr [esi + 0x18c]
            test eax, eax
            je L004bdc55
    L004bdc42:
            mov eax, dword ptr [esi + 0x218]
            test eax, eax
            jne L004bdc55
            push 0
            mov ecx, esi
            call MoveJointedObject
    L004bdc55:
            cmp dword ptr [ebp + 0xf0], ebx
            jne L004bdccd
            mov eax, dword ptr [ebp + 0x228]
            mov esi, ebp
            test eax, eax
            je L004bdc88
    L004bdc69:
            mov eax, dword ptr [esi + 0x188]
            test eax, eax
            je L004bdc88
            cmp dword ptr [eax], 0
            je L004bdc88
            mov esi, dword ptr [esi + 0x228]
            mov eax, dword ptr [esi + 0x228]
            test eax, eax
            jne L004bdc69
    L004bdc88:
            xor edx, edx
            mov ecx, esi
            call SetFieldF0Tree
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L004bdca6
            mov eax, dword ptr [eax + 0x1c]
            test eax, eax
            je L004bdca6
            mov edx, edi
            mov ecx, esi
            call eax
    L004bdca6:
            mov eax, dword ptr [esi + 0x224]
            test eax, eax
            jne L004bdcba
            mov eax, dword ptr [esi + 0x18c]
            test eax, eax
            je L004bdccd
    L004bdcba:
            mov eax, dword ptr [esi + 0x218]
            test eax, eax
            jne L004bdccd
            push 0
            mov ecx, esi
            call MoveJointedObject
    L004bdccd:
            mov al, byte ptr [ebp + 0xec]
            test al, al
            je L004bdce2
            mov edx, dword ptr [esp + 0x28]
            mov ecx, ebp
            call FUN_004be0e0
    L004bdce2:
            mov edx, ebp
            mov ecx, edi
            call FUN_004bddd0
            mov ebx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x10]
            add ebx, eax
            mov dword ptr [esp + 0x20], ebx
    L004bdcfd:
            mov ebp, dword ptr [ebp + 0x234]
            test ebp, ebp
            jne L004bdb3e
    L004bdd0b:
            mov dword ptr [esp + 0x20], ebx
            mov ebx, dword ptr [edi + 0x224]
            test ebx, ebx
            je L004bddb4
            jmp L004bdd23
    L004bdd1f:
            mov esi, dword ptr [esp + 0x10]
    L004bdd23:
            mov eax, dword ptr [ebx + 0x188]
            test eax, eax
            je L004bdda6
            cmp dword ptr [eax], 0
            je L004bdda6
            mov edi, esi
            mov esi, dword ptr [esi]
            test esi, esi
            lea ebp, [esp + 0x14]
            je L004bdd78
    L004bdd3e:
            cmp esi, ebx
            je L004bdd5f
            lea edx, [esi + 0x10c]
            lea ecx, [ebx + 0x10c]
            call BoundsOverlapTest__finteray
            test eax, eax
            jne L004bdd5f
            lea edi, [esi + 0x234]
            jmp L004bdd72
    L004bdd5f:
            mov ecx, dword ptr [esi + 0x234]
            lea eax, [esi + 0x234]
            mov dword ptr [edi], ecx
            mov dword ptr [ebp], esi
            mov ebp, eax
    L004bdd72:
            mov esi, dword ptr [edi]
            test esi, esi
            jne L004bdd3e
    L004bdd78:
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [ebp], 0
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [edi], edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            push edx
            push eax
            mov edx, edi
            mov ecx, ebx
            call L004bd9e0
            mov dword ptr [esp + 0x20], eax
    L004bdda6:
            mov ebx, dword ptr [ebx + 0x220]
            test ebx, ebx
            jne L004bdd1f
    L004bddb4:
            mov eax, dword ptr [esp + 0x20]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x10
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
