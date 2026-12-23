/* Original assembly of _M_br_soft_renderer_partSetMany. rndstate.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005418f0
br_error C2_NAKED C2_HOOK_CDECL _M_br_soft_renderer_partSetMany(br_soft_renderer* self, br_token part, br_int_32 index, br_token_value* tv, br_int_32* pcount) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0x10]
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            push ebx
            lea eax, [esp + 0x18]
            push ebp
            lea edi, [esi + 0x10]
            push eax
            push esi
            mov dword ptr [esp + 0x24], edi
            call FindStateTemplate
            test eax, eax
            mov dword ptr [esp + 0x1c], 0
            je L00541957
            mov ecx, dword ptr [esp + 0x20]
            push eax
            mov eax, dword ptr [esp + 0x28]
            lea edx, [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            push eax
            push ecx
            call BrTokenValueSetMany
            mov esi, eax
            mov eax, dword ptr [esp + 0x30]
            add esp, 0x14
            test eax, eax
            je L005419b8
            push eax
            push ebx
            push ebp
            push edi
            call TemplateActions
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00541957:
            mov eax, dword ptr [esi + 0x794]
            lea edi, [esi + 0x794]
            test eax, eax
            jne L00541987
            mov eax, dword ptr [esi + 0x7a0]
            push edi
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0x6c]
            add esp, 8
            test eax, eax
            jne L005419ba
            mov eax, dword ptr [edi]
            push eax
            push esi
            call BrResAdd
            add esp, 8
    L00541987:
            xor eax, eax
            test eax, eax
            jne L005419ba
            lea edx, [esp + 0x18]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [edi]
            push edx
            mov edx, dword ptr [esp + 0x24]
            mov ecx, dword ptr [eax]
            push edx
            push ebx
            push ebp
            push eax
            call dword ptr [ecx + 0x48]
            mov esi, eax
            mov eax, dword ptr [esp + 0x38]
            add esp, 0x14
            test eax, eax
            je L005419b8
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [eax], ecx
    L005419b8:
            mov eax, esi
    L005419ba:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            nop
    }
}
