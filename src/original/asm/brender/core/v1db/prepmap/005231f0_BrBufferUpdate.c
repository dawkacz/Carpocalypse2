/* Original assembly of BrBufferUpdate. prepmap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005231f0
void C2_NAKED C2_HOOK_STDCALL BrBufferUpdate(br_pixelmap* pm, br_token use, br_uint_16 flags) {
    __asm {
            sub esp, 0x18
            push esi
            mov esi, dword ptr [v1db+0xc]
            push edi
            xor edi, edi
            mov eax, 1
            cmp esi, edi
            mov dword ptr [esp + 8], 0x6f
            mov dword ptr [esp + 0xc], edi
            mov dword ptr [esp + 0x10], 0x6e
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], edi
            mov dword ptr [esp + 0x1c], edi
            je L0052326d
            mov ecx, dword ptr [esp + 0x2c]
            test ch, 0x80
            je L00523233
            mov dword ptr [esp + 0xc], eax
    L00523233:
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [edx + 0x40]
            lea ecx, [edx + 0x40]
            cmp eax, edi
            je L00523258
            mov ecx, dword ptr [eax]
            lea esi, [esp + 8]
            push esi
            push edx
            push eax
            call dword ptr [ecx + 0x44]
            add esp, 0xc
            pop edi
            pop esi
            add esp, 0x18
            ret 0xc
    L00523258:
            mov eax, dword ptr [esi]
            lea edi, [esp + 8]
            push edi
            push edx
            mov edx, dword ptr [esp + 0x30]
            push edx
            push ecx
            push esi
            call dword ptr [eax + 0x78]
            add esp, 0x14
    L0052326d:
            pop edi
            pop esi
            add esp, 0x18
            ret 0xc
    }
}
