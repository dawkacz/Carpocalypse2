/* Original assembly of FUN_004c3b60. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c3b60
undefined4 C2_NAKED C2_HOOK_FASTCALL FUN_004c3b60(float* param_1, float* param_2, float* param_3, int param_4, undefined4 param_5, tU8* param_6, int* param_7, int param_8, undefined4 param_9, tPhysics_group_data** param_10, int param_11) {
    __asm {
            sub esp, 0x8e4
            push ebx
            push ebp
            push esi
            mov esi, edx
            mov edx, ecx
            push edi
            mov edi, dword ptr [esp + 0x908]
            mov ecx, dword ptr [esp + 0x8fc]
            cmp ecx, 1
            mov dword ptr [esp + 0x28], esi
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x34], 0xffffffff
            mov dword ptr [edi], 0
            jne L004c3bde
            _emit 0xd9
        _emit 0x02
            fcomp qword ptr [gDOUBLE_0058a8e0]
            fnstsw ax
            test ah, 0x41
            jne L004c3bc2
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x32
            mov eax, dword ptr [esp + 0x8f8]
            _emit 0xd9
        _emit 0x18
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8e4
            ret 0x24
    L004c3bc2:
            mov ecx, dword ptr [esp + 0x8f8]
            xor eax, eax
            mov dword ptr [ecx], 0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8e4
            ret 0x24
    L004c3bde:
            xor eax, eax
            test ecx, ecx
            jle L004c3bed
    L004c3be4:
            mov byte ptr [esp + eax + 0x70], al
            inc eax
            cmp eax, ecx
            jl L004c3be4
    L004c3bed:
            mov ebx, dword ptr [esp + 0x90c]
            mov ebp, dword ptr [esp + 0x904]
            sub ecx, ebx
            xor eax, eax
            dec ecx
            lea esi, [ebx + 1]
            test ecx, ecx
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x20], esi
            mov dword ptr [edi], ecx
            jle L004c3c27
            mov cl, bl
            inc cl
    L004c3c15:
            mov dl, al
            add dl, cl
            mov byte ptr [eax + ebp], dl
            mov edx, dword ptr [edi]
            inc eax
            cmp eax, edx
            jl L004c3c15
            mov edx, dword ptr [esp + 0x18]
    L004c3c27:
            mov eax, dword ptr [esp + 0x918]
            mov ecx, dword ptr [esp + 0x914]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x30]
            lea eax, [esp + 0x78]
            push esi
            push eax
            lea eax, [esp + 0x274]
            push ecx
            mov ecx, dword ptr [gPhysics_buffer1_ptr]
            push eax
            push edx
            mov edx, dword ptr [gPhysics_buffer2_ptr]
            call FUN_004c5220
            xor eax, eax
            mov ecx, eax
            mov dword ptr [esp + 0x40], eax
            or ecx, 1
            xor edx, edx
            mov dword ptr [esp + 0x3c], ecx
            mov dword ptr [esp + 0x1c], edx
    L004c3c71:
            cmp edx, 0x32
            jl L004c3c81
            cmp dword ptr [esp + 0x2c], -1
            je L004c462b
    L004c3c81:
            lea edx, [esp + edx*8 + 0x714]
            mov edi, 1
            fld dword ptr [esp + 0x264]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [edx], ecx
            cmp esi, edi
            mov dword ptr [edx + 4], eax
            mov eax, dword ptr [gPhysics_buffer1_ptr]
            _emit 0xd8
        _emit 0x30
            fstp dword ptr [esp + 0xd4]
            jle L004c3d19
            lea ebx, [eax + 0x194]
            lea esi, [eax + 0x190]
            xor eax, eax
    L004c3cbd:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp eax, -4
            jle L004c3ce2
            lea edx, [esp + 0xd4]
            mov ecx, esi
            mov ebp, edi
    L004c3cd3:
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x09
            add ecx, 4
            add edx, 4
            dec ebp
            faddp st(1), st(0)
            jne L004c3cd3
    L004c3ce2:
            fld dword ptr [esp + eax + 0x268]
            fsub st(0), st(1)
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            add esi, 0x190
            add ebx, 0x194
            fdiv dword ptr [ebx - 0x194]
            add eax, 4
            cmp edi, ecx
            fstp dword ptr [esp + eax + 0xd4]
            fstp st(0)
            jl L004c3cbd
            mov ebx, dword ptr [esp + 0x90c]
    L004c3d19:
            mov ebp, dword ptr [esp + 0x10]
            lea esi, [ebp - 1]
            mov dword ptr [esp + 0x14], esi
            lea eax, [esi + esi*4]
            lea ecx, [eax + eax*4]
            mov eax, dword ptr [gPhysics_buffer1_ptr]
            lea edx, [esi + ecx*4]
            fld dword ptr [eax + edx*4]
            fmul dword ptr [gFLOAT_0058a8e8]
            xor edx, edx
            test esi, esi
            fabs
            fstp dword ptr [esp + 0x24]
            jle L004c3d6b
            lea ecx, [esi + esi*4]
            lea ecx, [ecx + ecx*4]
            shl ecx, 4
            add ecx, eax
    L004c3d52:
            fld dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x01
            fabs
            fcompp
            fnstsw ax
            test ah, 0x41
            je L004c3d6b
            inc edx
            add ecx, 4
            cmp edx, esi
            jl L004c3d52
    L004c3d6b:
            cmp edx, esi
            je L004c3fd3
            mov edx, dword ptr [gPhysics_buffer2_ptr]
            mov edi, esi
            cmp ebx, esi
            mov dword ptr [esp + 0x4c], 0
            mov dword ptr [esp + 0x10], edi
            mov ecx, ebx
            jge L004c3dbe
            lea eax, [esi + esi*4]
            lea eax, [eax + eax*4]
            lea eax, [ebx + eax*4]
            lea edx, [edx + eax*4]
    L004c3d99:
            _emit 0xd9
        _emit 0x02
            fabs
            fcom dword ptr [esp + 0x4c]
            fnstsw ax
            test ah, 0x41
            jne L004c3db0
            fstp dword ptr [esp + 0x4c]
            mov edi, ecx
            jmp L004c3db2
    L004c3db0:
            fstp st(0)
    L004c3db2:
            inc ecx
            add edx, 4
            cmp ecx, esi
            jl L004c3d99
            mov dword ptr [esp + 0x10], edi
    L004c3dbe:
            cmp edi, esi
            jne L004c3dcd
            mov edx, ebx
            mov dword ptr [esp + 0x34], edx
            jmp L004c3f48
    L004c3dcd:
            mov edx, dword ptr [esp + 0x38]
            xor ecx, ecx
            mov cl, byte ptr [esp + edi + 0x70]
            mov eax, dword ptr [edx]
            sub ecx, ebx
            mov dword ptr [esp + 0x50], eax
            mov edx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x54], edx
            js L004c3dfd
            mov eax, ecx
            and ecx, 0x1f
            sar eax, 5
            mov edx, 1
            lea eax, [esp + eax*4 + 0x50]
            shl edx, cl
            xor dword ptr [eax], edx
    L004c3dfd:
            mov eax, dword ptr [esp + 0x1c]
            xor ebx, ebx
            test eax, eax
            jle L004c3f3b
            lea edi, [esp + 0x714]
    L004c3e12:
            xor eax, eax
            lea edx, [esp + 0x50]
            mov ecx, edi
    L004c3e1a:
            mov ebp, dword ptr [edx]
            cmp ebp, dword ptr [ecx]
            jne L004c3e2c
            inc eax
            add ecx, 4
            add edx, 4
            cmp eax, 1
            jle L004c3e1a
    L004c3e2c:
            cmp eax, 1
            jg L004c3e46
            mov eax, dword ptr [esp + 0x1c]
            inc ebx
            add edi, 8
            cmp ebx, eax
            jl L004c3e12
            mov edi, dword ptr [esp + 0x10]
            jmp L004c3f3b
    L004c3e46:
            mov edx, dword ptr [esp + 0x90c]
            fld dword ptr [gFLOAT_0058a8b8]
            mov ecx, edx
            cmp edx, esi
            mov dword ptr [esp + 0x14], ecx
            jge L004c483d
            lea eax, [esi + esi*4]
            lea eax, [eax + eax*4]
            lea edi, [edx + eax*4]
            mov eax, dword ptr [gPhysics_buffer2_ptr]
            lea eax, [eax + edi*4]
            mov edi, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x20], eax
    L004c3e7a:
            _emit 0xd9
        _emit 0x00
            fabs
            fst dword ptr [esp + 0x24]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004c3f1d
            xor eax, eax
            mov al, byte ptr [esp + ecx + 0x70]
            mov ecx, eax
            sub ecx, edx
            mov edx, dword ptr [esp + 0x38]
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x58], eax
            mov edx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x5c], edx
            js L004c3ec1
            mov eax, ecx
            and ecx, 0x1f
            sar eax, 5
            mov edx, 1
            lea eax, [esp + eax*4 + 0x58]
            shl edx, cl
            xor dword ptr [eax], edx
    L004c3ec1:
            xor ebx, ebx
            lea edi, [esp + 0x714]
    L004c3eca:
            xor eax, eax
            lea edx, [esp + 0x58]
            mov ecx, edi
    L004c3ed2:
            mov ebp, dword ptr [edx]
            cmp ebp, dword ptr [ecx]
            jne L004c3ee4
            inc eax
            add ecx, 4
            add edx, 4
            cmp eax, 1
            jle L004c3ed2
    L004c3ee4:
            cmp eax, 1
            jg L004c3f0e
            mov eax, dword ptr [esp + 0x1c]
            inc ebx
            add edi, 8
            cmp ebx, eax
            jl L004c3eca
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x90c]
            fstp st(0)
            fld dword ptr [esp + 0x24]
            mov edi, ecx
            mov dword ptr [esp + 0x10], edi
            jmp L004c3f1d
    L004c3f0e:
            mov edi, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x90c]
            mov ecx, dword ptr [esp + 0x14]
    L004c3f1d:
            mov eax, dword ptr [esp + 0x20]
            inc ecx
            add eax, 4
            cmp ecx, esi
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x20], eax
            jl L004c3e7a
            fstp st(0)
    L004c3f37:
            cmp edi, esi
            je L004c3f3d
    L004c3f3b:
            mov edx, edi
    L004c3f3d:
            mov ebx, dword ptr [esp + 0x90c]
            mov dword ptr [esp + 0x34], edx
    L004c3f48:
            mov edi, dword ptr [esp + 0x908]
            mov ebp, dword ptr [esp + 0x904]
            mov cl, byte ptr [esp + edx + 0x70]
            mov eax, dword ptr [edi]
            mov byte ptr [eax + ebp], cl
            xor ecx, ecx
            mov cl, byte ptr [esp + edx + 0x70]
            mov ebp, 1
            sub ecx, ebx
            mov eax, ecx
            and ecx, 0x1f
            sar eax, 5
            shl ebp, cl
            mov ecx, dword ptr [esp + eax*4 + 0x3c]
            lea eax, [esp + eax*4 + 0x3c]
            not ebp
            and ecx, ebp
            mov ebp, dword ptr [edi]
            mov dword ptr [eax], ecx
            mov ecx, esi
            inc ebp
            cmp edx, ecx
            mov dword ptr [edi], ebp
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x20], ecx
            mov eax, edx
            jge L004c3fa6
    L004c3f99:
            mov dl, byte ptr [esp + eax + 0x71]
            mov byte ptr [esp + eax + 0x70], dl
            inc eax
            cmp eax, ecx
            jl L004c3f99
    L004c3fa6:
            mov eax, dword ptr [esp + 0x918]
            mov edx, dword ptr [esp + 0x914]
            push eax
            push edx
            push ecx
            mov ecx, dword ptr [esp + 0x34]
            lea eax, [esp + 0x7c]
            lea edx, [esp + 0x270]
            push eax
            mov eax, dword ptr [esp + 0x28]
            push ecx
            push edx
            push eax
            jmp L004c4320
    L004c3fd3:
            test ebp, ebp
            jle L004c4023
            mov ebx, dword ptr [gPhysics_buffer2_ptr]
            lea ecx, [esp + 0x584]
            lea edx, [esp + 0x584]
            sub ebx, ecx
            mov esi, ebp
    L004c3fef:
            mov dword ptr [edx], 0
            lea ecx, [esp + 0xd4]
            _emit 0xd9
        _emit 0x02
            lea eax, [ebx + edx]
            mov edi, ebp
    L004c4003:
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x09
            add eax, 0x190
            add ecx, 4
            dec edi
            faddp st(1), st(0)
            jne L004c4003
            _emit 0xd9
        _emit 0x1a
            add edx, 4
            dec esi
            jne L004c3fef
            mov ebx, dword ptr [esp + 0x90c]
    L004c4023:
            mov ecx, dword ptr [esp + 0x34]
            or eax, 0xffffffff
            fld dword ptr [gFLOAT_0058a8ec]
            test ecx, ecx
            mov dword ptr [esp + 0x2c], eax
            jl L004c4071
            mov edi, dword ptr [esp + 0x908]
            mov ecx, dword ptr [esp + 0x904]
            mov dword ptr [esp + 0x34], eax
            xor eax, eax
            mov edx, dword ptr [edi]
            mov al, byte ptr [edx + ecx - 1]
            mov edx, dword ptr [esp + 0x28]
            fld dword ptr [edx + eax*4]
            fcomp dword ptr [gFLOAT_0058a8b8]
            lea ecx, [edx + eax*4]
            fnstsw ax
            test ah, 0x40
            je L004c4078
            mov dword ptr [ecx], 0xc61c4000
            jmp L004c4078
    L004c4071:
            mov edi, dword ptr [esp + 0x908]
    L004c4078:
            cmp ebx, ebp
            mov ecx, ebx
            jge L004c409e
            lea edx, [esp + ebx*4 + 0x584]
    L004c4085:
            _emit 0xd8
        _emit 0x12
            fnstsw ax
            test ah, 0x41
            jne L004c4096
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            mov dword ptr [esp + 0x2c], ecx
    L004c4096:
            inc ecx
            add edx, 4
            cmp ecx, ebp
            jl L004c4085
    L004c409e:
            mov eax, dword ptr [esp + 0x2c]
            test eax, eax
            fstp st(0)
            jl L004c4336
            fld dword ptr [esp + ebp*4 + 0x580]
            fcomp dword ptr [gFLOAT_0058a8b8]
            fnstsw ax
            test ah, 1
            je L004c40c4
            xor ecx, ecx
            jmp L004c40f2
    L004c40c4:
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x20]
            cmp ecx, esi
            jl L004c40f1
            lea edx, [esp + ecx*4 + 0x584]
    L004c40d7:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gFLOAT_0058a8b8]
            fnstsw ax
            test ah, 0x41
            je L004c40f0
            dec ecx
            sub edx, 4
            cmp ecx, esi
            jge L004c40d7
            jmp L004c40f1
    L004c40f0:
            dec ecx
    L004c40f1:
            inc ecx
    L004c40f2:
            mov eax, dword ptr [esp + 0x2c]
            cmp eax, ecx
            jge L004c413e
            mov esi, dword ptr [esp + 0x904]
            mov cl, byte ptr [esp + eax + 0x70]
            lea edx, [esp + eax + 0x70]
            mov eax, dword ptr [edi]
            mov byte ptr [eax + esi], cl
            xor ecx, ecx
            mov cl, byte ptr [edx]
            mov esi, 1
            sub ecx, ebx
            mov byte ptr [edx], 0xff
            mov eax, ecx
            and ecx, 0x1f
            sar eax, 5
            shl esi, cl
            mov ecx, dword ptr [esp + eax*4 + 0x3c]
            lea eax, [esp + eax*4 + 0x3c]
            not esi
            and ecx, esi
            mov dword ptr [eax], ecx
            mov eax, dword ptr [edi]
            inc eax
            mov dword ptr [edi], eax
            jmp L004c42bd
    L004c413e:
            mov edx, ebx
            cmp ebx, ebp
            mov dword ptr [esp + 0x44], 0
            mov dword ptr [esp + 0x2c], ebx
            mov dword ptr [esp + 0x20], edx
            jge L004c4226
    L004c4158:
            mov eax, dword ptr [esp + 0x14]
            cmp eax, edx
            jl L004c41fc
            mov esi, dword ptr [gPhysics_buffer1_ptr]
            lea ecx, [eax + eax*4]
            lea ebx, [esp + eax*4 + 0x3f4]
            lea ecx, [ecx + ecx*4]
            lea ecx, [eax + ecx*4]
            lea ebp, [esi + ecx*4]
            mov esi, dword ptr [gPhysics_buffer2_ptr]
            lea ecx, [eax + eax*4]
            lea ecx, [ecx + ecx*4]
            lea ecx, [edx + ecx*4]
            lea edi, [esi + ecx*4]
    L004c418f:
            mov ecx, dword ptr [esp + 0x14]
            fld dword ptr [gFLOAT_0058a8b8]
            cmp ecx, eax
            jle L004c41d2
            lea esi, [esp + ecx*4 + 0x3f4]
            lea ecx, [ecx + ecx*4]
            lea edx, [ecx + ecx*4]
            lea ecx, [eax + edx*4]
            mov edx, dword ptr [gPhysics_buffer1_ptr]
            lea edx, [edx + ecx*4]
            mov ecx, dword ptr [esp + 0x14]
            sub ecx, eax
    L004c41bc:
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x0a
            sub edx, 0x190
            sub esi, 4
            dec ecx
            faddp st(1), st(0)
            jne L004c41bc
            mov edx, dword ptr [esp + 0x20]
    L004c41d2:
            _emit 0xd9
        _emit 0x07
            fsub st(0), st(1)
            dec eax
            sub edi, 0x190
            sub ebp, 0x194
            sub ebx, 4
            fdiv dword ptr [ebp + 0x194]
            cmp eax, edx
            fstp dword ptr [ebx + 4]
            fstp st(0)
            jge L004c418f
            mov ebx, dword ptr [esp + 0x90c]
    L004c41fc:
            mov eax, dword ptr [esp + edx*4 + 0x3f4]
            mov dword ptr [esp + edx*4 + 0xd4], eax
            mov eax, dword ptr [esp + 0x10]
            inc edx
            cmp edx, eax
            mov dword ptr [esp + 0x20], edx
            jl L004c4158
            mov edi, dword ptr [esp + 0x908]
            mov esi, eax
            jmp L004c422a
    L004c4226:
            mov esi, dword ptr [esp + 0x10]
    L004c422a:
            cmp ebx, esi
            mov ecx, ebx
            jge L004c4276
    L004c4230:
            fld dword ptr [esp + ecx*4 + 0x584]
            fdiv dword ptr [esp + ecx*4 + 0xd4]
            lea edx, [esp + ecx*4 + 0xd4]
            fcomp dword ptr [gFLOAT_0058a8b8]
            fnstsw ax
            test ah, 1
            je L004c4271
            _emit 0xd9
        _emit 0x02
            fabs
            fld dword ptr [esp + 0x44]
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004c426f
            fstp dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x2c], ecx
            jmp L004c4271
    L004c426f:
            fstp st(0)
    L004c4271:
            inc ecx
            cmp ecx, esi
            jl L004c4230
    L004c4276:
            mov ecx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [edi]
            mov esi, dword ptr [esp + 0x904]
            mov ebp, dword ptr [esp + 0x10]
            lea edx, [esp + ecx + 0x70]
            mov cl, byte ptr [esp + ecx + 0x70]
            mov byte ptr [eax + esi], cl
            xor ecx, ecx
            mov cl, byte ptr [edx]
            mov esi, 1
            sub ecx, ebx
            mov byte ptr [edx], 0xff
            mov eax, ecx
            and ecx, 0x1f
            sar eax, 5
            shl esi, cl
            mov ecx, dword ptr [esp + eax*4 + 0x3c]
            lea eax, [esp + eax*4 + 0x3c]
            not esi
            and ecx, esi
            mov dword ptr [eax], ecx
            mov eax, dword ptr [edi]
            inc eax
            mov dword ptr [edi], eax
    L004c42bd:
            xor edx, edx
            xor eax, eax
            test ebp, ebp
            jle L004c42f0
            lea edi, [esp + 0x264]
            lea esi, [esp + 0x264]
    L004c42d3:
            mov cl, byte ptr [esp + edx + 0x70]
            cmp cl, 0xff
            je L004c42e8
            mov byte ptr [esp + eax + 0x70], cl
            mov ecx, dword ptr [esi]
            mov dword ptr [edi], ecx
            inc eax
            add edi, 4
    L004c42e8:
            inc edx
            add esi, 4
            cmp edx, ebp
            jl L004c42d3
    L004c42f0:
            mov edx, dword ptr [esp + 0x918]
            mov ecx, dword ptr [esp + 0x914]
            push edx
            push ecx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x28], eax
            push eax
            mov eax, dword ptr [esp + 0x34]
            lea edx, [esp + 0x7c]
            lea ecx, [esp + 0x270]
            push edx
            mov edx, dword ptr [esp + 0x28]
            push eax
            push ecx
            push edx
    L004c4320:
            mov edx, dword ptr [gPhysics_buffer2_ptr]
            mov ecx, dword ptr [gPhysics_buffer1_ptr]
            call FUN_004c5220
            jmp L004c460d
    L004c4336:
            mov eax, dword ptr [esp + 0x8fc]
            test eax, eax
            jle L004c434e
            mov edi, dword ptr [esp + 0x8f8]
            mov ecx, eax
            xor eax, eax
            rep stosd
    L004c434e:
            xor eax, eax
            test ebp, ebp
            jle L004c4375
            mov esi, dword ptr [esp + 0x8f8]
            lea ecx, [esp + 0x584]
    L004c4362:
            mov edi, dword ptr [ecx]
            xor edx, edx
            mov dl, byte ptr [esp + eax + 0x70]
            inc eax
            add ecx, 4
            cmp eax, ebp
            mov dword ptr [esi + edx*4], edi
            jl L004c4362
    L004c4375:
            mov eax, dword ptr [esp + 0x38]
            xor edi, edi
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0x68], ecx
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            mov dword ptr [esp + 0x6c], edx
            jle L004c43ce
            lea esi, [esp + 0x714]
    L004c4397:
            xor eax, eax
            lea edx, [esp + 0x68]
            mov ecx, esi
    L004c439f:
            mov ebx, dword ptr [edx]
            cmp ebx, dword ptr [ecx]
            jne L004c43b1
            inc eax
            add ecx, 4
            add edx, 4
            cmp eax, 1
            jle L004c439f
    L004c43b1:
            cmp eax, 1
            jg L004c43c4
            mov eax, dword ptr [esp + 0x1c]
            inc edi
            add esi, 8
            cmp edi, eax
            jl L004c4397
            jmp L004c43ce
    L004c43c4:
            mov dword ptr [esp + 0x48], 1
            jmp L004c43d6
    L004c43ce:
            mov dword ptr [esp + 0x48], 0
    L004c43d6:
            mov eax, dword ptr [esp + 0x908]
            or esi, 0xffffffff
            xor ebx, ebx
            mov dword ptr [esp + 0x30], 0
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0x14], esi
            test edx, edx
            jle L004c4537
    L004c43f8:
            mov edi, dword ptr [esp + 0x8fc]
            fld dword ptr [gFLOAT_0058a8b8]
            test edi, edi
            jle L004c443c
            mov edx, dword ptr [esp + 0x904]
            xor eax, eax
            mov ecx, dword ptr [esp + 0x8f8]
            mov al, byte ptr [ebx + edx]
            mov edx, dword ptr [esp + 0x18]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 4
            add eax, edx
            mov edx, edi
    L004c442d:
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x09
            add eax, 4
            add ecx, 4
            dec edx
            faddp st(1), st(0)
            jne L004c442d
    L004c443c:
            mov eax, dword ptr [esp + 0x904]
            mov edx, dword ptr [esp + 0x28]
            xor ecx, ecx
            mov cl, byte ptr [ebx + eax]
            fsub dword ptr [edx + ecx*4]
            lea eax, [ecx + ecx*4]
            lea eax, [eax + eax*4]
            fld st(0)
            lea edx, [ecx + eax*4]
            mov eax, dword ptr [esp + 0x18]
            fdiv dword ptr [eax + edx*4]
            fstp dword ptr [esp + 0x24]
            fcomp qword ptr [gDOUBLE_0058a8f0]
            fnstsw ax
            test ah, 1
            je L004c4525
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 1
            je L004c4525
            mov eax, dword ptr [esp + 0x48]
            test eax, eax
            je L004c4502
            mov eax, dword ptr [esp + 0x90c]
            mov edx, dword ptr [esp + 0x38]
            sub ecx, eax
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x60], eax
            mov edx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x64], edx
            js L004c44c2
            mov eax, ecx
            and ecx, 0x1f
            sar eax, 5
            mov edx, 1
            lea eax, [esp + eax*4 + 0x60]
            shl edx, cl
            xor dword ptr [eax], edx
    L004c44c2:
            mov eax, dword ptr [esp + 0x1c]
            xor edi, edi
            test eax, eax
            jle L004c4502
            lea esi, [esp + 0x714]
    L004c44d3:
            xor eax, eax
            lea edx, [esp + 0x60]
            mov ecx, esi
    L004c44db:
            mov ebp, dword ptr [edx]
            cmp ebp, dword ptr [ecx]
            jne L004c44ed
            inc eax
            add ecx, 4
            add edx, 4
            cmp eax, 1
            jle L004c44db
    L004c44ed:
            cmp eax, 1
            jg L004c4512
            mov eax, dword ptr [esp + 0x1c]
            inc edi
            add esi, 8
            cmp edi, eax
            jl L004c44d3
            mov ebp, dword ptr [esp + 0x10]
    L004c4502:
            mov eax, dword ptr [esp + 0x24]
            mov esi, ebx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x14], esi
            jmp L004c4525
    L004c4512:
            mov esi, dword ptr [esp + 0x14]
            cmp esi, -1
            jne L004c4521
            mov esi, ebx
            mov dword ptr [esp + 0x14], esi
    L004c4521:
            mov ebp, dword ptr [esp + 0x10]
    L004c4525:
            mov ecx, dword ptr [esp + 0x908]
            inc ebx
            mov edx, dword ptr [ecx]
            cmp ebx, edx
            jl L004c43f8
    L004c4537:
            test esi, esi
            jl L004c4645
            mov eax, dword ptr [esp + 0x904]
            xor ecx, ecx
            mov cl, byte ptr [esi + eax]
            lea eax, [esi + 1]
            cmp eax, edx
            jge L004c456e
            mov edx, dword ptr [esp + 0x904]
            lea edi, [eax + edx]
    L004c455c:
            mov dl, byte ptr [edi]
            inc eax
            mov byte ptr [edi - 1], dl
            mov edx, dword ptr [esp + 0x908]
            inc edi
            cmp eax, dword ptr [edx]
            jl L004c455c
    L004c456e:
            mov edx, dword ptr [esp + 0x908]
            mov esi, dword ptr [esp + 0x904]
            mov ebx, dword ptr [esp + 0x90c]
            mov eax, dword ptr [edx]
            dec eax
            mov dword ptr [edx], eax
            mov byte ptr [esi + eax], cl
            mov ecx, dword ptr [edx]
            xor eax, eax
            mov al, byte ptr [ecx + esi]
            mov esi, 1
            mov ecx, eax
            mov byte ptr [esp + ebp + 0x70], al
            sub ecx, ebx
            mov eax, dword ptr [gDAT_006940b8]
            mov edx, ecx
            and ecx, 0x1f
            sar edx, 5
            shl esi, cl
            mov edi, dword ptr [esp + edx*4 + 0x3c]
            lea edx, [esp + edx*4 + 0x3c]
            mov ecx, dword ptr [gPhysics_buffer1_ptr]
            or edi, esi
            inc ebp
            test eax, eax
            mov dword ptr [edx], edi
            mov edx, dword ptr [gPhysics_buffer2_ptr]
            lea eax, [esp + 0x70]
            mov dword ptr [esp + 0x10], ebp
            push eax
            push edx
            je L004c45e5
            lea edx, [ebp - 1]
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x28]
            call FUN_004c4850
            jmp L004c45f2
    L004c45e5:
            lea edx, [ebp - 1]
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_004c4f40
    L004c45f2:
            mov ecx, dword ptr [esp + 0x28]
            mov ebx, dword ptr [esp + 0x90c]
            xor eax, eax
            mov al, byte ptr [esp + ebp + 0x6f]
            mov edx, dword ptr [ecx + eax*4]
            mov dword ptr [esp + ebp*4 + 0x260], edx
    L004c460d:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x3c]
            mov esi, dword ptr [esp + 0x10]
            inc eax
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x1c]
            jmp L004c3c71
    L004c462b:
            mov ecx, offset gTooManyLoopsText+0x34
            call PhysicsWarning
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8e4
            ret 0x24
    L004c4645:
            mov eax, dword ptr [esp + 0x8fc]
            mov dword ptr [esp + 0x30], 0
            test eax, eax
            jle L004c4710
            mov eax, dword ptr [esp + 0x8f8]
            mov ebx, dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x8fc]
            lea ecx, [esp + 0x3f4]
            lea edx, [esp + 0x3f4]
            sub eax, ecx
            mov dword ptr [esp + 0x24], eax
            lea eax, [esp + 0x3f4]
            sub ebx, eax
    L004c468f:
            mov ecx, dword ptr [esp + 0x8f8]
            mov esi, dword ptr [esp + 0x8fc]
            mov dword ptr [edx], 0
            mov eax, edi
            _emit 0xd9
        _emit 0x02
    L004c46a7:
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x09
            add eax, 4
            add ecx, 4
            dec esi
            faddp st(1), st(0)
            jne L004c46a7
            mov ecx, dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [ecx + edx]
            fcomp dword ptr [gFLOAT_0058a8b8]
            fnstsw ax
            test ah, 0x40
            jne L004c46e0
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [ebx + edx]
            fabs
            fcomp qword ptr [gDOUBLE_0058a8f8]
            fnstsw ax
            test ah, 0x41
            je L004c46f2
    L004c46e0:
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [ebx + edx]
            fcomp qword ptr [gDOUBLE_0058a900]
            fnstsw ax
            test ah, 1
            je L004c46fa
    L004c46f2:
            mov dword ptr [esp + 0x30], 1
    L004c46fa:
            add edi, 0x190
            add edx, 4
            dec ebp
            jne L004c468f
            mov edx, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x10]
            jmp L004c4714
    L004c4710:
            mov edx, dword ptr [esp + 0x18]
    L004c4714:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L004c482e
            xor esi, esi
            test ebp, ebp
            jle L004c476b
    L004c4726:
            fld dword ptr [esp + esi*4 + 0x264]
            xor ecx, ecx
            xor eax, eax
            mov cl, byte ptr [esp + esi + 0x70]
            lea edi, [esp + 0x584]
            fchs
            lea ecx, [ecx + ecx*4]
            lea ecx, [ecx + ecx*4]
            shl ecx, 2
    L004c4747:
            xor ebx, ebx
            add edi, 4
            mov bl, byte ptr [esp + eax + 0x70]
            add ebx, ecx
            inc eax
            cmp eax, ebp
            fld dword ptr [edx + ebx*4]
            fmul dword ptr [edi - 4]
            faddp st(1), st(0)
            jl L004c4747
            fstp dword ptr [esp + esi*4 + 0x3f4]
            inc esi
            cmp esi, ebp
            jl L004c4726
    L004c476b:
            mov edx, dword ptr [gPhysics_buffer1_ptr]
            mov esi, 1
            fld dword ptr [esp + 0x3f4]
            _emit 0xd8
        _emit 0x32
            cmp ebp, esi
            fstp dword ptr [esp + 0xd4]
            jle L004c47ef
            mov ebp, edx
            lea ebx, [ebp + 0x194]
            add ebp, 0x190
            xor edx, edx
    L004c479a:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp edx, -4
            jle L004c47bf
            lea ecx, [esp + 0xd4]
            mov eax, ebp
            mov edi, esi
    L004c47b0:
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x08
            add eax, 4
            add ecx, 4
            dec edi
            faddp st(1), st(0)
            jne L004c47b0
    L004c47bf:
            fld dword ptr [esp + edx + 0x3f8]
            fsub st(0), st(1)
            mov eax, dword ptr [esp + 0x10]
            inc esi
            add ebp, 0x190
            add ebx, 0x194
            fdiv dword ptr [ebx - 0x194]
            add edx, 4
            cmp esi, eax
            fstp dword ptr [esp + edx + 0xd4]
            fstp st(0)
            jl L004c479a
    L004c47ef:
            mov ebx, dword ptr [esp + 0x10]
            test ebx, ebx
            jle L004c482e
            mov eax, dword ptr [gPhysics_buffer2_ptr]
            lea edi, [esp + 0x584]
            sub edi, eax
            mov ebp, ebx
    L004c4807:
            lea edx, [esp + 0xd4]
            mov ecx, eax
            mov esi, ebx
    L004c4812:
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x0a
            add ecx, 0x190
            add edx, 4
            dec esi
            fadd dword ptr [edi + eax]
            fstp dword ptr [edi + eax]
            jne L004c4812
            add eax, 4
            dec ebp
            jne L004c4807
    L004c482e:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x8e4
            ret 0x24
    L004c483d:
            mov edi, dword ptr [esp + 0x10]
            fstp st(0)
            jmp L004c3f37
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
