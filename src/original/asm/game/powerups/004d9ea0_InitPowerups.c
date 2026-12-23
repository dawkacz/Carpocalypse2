/* Original assembly of InitPowerups. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d9ea0
void C2_NAKED C2_HOOK_FASTCALL InitPowerups(void) {
    __asm {
            sub esp, 0x108
            push ebx
            push ebp
            push esi
            push edi
            mov ecx, offset gMatchString_0065ec3c
            call LoadPixelmap
            mov ebx, eax
            test ebx, ebx
            mov dword ptr [esp + 0x10], ebx
            jne L004d9ecd
            push offset gMatchString_0065ec3c
            push 0x75
            call FatalError
            add esp, 8
    L004d9ecd:
            push ebx
            call BrMapAdd
            add esp, 4
            mov ebp, offset gRepulse_links+0xc
            jmp L004d9ee1
    L004d9edd:
            mov ebx, dword ptr [esp + 0x10]
    L004d9ee1:
            push 0
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [ebp], eax
            push 0x64
            push 0x66
            push 0
            call BrModelAllocate
            add esp, 0xc
            mov esi, eax
            or byte ptr [esi + 0x20], 0x80
            push 0x676920
            call BrMaterialAllocate
            mov edi, eax
            add esp, 4
            mov eax, dword ptr [edi + 0x20]
            push edi
            and al, 0xfe
            or ah, 0x10
            mov dword ptr [edi + 0x40], ebx
            mov dword ptr [edi + 0x20], eax
            call BrMaterialAdd
            add esp, 4
            mov edx, 0x64
            mov ecx, edi
            call BlendifyMaterial
            push 0x7fff
            push edi
            call BrMaterialUpdate
            mov dx, word ptr [esi + 0x12]
            mov ecx, dword ptr [esi + 0xc]
            and edx, 0xfffe
            add esp, 8
            xor eax, eax
            test dx, dx
            jbe L004d9f84
    L004d9f58:
            lea edx, [eax + 1]
            mov dword ptr [ecx + 8], edi
            mov word ptr [ecx], ax
            mov word ptr [ecx + 2], dx
            mov dx, word ptr [esi + 0x10]
            add ecx, 0x28
            shr dx, 1
            lea edx, [edx + eax + 1]
            inc eax
            mov word ptr [ecx - 0x24], dx
            xor edx, edx
            mov dx, word ptr [esi + 0x12]
            shr edx, 1
            cmp eax, edx
            jl L004d9f58
    L004d9f84:
            xor edx, edx
            mov ebx, dword ptr [esi + 0xc]
            mov dx, word ptr [esi + 0x12]
            mov eax, edx
            shr eax, 1
            cmp eax, edx
            lea ecx, [eax + eax*4]
            lea ecx, [ebx + ecx*8]
            jge L004d9fc9
    L004d9f9b:
            lea edx, [eax + 1]
            mov dword ptr [ecx + 8], edi
            mov word ptr [ecx], dx
            lea edx, [eax + 2]
            mov word ptr [ecx + 2], dx
            mov dx, word ptr [esi + 0x10]
            shr dx, 1
            mov ebx, eax
            add ecx, 0x28
            sub ebx, edx
            xor edx, edx
            inc ebx
            inc eax
            mov word ptr [ecx - 0x24], bx
            mov dx, word ptr [esi + 0x12]
            cmp eax, edx
            jl L004d9f9b
    L004d9fc9:
            mov dx, word ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 8]
            and edx, 0xfffe
            xor eax, eax
            test dx, dx
            jbe L004da006
            add ecx, 0x10
    L004d9fe0:
            mov edx, eax
            mov dword ptr [ecx], 0
            and edx, 1
            inc eax
            mov dword ptr [esp + 0x14], edx
            xor edx, edx
            fild dword ptr [esp + 0x14]
            add ecx, 0x28
            fstp dword ptr [ecx - 0x2c]
            mov dx, word ptr [esi + 0x10]
            shr edx, 1
            cmp eax, edx
            jl L004d9fe0
    L004da006:
            mov ebx, dword ptr [esi + 8]
            xor edx, edx
            mov dx, word ptr [esi + 0x12]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x10]
            shr edx, 1
            mov eax, ecx
            shr eax, 1
            lea edx, [edx + edx*4]
            cmp eax, ecx
            lea edx, [ebx + edx*8]
            jge L004da04c
            lea ecx, [edx + 0x10]
    L004da028:
            mov edx, eax
            mov dword ptr [ecx], 0x3f800000
            and edx, 1
            inc eax
            mov dword ptr [esp + 0x14], edx
            xor edx, edx
            fild dword ptr [esp + 0x14]
            add ecx, 0x28
            fstp dword ptr [ecx - 0x2c]
            mov dx, word ptr [esi + 0x10]
            cmp eax, edx
            jl L004da028
    L004da04c:
            mov eax, dword ptr [ebp]
            push esi
            mov dword ptr [eax + 0x18], esi
            mov ecx, dword ptr [ebp]
            mov byte ptr [ecx + 0x20], 4
            mov dword ptr [ebp + 8], edi
            call BrModelAdd
            add ebp, 0x28
            add esp, 4
            cmp ebp, offset gINT_006a0a5c
            jl L004d9edd
            xor ebp, ebp
            push offset gMatchString_0065ec34
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x1c]
            mov dword ptr [esp + 0x14], ebp
            call PathCat
            lea ecx, [esp + 0x18]
            call OpenPackFileAndSetTiffLoading
            lea edx, [esp + 0x18]
            mov ecx, offset gMisc_storage_space
            push 2
            mov esi, eax
            call LoadAllStuffInDirectory
            mov ecx, esi
            call ClosePackFileAndSetTiffLoading
            mov eax, dword ptr [gCount_mutant_tail_parts]
            cmp eax, ebp
            jle L004da276
    L004da0bc:
            dec eax
            xor ebx, ebx
            cmp ebp, eax
            sete bl
            test ebx, ebx
            je L004da0e7
            push offset gMatchString_0065ec28
            call BrModelFind
            mov edx, dword ptr [gMass_mutant_tail_ball]
            add esp, 4
            mov edi, eax
            push edx
            mov ecx, edi
            call MungeSphereObject
            jmp L004da103
    L004da0e7:
            push offset gMatchString_0065ec1c
            call BrModelFind
            add esp, 4
            mov edi, eax
            mov eax, dword ptr [gMass_mutant_tail_link]
            mov ecx, edi
            push eax
            call MungeBoxObject
    L004da103:
            mov esi, eax
            mov edx, 0xdb
            mov ecx, 1
            mov byte ptr [esi + 0x238], 0x20
            call AllocatePhysicsJoint
            mov dword ptr [esi + 0x188], eax
            mov dword ptr [eax], 3
            test ebx, ebx
            je L004da133
            fld qword ptr [gDOUBLE_0058abf0]
            jmp L004da139
    L004da133:
            fld qword ptr [gDOUBLE_0058abf8]
    L004da139:
            fmul dword ptr [edi + 0x3c]
            push ecx
            mov ecx, dword ptr [esi + 0x188]
            add ecx, 8
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0
            push 0
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            test ebp, ebp
            je L004da196
            test ebx, ebx
            je L004da166
            fld qword ptr [gDOUBLE_0058abf0]
            jmp L004da16c
    L004da166:
            fld qword ptr [gDOUBLE_0058abf8]
    L004da16c:
            fmul dword ptr [edi + 0x48]
            mov edx, dword ptr [esi + 0x188]
            push ecx
            add edx, 0x14
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0
            push 0
            push edx
            call BrVector3SetFloat
            mov ecx, dword ptr [esp + 0x20]
            add esp, 0x10
            mov edx, esi
            call PhysicsAddObject
            jmp L004da1ea
    L004da196:
            mov dword ptr [gMutant_tail_first_collision_info], esi
            mov eax, dword ptr [esi + 0x188]
            mov dword ptr [gMutant_tail_first_joint], eax
            mov ecx, dword ptr [esi + 0x188]
            push 0x3f800000
            push 0
            mov dword ptr [ecx + 0x50], 1
            mov edx, dword ptr [esi + 0x188]
            add edx, 0x5c
            push 0
            push edx
            call BrVector3SetFloat
            mov eax, dword ptr [esi + 0x188]
            add esp, 0x10
            add eax, 0x68
            push 0x3f800000
            push 0
            push 0
            push eax
            call BrVector3SetFloat
            add esp, 0x10
    L004da1ea:
            mov ecx, dword ptr [esi + 0x188]
            push 0x3f800000
            push 0
            add ecx, 0x20
            push 0
            push ecx
            mov dword ptr [esp + 0x20], esi
            call BrVector3SetFloat
            mov edx, dword ptr [esi + 0x188]
            add esp, 0x10
            add edx, 0x2c
            push 0
            push 0x3f800000
            push 0
            push edx
            call BrVector3SetFloat
            mov eax, dword ptr [esi + 0x188]
            add esp, 0x10
            add eax, 0x38
            push 0
            push 0
            push 0x3f800000
            push eax
            call BrVector3SetFloat
            add esp, 0x10
            lea ecx, [esi + 0x8c]
            push 0
            push 0
            push 0
            push ecx
            call BrMatrix34Translate
            mov edx, dword ptr [esi]
            add esp, 0x10
            add edx, 0x2c
            push 0
            push 0
            push 0
            push edx
            call BrMatrix34Translate
            mov eax, dword ptr [gCount_mutant_tail_parts]
            add esp, 0x10
            inc ebp
            cmp ebp, eax
            jl L004da0bc
    L004da276:
            mov dword ptr [gMutant_tail_state], 0
            call InitMineShit
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret
    }
}
