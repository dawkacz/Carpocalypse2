/* Original assembly of BashObject. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f52f0
float C2_NAKED C2_HOOK_FASTCALL BashObject(tPhysics_object* pObject, br_actor* pActor, float pArg3, br_vector3 *pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg7, int pArg8) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            mov dword ptr [esp + 0x14], ecx
            cmp edx, edi
            mov dword ptr [esp + 0x18], 0xbf800000
            mov dword ptr [esp + 0x10], edi
            je L004f53c3
            mov eax, dword ptr [edx + 0x14]
            cmp eax, edi
            je L004f53c3
            cmp byte ptr [eax], 0x26
            jne L004f53c3
            movsx ecx, byte ptr [eax + 1]
            movsx esi, byte ptr [eax + 2]
            lea ecx, [ecx + ecx*4]
            lea ecx, [esi + ecx*2]
            mov ecx, dword ptr [ecx*4 + gSmashable_triggers_by_identifier]
            cmp ecx, edi
            je L004f53c3
            mov esi, dword ptr [esp + 0x30]
            mov bl, 0x21
            cmp esi, edi
            jne L004f536a
            test byte ptr [ecx + 5], 1
            je L004f5357
            cmp byte ptr [eax + 3], bl
            jne L004f5370
    L004f5357:
            cmp esi, edi
            jne L004f536a
            test byte ptr [ecx + 5], 4
            je L004f5366
            cmp byte ptr [eax + 3], bl
            je L004f5370
    L004f5366:
            cmp esi, edi
            je L004f53c3
    L004f536a:
            test byte ptr [ecx + 5], 2
            je L004f53c3
    L004f5370:
            mov eax, dword ptr [esp + 0x34]
            mov esi, dword ptr [esp + 0x2c]
            mov ebx, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x20]
            push eax
            lea eax, [esp + 0x14]
            mov dword ptr [gINT_006a3334], edi
            mov edi, dword ptr [esp + 0x2c]
            push eax
            push esi
            push edi
            push ebx
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x30]
            call ApplySmashTriggerEffect
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x18]
            test eax, eax
            je L004f53c3
            mov eax, dword ptr [esp + 0x34]
            test eax, eax
            jne L004f53c3
            mov ecx, dword ptr [esp + 0x14]
            push 1
            push esi
            push edi
            push ebx
            push ebp
            xor edx, edx
            call ApplySmashTriggerNumber
    L004f53c3:
            fld dword ptr [esp + 0x18]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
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
