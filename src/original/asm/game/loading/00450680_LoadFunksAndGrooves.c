/* Original assembly of LoadFunksAndGrooves. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00450680
void C2_NAKED C2_HOOK_FASTCALL LoadFunksAndGrooves(tDrone_spec* pDrone, FILE* pF) {
    __asm {
            sub esp, 0x208
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov ebp, ecx
            mov ecx, edi
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x10], ebp
            call PFfeof
            test eax, eax
            jne L004506f7
    L004506a1:
            lea edx, [esp + 0x118]
            mov ecx, edi
            call GetALineAndDontArgue
            mov esi, offset gMatchFloat_00594f4c
            lea eax, [esp + 0x118]
    L004506bb:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L004506e3
            test cl, cl
            je L004506df
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L004506e3
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004506bb
    L004506df:
            xor eax, eax
            jmp L004506e8
    L004506e3:
            sbb eax, eax
            sbb eax, -1
    L004506e8:
            test eax, eax
            je L00450708
            mov ecx, edi
            call PFfeof
            test eax, eax
            je L004506a1
    L004506f7:
            mov eax, dword ptr [ebp + 4]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L00450708:
            mov eax, dword ptr [ebp + 0x5d0]
            test eax, eax
            jne L0045072a
            push 0xf2
            push 0xa4
            call BrMemAllocate
            add esp, 8
            mov dword ptr [ebp + 0x5d0], eax
    L0045072a:
            lea edx, [esp + 0x18]
            mov ecx, edi
            call GetALineAndDontArgue
            mov esi, offset gMatchFloat_00594f30
            lea eax, [esp + 0x18]
    L0045073e:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00450766
            test cl, cl
            je L00450762
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00450766
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0045073e
    L00450762:
            xor eax, eax
            jmp L0045076b
    L00450766:
            sbb eax, eax
            sbb eax, -1
    L0045076b:
            test eax, eax
            je L00450b12
            jmp L0045077d
    L00450775:
            mov edi, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x10]
    L0045077d:
            mov ecx, edi
            call PFfeof
            test eax, eax
            jne L00450b12
            mov eax, dword ptr [ebp + 0x5d0]
            cmp dword ptr [eax], 0xa
            jl L004507a8
            mov ecx, dword ptr [ebp + 4]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L004507a8:
            mov edx, dword ptr [esp + 0x10]
            mov edi, offset gGroove_funk_type_names
            mov eax, dword ptr [edx + 0x5d0]
            mov ecx, dword ptr [eax]
            shl ecx, 4
            xor ebp, ebp
            lea ebx, [ecx + eax + 4]
    L004507c2:
            mov esi, dword ptr [edi]
            lea eax, [esp + 0x18]
    L004507c8:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004507ec
            test cl, cl
            je L004507e8
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004507ec
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004507c8
    L004507e8:
            xor eax, eax
            jmp L004507f1
    L004507ec:
            sbb eax, eax
            sbb eax, -1
    L004507f1:
            test eax, eax
            je L00450b1d
            add edi, 4
            inc ebp
            cmp edi, offset gMatchData_0059478c
            jb L004507c2
            or eax, 0xffffffff
    L00450808:
            mov byte ptr [ebx], al
            and eax, 0xff
            sub eax, 0
            je L004508e4
            dec eax
            jne L00450ab8
            mov esi, dword ptr [esp + 0x14]
            lea edx, [esp + 0x18]
            mov ecx, esi
            call GetALineAndDontArgue
            mov edi, dword ptr [esp + 0x10]
            lea eax, [esp + 0x18]
            push eax
            mov edx, offset MrFindy
            mov ecx, dword ptr [edi + 0xf0]
            call DRActorEnumRecurse
            test eax, eax
            mov dword ptr [ebx + 4], eax
            jne L0045085f
            mov ecx, dword ptr [edi + 4]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L0045085f:
            lea edx, [esp + 0x18]
            mov ecx, esi
            call GetALineAndDontArgue
            xor ebp, ebp
            mov edi, offset gReverseness_type_names
    L00450871:
            mov esi, dword ptr [edi]
            lea eax, [esp + 0x18]
    L00450877:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0045089b
            test cl, cl
            je L00450897
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0045089b
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00450877
    L00450897:
            xor eax, eax
            jmp L004508a0
    L0045089b:
            sbb eax, eax
            sbb eax, -1
    L004508a0:
            test eax, eax
            je L004508b2
            add edi, 4
            inc ebp
            cmp edi, offset gSelected_drone_path_node_index
            jb L00450871
            jmp L004508b6
    L004508b2:
            mov esi, ebp
            jmp L004508b9
    L004508b6:
            or esi, 0xffffffff
    L004508b9:
            test esi, esi
            jge L004508d2
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 4]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L004508d2:
            mov eax, dword ptr [ebx + 8]
            xor esi, eax
            and esi, 1
            xor esi, eax
            mov dword ptr [ebx + 8], esi
            jmp L00450ab8
    L004508e4:
            mov esi, dword ptr [esp + 0x14]
            lea edx, [esp + 0x18]
            mov ecx, esi
            call GetALineAndDontArgue
            mov edi, dword ptr [esp + 0x10]
            lea edx, [esp + 0x18]
            push edx
            mov edx, offset MrFindy
            mov ecx, dword ptr [edi + 0xf0]
            call DRActorEnumRecurse
            test eax, eax
            mov dword ptr [ebx + 4], eax
            jne L00450924
            mov eax, dword ptr [edi + 4]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L00450924:
            lea edx, [esp + 0x18]
            mov ecx, esi
            call GetALineAndDontArgue
            xor esi, esi
            mov ebp, offset gAxis_names
    L00450936:
            mov edi, dword ptr [ebp]
            lea eax, [esp + 0x18]
    L0045093d:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [edi]
            jne L00450961
            test cl, cl
            je L0045095d
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [edi + 1]
            jne L00450961
            add eax, 2
            add edi, 2
            test cl, cl
            jne L0045093d
    L0045095d:
            xor eax, eax
            jmp L00450966
    L00450961:
            sbb eax, eax
            sbb eax, -1
    L00450966:
            test eax, eax
            je L00450979
            add ebp, 4
            inc esi
            cmp ebp, offset gMatchData_0059479c
            jb L00450936
            or esi, 0xffffffff
    L00450979:
            test esi, esi
            jge L00450992
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 4]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L00450992:
            mov eax, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [esp + 0x14]
            xor esi, eax
            lea edx, [esp + 0x18]
            and esi, 3
            xor esi, eax
            mov dword ptr [ebx + 0xc], esi
            call GetALineAndDontArgue
            xor esi, esi
            mov ebp, offset gFunk_speed_control_names
    L004509b3:
            mov edi, dword ptr [ebp]
            lea eax, [esp + 0x18]
    L004509ba:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [edi]
            jne L004509de
            test cl, cl
            je L004509da
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [edi + 1]
            jne L004509de
            add eax, 2
            add edi, 2
            test cl, cl
            jne L004509ba
    L004509da:
            xor eax, eax
            jmp L004509e3
    L004509de:
            sbb eax, eax
            sbb eax, -1
    L004509e3:
            test eax, eax
            je L004509f6
            add ebp, 4
            inc esi
            cmp ebp, offset gReverseness_type_names
            jb L004509b3
            or esi, 0xffffffff
    L004509f6:
            test esi, esi
            jge L00450a0f
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 4]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L00450a0f:
            mov edx, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [esp + 0x14]
            and esi, 1
            and edx, 0xfffffffb
            shl esi, 2
            or esi, edx
            lea edx, [esp + 0x18]
            mov dword ptr [ebx + 0xc], esi
            call GetALineAndDontArgue
            xor ebp, ebp
            mov edi, offset gReverseness_type_names
    L00450a34:
            mov esi, dword ptr [edi]
            lea eax, [esp + 0x18]
    L00450a3a:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00450a5e
            test cl, cl
            je L00450a5a
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00450a5e
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00450a3a
    L00450a5a:
            xor eax, eax
            jmp L00450a63
    L00450a5e:
            sbb eax, eax
            sbb eax, -1
    L00450a63:
            test eax, eax
            je L00450a75
            add edi, 4
            inc ebp
            cmp edi, offset gSelected_drone_path_node_index
            jb L00450a34
            jmp L00450a79
    L00450a75:
            mov esi, ebp
            jmp L00450a7c
    L00450a79:
            or esi, 0xffffffff
    L00450a7c:
            test esi, esi
            jge L00450a95
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 4]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L00450a95:
            mov edx, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [esp + 0x14]
            and esi, 1
            and edx, 0xfffffff7
            shl esi, 3
            or esi, edx
            mov dword ptr [ebx + 0xc], esi
            call GetAScalar
            fmul qword ptr [gMatchDouble_00589e00]
            fstp dword ptr [ebx + 8]
    L00450ab8:
            mov eax, dword ptr [esp + 0x10]
            lea edx, [esp + 0x18]
            mov eax, dword ptr [eax + 0x5d0]
            mov ecx, dword ptr [eax]
            inc ecx
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [esp + 0x14]
            call GetALineAndDontArgue
            mov esi, offset gMatchFloat_00594f30
            lea eax, [esp + 0x18]
    L00450add:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00450b05
            test cl, cl
            je L00450b01
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00450b05
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00450add
    L00450b01:
            xor eax, eax
            jmp L00450b0a
    L00450b05:
            sbb eax, eax
            sbb eax, -1
    L00450b0a:
            test eax, eax
            jne L00450775
    L00450b12:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x208
            ret
    L00450b1d:
            mov eax, ebp
            jmp L00450808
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
