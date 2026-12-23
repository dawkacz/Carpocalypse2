/* Original assembly of DoNetSmash. smash.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6130
void C2_NAKED C2_HOOK_FASTCALL DoNetSmash(tQueued_net_smash* pSmash) {
    __asm {
            sub esp, 0x6c0
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x18], esi
            mov ecx, dword ptr [esi + 8]
            cmp ecx, -1
            je L004f619c
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004f6170
            cmp ecx, dword ptr [gNumber_of_net_players]
            jge L004f616c
            lea eax, [ecx + ecx*2]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, ecx
            mov eax, dword ptr [eax*4 + gNet_players+0xc8]
            jmp L004f618f
    L004f616c:
            xor eax, eax
            jmp L004f618f
    L004f6170:
            test ecx, 0xffffff00
            jne L004f617f
            mov eax, offset gProgram_state+0xac
            jmp L004f618f
    L004f617f:
            mov edx, ecx
            and edx, 0xff
            sar ecx, 8
            call GetCarSpec
    L004f618f:
            test eax, eax
            je L004f619c
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x10], ecx
            jmp L004f61a4
    L004f619c:
            mov dword ptr [esp + 0x10], 0
    L004f61a4:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L004f62d1
            lea eax, [esp + 0x60]
            lea edx, [esp + 0x60]
            push eax
            mov dword ptr [esp + 0x20], edx
            call BrMatrix34Identity
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 0x14]
            lea eax, [esi + 0x10]
            mov dword ptr [esp + 0x88], ecx
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esi + 0x18]
            add esp, 4
            lea ecx, [esp + 0x1c]
            mov dword ptr [esp + 0x88], edx
            mov dword ptr [esp + 0x8c], eax
            mov dword ptr [esp + 0x20], 0xbd4ccccd
            mov dword ptr [esp + 0x24], 0xbd4ccccd
            mov dword ptr [esp + 0x28], 0xbd4ccccd
            mov dword ptr [esp + 0x2c], 0x3d4ccccd
            mov dword ptr [esp + 0x30], 0x3d4ccccd
            mov dword ptr [esp + 0x34], 0x3d4ccccd
            call FillInBounds
            lea edx, [esp + 0x90]
            lea ecx, [esp + 0x1c]
            push offset gWorld_callbacks
            push 0x14
            call FindFacesInBox
            mov ebp, eax
            xor edi, edi
            test ebp, ebp
            lea ebx, [esp + 0x90]
            jle L004f62d1
            lea esi, [esp + 0xa0]
    L004f6254:
            mov eax, dword ptr [esi + 0x34]
            lea ecx, [esi + 0xc]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            lea edx, [esi - 0xc]
            push esi
            push edx
            push eax
            lea edx, [esi + 0x24]
            call FUN_004f0d50
            test eax, eax
            jne L004f6287
            inc edi
            add ebx, 0x50
            add esi, 0x50
            cmp edi, ebp
            jl L004f6254
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c0
            ret
    L004f6287:
            mov eax, dword ptr [esp + 0x18]
            push 1
            mov ecx, dword ptr [eax + 0x34]
            and ecx, 1
            mov dword ptr [gINT_006a8294], ecx
            mov edx, dword ptr [eax + 0x34]
            shr edx, 1
            and edx, 1
            lea ecx, [eax + 0x28]
            push edx
            lea edx, [eax + 0x1c]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [eax + 0xc]
            push ecx
            mov ecx, dword ptr [esp + 0x24]
            push edx
            mov edx, ebx
            call SmashEnvironment
            xor ecx, ecx
            fstp st(0)
            call FlushSmashQueue
            mov dword ptr [gINT_006a8294], 0
    L004f62d1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c0
            ret
            nop
            nop
            nop
            nop
    }
}
