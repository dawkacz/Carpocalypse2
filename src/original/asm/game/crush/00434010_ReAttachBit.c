/* Original assembly of ReAttachBit. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00434010
void C2_NAKED C2_HOOK_FASTCALL ReAttachBit(tCar_spec* pCar, br_actor* pParent_actor, br_actor* pActor, tPhysics_object* pObject) {
    __asm {
            sub esp, 0x10
            push ebx
            push edi
            mov edi, dword ptr [esp + 0x1c]
            xor ebx, ebx
            mov dword ptr [esp + 8], edx
            mov dword ptr [esp + 0xc], ecx
            mov eax, dword ptr [edi + 0x60]
            cmp eax, ebx
            mov dword ptr [esp + 0x14], eax
            je L00434318
            mov eax, dword ptr [eax + 8]
            cmp eax, ebx
            mov dword ptr [esp + 0x10], eax
            je L00434318
            mov eax, dword ptr [eax + 0x34]
            cmp eax, ebx
            mov dword ptr [esp + 0x1c], eax
            je L00434318
            cmp dword ptr [eax + 0x28], ebx
            je L00434318
            push esi
            mov esi, dword ptr [ecx + 0x18d4]
            push ebp
            mov ebp, dword ptr [edi + 0x5c]
            cmp ebp, ebx
            je L0043414b
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [edi + 0x5c], ebx
            cmp ecx, ebx
            mov dword ptr [ebp + 0xc], ebx
            je L004340ea
            call PHILRemoveFromParentChain
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [ecx + 0x188]
            cmp eax, ebx
            je L00434095
            mov dword ptr [eax], ebx
            mov dword ptr [ecx + 0x188], ebx
    L00434095:
            mov eax, dword ptr [esp + 0x24]
            cmp dword ptr [eax + 0x24], 4
            jne L0043414b
            mov edx, eax
            mov ecx, dword ptr [ecx + 0x20]
            mov eax, dword ptr [edx + 0x78]
            mov ebp, eax
            shl ebp, 3
            sub ebp, eax
            mov eax, dword ptr [esi + 4]
            mov eax, dword ptr [eax + ebp*4]
            mov ebp, dword ptr [esp + 0x28]
            mov dword ptr [ebp + 0x20], eax
            mov eax, dword ptr [edx + 0x78]
            mov ebp, eax
            shl ebp, 3
            sub ebp, eax
            mov eax, dword ptr [esi + 4]
            mov dword ptr [eax + ebp*4], ecx
            mov eax, dword ptr [edx + 0x78]
            mov edx, dword ptr [esi + 4]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            mov dword ptr [edx + ecx*4 + 8], ebx
            mov eax, dword ptr [esi + 8]
            or al, 1
            mov dword ptr [esi + 8], eax
            jmp L0043414b
    L004340ea:
            xor ecx, ecx
            mov edx, edi
            mov cx, word ptr [ebp + 0x80]
            call PHILSendDetachBit
            mov edx, dword ptr [gNum_active_non_cars]
            xor eax, eax
            cmp edx, ebx
            jle L00434117
            mov ecx, offset gActive_non_car_list
    L0043410b:
            cmp dword ptr [ecx], ebp
            je L00434117
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L0043410b
    L00434117:
            cmp eax, edx
            je L0043413a
            dec edx
            cmp eax, edx
            mov dword ptr [gNum_active_non_cars], edx
            jge L0043413a
            lea ecx, [eax*4 + gActive_non_car_list]
            sub edx, eax
    L0043412f:
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [ecx], eax
            add ecx, 4
            dec edx
            jne L0043412f
    L0043413a:
            mov ecx, dword ptr [ebp + 0x10]
            mov dword ptr [ebp + 0xc], ebx
            mov dword ptr [ecx + 0x5c], ebx
            mov ecx, dword ptr [ebp + 8]
            call PHILRemoveObject
    L0043414b:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, edi
            call FUN_004c86b0
            mov eax, dword ptr [edi + 0xc]
            cmp eax, ebx
            push edi
            je L0043416a
            mov edx, dword ptr [esp + 0x14]
            push edx
            call BrActorRelink_library
            jmp L00434174
    L0043416a:
            mov eax, dword ptr [esp + 0x14]
            push eax
            call BrActorAdd
    L00434174:
            mov ecx, dword ptr [esp + 0x20]
            add esp, 8
            mov esi, dword ptr [ecx + 0x30]
            cmp esi, ebx
            je L00434263
            cmp byte ptr [esi + 0x20], bl
            jne L00434263
            xor eax, eax
            lea ebp, [edi + 0x2c]
            mov ax, word ptr [esi + 0xa]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [edi + 0x60]
            mov ecx, dword ptr [eax]
            push ecx
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + edx*8 + 8]
            lea eax, [eax + edx*8]
            fchs
            fstp dword ptr [esp]
            fld dword ptr [eax + 4]
            fchs
            push ecx
            fstp dword ptr [esp]
            fld dword ptr [eax]
            fchs
            push ecx
            fstp dword ptr [esp]
            push ebp
            call BrMatrix34Translate
            mov ecx, dword ptr [esp + 0x20]
            xor eax, eax
            mov ax, word ptr [esi + 0xc]
            add esp, 0x10
            mov edx, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [edx]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ecx + 8]
            mov ecx, dword ptr [eax + edx*8 + 8]
            push ecx
            lea eax, [eax + edx*8]
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [eax]
            push edx
            push eax
            push ebp
            call BrMatrix34PostTranslate
            mov dx, word ptr [esi + 4]
            add esp, 0x10
            neg dx
            mov ecx, edi
            call PipeSingleFlap
            mov word ptr [esi + 4], bx
            mov ecx, dword ptr [gCount_toggled_doors]
            cmp ecx, 0x10
            je L00434257
            xor eax, eax
            cmp ecx, ebx
            jle L0043422b
            mov edx, offset gToggled_doors
    L0043421f:
            cmp dword ptr [edx], edi
            je L00434257
            inc eax
            add edx, 0x10
            cmp eax, ecx
            jl L0043421f
    L0043422b:
            mov edx, dword ptr [esp + 0x14]
            mov eax, ecx
            shl eax, 4
            inc ecx
            mov dword ptr [eax + gToggled_doors], edi
            mov dword ptr [eax + gToggled_doors+0x4], edx
            mov dword ptr [eax + gToggled_doors+0x8], 1
            mov dword ptr [eax + gToggled_doors+0xc], ebx
            mov dword ptr [gCount_toggled_doors], ecx
    L00434257:
            push ebx
            push edi
            call FUN_00434320
            add esp, 8
            jmp L0043427c
    L00434263:
            lea eax, [edi + 0x2c]
            push eax
            call BrMatrix34Identity
            add esp, 4
            mov ecx, edi
            call PipeSingleIdentity
            cmp esi, ebx
            je L0043427c
            mov byte ptr [esi], bl
    L0043427c:
            mov esi, dword ptr [esp + 0x1c]
            mov ecx, 1
            mov edx, dword ptr [esi]
            call PipeSingleDSModel
            mov ecx, dword ptr [esi]
            mov dword ptr [edi + 0x18], ecx
            mov eax, dword ptr [gProgram_state+0x28]
            cmp eax, ebx
            je L004342de
            cmp dword ptr [esp + 0x28], ebx
            jne L004342de
            push 0x10000
            mov edx, 0x12000
            mov ecx, 0xe000
            call IRandomBetween
            mov edx, dword ptr [esp + 0x18]
            push eax
            push 0xff
            mov eax, dword ptr [edx + 8]
            push 1
            push offset gZero_v__car
            mov edx, 0x1483
            mov ecx, dword ptr [eax]
            add ecx, 0x50
            push ecx
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
    L004342de:
            cmp dword ptr [esi + 0xc], ebx
            je L0043430f
            push 3
            mov edx, edi
            mov ecx, 1
            call PipeSingleGrooveOnOff
            mov edx, 3
            mov ecx, edi
            call EnableGroovidelic
            mov edx, 1
            mov ecx, edi
            call PipeSingleTransformType
            mov word ptr [edi + 0x28], 1
    L0043430f:
            mov edx, dword ptr [esp + 0x24]
            pop ebp
            pop esi
            mov dword ptr [edx + 0x28], ebx
    L00434318:
            pop edi
            pop ebx
            add esp, 0x10
            ret 8
    }
}
