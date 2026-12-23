/* Original assembly of FUN_004f18d0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f18d0
float C2_NAKED C2_HOOK_FASTCALL FUN_004f18d0(tPhysics_object* pObject, void* pArg2_root, br_actor* pActor, tSmashable_item_spec* pSpec1, tSmashable_item_spec* pSpec2, undefined4* pArg2, float pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg11, int pArg12, int* pFlag, int pArg14) {
    __asm {
    L004f18d0:
            sub esp, 0x2b4
            mov dword ptr [esp + 0x80], ecx
            xor eax, eax
            mov ecx, 2
            mov dword ptr [esp + 0x60], eax
            mov dword ptr [esp + 0x15c], ecx
            mov dword ptr [esp + 0x160], ecx
            mov ecx, 3
            mov dword ptr [esp + 0x150], eax
            mov dword ptr [esp + 0x168], ecx
            mov dword ptr [esp + 0x16c], ecx
            mov ecx, dword ptr [esp + 0x2e0]
            mov dword ptr [esp + 0x154], eax
            mov dword ptr [esp + 0xa8], edx
            push ebx
            mov dword ptr [ecx], eax
            mov eax, dword ptr [gINT_006a8290]
            push ebp
            mov edx, eax
            mov ebp, 1
            inc eax
            push esi
            cmp edx, 0x10
            push edi
            mov dword ptr [esp + 0x168], ebp
            mov dword ptr [esp + 0x174], ebp
            mov dword ptr [esp + 0xcc], 0xbf800000
            mov dword ptr [gINT_006a8290], eax
            jge L004f34e2
            mov ebx, dword ptr [esp + 0x2d0]
            xor eax, eax
            mov ecx, dword ptr [ebx + 0xc]
            cmp ecx, ebp
            mov ecx, dword ptr [esp + 0x2c8]
            sete al
            mov edx, dword ptr [ecx + 0x18]
            mov cl, byte ptr [edx + 0x20]
            shr ecx, 7
            and ecx, ebp
            cmp eax, ecx
            je L004f34e2
            mov edx, dword ptr [gCount_track_smashable_environment_specs]
            mov eax, dword ptr [gCapacity_track_smashables]
            cmp edx, eax
            jge L004f34e2
            mov ecx, dword ptr [ebx + 0x5c]
            cmp ecx, ebp
            jle L004f34e2
            fld dword ptr [esp + 0x2d8]
            fcomp qword ptr [gDOUBLE_0058aef8]
            fnstsw ax
            test ah, 1
            jne L004f34e2
            mov eax, dword ptr [ebx + 0x60]
            dec ecx
            cmp eax, ecx
            jge L004f34e2
            mov edi, dword ptr [esp + 0x2d4]
            mov esi, dword ptr [esp + 0x2dc]
            mov edx, edi
            mov ecx, esi
            call DistanceFromFace
            fld dword ptr [edi + 0x34]
            fld dword ptr [edi + 0x38]
            fld dword ptr [edi + 0x3c]
            fxch st(3)
            fchs
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd8
        _emit 0x06
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xd0]
            mov eax, dword ptr [esp + 0x2e8]
            fstp dword ptr [esp + 0xd4]
            test eax, eax
            fstp dword ptr [esp + 0xd8]
            fstp st(0)
            jge L004f1acf
            mov eax, dword ptr [esp + 0x2cc]
            mov ecx, dword ptr [eax + 0x2d8]
            test ecx, ecx
            je L004f1acf
            cmp dword ptr [eax + 0xc], 2
            jne L004f1acf
            lea eax, [esp + 0x274]
            push ebp
            push eax
            lea edx, [esp + 0xd8]
            mov ecx, edi
            call FUN_004f4c70
            test eax, eax
            je L004f2ca2
            mov eax, dword ptr [esp + 0x274]
            lea edi, [esp + 0x274]
            mov dword ptr [esp + 0xb8], eax
            mov dword ptr [esp + 0x2d4], edi
            mov ecx, dword ptr [eax + 4]
            xor eax, eax
            mov al, byte ptr [ecx + 6]
            xor ecx, ecx
            lea edx, [eax + eax*2]
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [gTrack_smashable_environment_specs]
            shl edx, 5
            lea ebx, [edx + eax - 0x2e0]
            mov dword ptr [esp + 0x2d0], ebx
            mov dword ptr [esp + 0x2cc], ebx
            mov al, byte ptr [ebx + 0x2dc]
            test al, al
            sete cl
            mov dword ptr [esp + 0x2ec], ecx
    L004f1acf:
            mov edx, dword ptr [ebx + 0x64]
            mov eax, dword ptr [edx + 0x580]
            and eax, 2
            mov dword ptr [esp + 0xb4], eax
            mov eax, dword ptr [edi + 0x48]
            mov ebx, dword ptr [eax + 0x18]
            mov ax, word ptr [edi + 0x4c]
            test ax, ax
            jge L004f1de2
            mov ebp, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [ebx + 8]
            xor eax, eax
            mov dword ptr [esp + 0x14], ecx
            mov ax, word ptr [edi + 0x4e]
            mov edi, dword ptr [esp + 0x14]
            mov esi, 3
            lea edx, [eax + eax*4]
            lea ecx, [ebp + edx*8]
            lea edx, [esp + 0x80]
            mov dword ptr [esp + 0x30], ecx
    L004f1b20:
            xor eax, eax
            add edx, 4
            mov ax, word ptr [ecx]
            add ecx, 2
            dec esi
            lea eax, [eax + eax*4]
            lea eax, [edi + eax*8]
            mov dword ptr [edx - 4], eax
            jne L004f1b20
            mov ecx, dword ptr [esp + 0x80]
            mov edx, dword ptr [esp + 0x88]
            mov esi, dword ptr [esp + 0x84]
            xor eax, eax
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(3)
            fsub dword ptr [edx + 4]
            fxch st(2)
            fsub dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fsub dword ptr [esi + 4]
            fxch st(4)
            fsub dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(5)
            _emit 0xd8
        _emit 0x26
            mov ax, word ptr [ebx + 0x12]
            mov dword ptr [esp + 0x24], eax
            fld st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esi + 4]
            fxch st(7)
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fxch st(2)
            fmul st(0), st(1)
            faddp st(2), st(0)
            fxch st(5)
            fsub dword ptr [edx + 4]
            fld dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            _emit 0xd8
        _emit 0x22
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [edx + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x06
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(4)
            _emit 0xd8
        _emit 0x22
            fst dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(5)
            faddp st(3), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fcomp dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fnstsw ax
            fstp dword ptr [esp + 0x28]
            test ah, 0x41
            fstp st(0)
            jne L004f1c47
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 0x41
            jne L004f1c47
            mov eax, esi
            mov esi, edx
            mov dword ptr [esp + 0x84], esi
            jmp L004f1c70
    L004f1c47:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004f1c77
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x34]
            fnstsw ax
            test ah, 0x41
            jne L004f1c77
            mov eax, ecx
            mov ecx, edx
            mov dword ptr [esp + 0x80], ecx
    L004f1c70:
            mov dword ptr [esp + 0x88], eax
    L004f1c77:
            mov ebx, dword ptr [esp + 0x14]
            mov eax, 0x66666667
            sub ecx, ebx
            sub esi, ebx
            imul ecx
            sar edx, 4
            mov ecx, edx
            mov eax, 0x66666667
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [esp + 0x1c], 0
            mov edi, edx
            imul esi
            sar edx, 4
            mov eax, edx
            mov ebx, ebp
            mov ebp, dword ptr [esp + 0x1c]
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            jle L004f1d50
    L004f1cbd:
            mov eax, dword ptr [esp + 0x30]
            cmp eax, ebx
            je L004f1d1c
            mov ecx, dword ptr [eax + 8]
            mov eax, dword ptr [ebx + 8]
            cmp ecx, eax
            jne L004f1d1c
            xor ecx, ecx
            mov cx, word ptr [ebx]
            cmp ecx, edi
            jne L004f1ce2
            xor eax, eax
            mov ax, word ptr [ebx + 2]
            cmp eax, edx
            je L004f1d2a
    L004f1ce2:
            xor esi, esi
            mov si, word ptr [ebx + 2]
            cmp esi, edi
            jne L004f1cf0
            cmp ecx, edx
            je L004f1d2a
    L004f1cf0:
            cmp ecx, edi
            jne L004f1cfe
            xor eax, eax
            mov ax, word ptr [ebx + 4]
            cmp eax, edx
            je L004f1d32
    L004f1cfe:
            xor eax, eax
            mov ax, word ptr [ebx + 4]
            cmp eax, edi
            jne L004f1d0c
            cmp ecx, edx
            je L004f1d32
    L004f1d0c:
            cmp esi, edi
            jne L004f1d14
            cmp eax, edx
            je L004f1d3a
    L004f1d14:
            cmp eax, edi
            jne L004f1d1c
            cmp esi, edx
            je L004f1d3a
    L004f1d1c:
            mov eax, dword ptr [esp + 0x24]
            inc ebp
            add ebx, 0x28
            cmp ebp, eax
            jl L004f1cbd
            jmp L004f1d50
    L004f1d2a:
            xor eax, eax
            mov ax, word ptr [ebx + 4]
            jmp L004f1d3f
    L004f1d32:
            xor eax, eax
            mov ax, word ptr [ebx + 2]
            jmp L004f1d3f
    L004f1d3a:
            xor eax, eax
            mov ax, word ptr [ebx]
    L004f1d3f:
            mov edx, dword ptr [esp + 0x14]
            lea ecx, [eax + eax*4]
            lea eax, [edx + ecx*8]
            mov dword ptr [esp + 0x8c], eax
    L004f1d50:
            cmp ebp, dword ptr [esp + 0x24]
            jge L004f2ca2
            lea edi, [esp + 0x94]
            lea esi, [esp + 0x80]
            mov ebp, 4
    L004f1d6d:
            mov ecx, dword ptr [esp + 0x2d4]
            mov eax, dword ptr [esi]
            add eax, 0xc
            mov edx, dword ptr [ecx]
            add edx, 0x24
            push edx
            push eax
            push edi
            call BrMatrix23ApplyP
            add esp, 0xc
            add esi, 4
            add edi, 8
            dec ebp
            jne L004f1d6d
            mov eax, dword ptr [esp + 0x30]
            mov edi, dword ptr [esp + 0x8c]
            lea ecx, [eax + 0x18]
            mov edx, dword ptr [eax + 0x18]
            mov dword ptr [esp + 0xbc], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0xc0], edx
            mov edx, dword ptr [eax + 0x24]
            mov ecx, dword ptr [ecx + 8]
            mov eax, dword ptr [esp + 0x84]
            mov dword ptr [esp + 0xc4], ecx
            mov ecx, dword ptr [esp + 0x80]
            mov dword ptr [esp + 0xc8], edx
            mov edx, dword ptr [esp + 0x88]
            jmp L004f2074
    L004f1de2:
            mov ecx, dword ptr [ebx + 0x4c]
            movsx eax, ax
            mov edx, dword ptr [ecx + 0x18]
            lea eax, [eax + eax*8]
            lea ebx, [edx + eax*4]
            mov edx, 3
            mov eax, dword ptr [ebx + 0x10]
            mov esi, dword ptr [ebx + 4]
            mov dword ptr [esp + 0x14], eax
            xor eax, eax
            mov ax, word ptr [edi + 0x4e]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [esi + ecx*4]
            lea ecx, [esp + 0x48]
            mov dword ptr [esp + 0x40], eax
    L004f1e18:
            mov ebp, dword ptr [esp + 0x14]
            xor edi, edi
            mov di, word ptr [eax]
            add eax, 2
            shl edi, 5
            add edi, ebp
            mov dword ptr [ecx], edi
            add ecx, 4
            dec edx
            jne L004f1e18
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x50]
            mov edi, dword ptr [esp + 0x4c]
            xor eax, eax
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(3)
            fsub dword ptr [edx + 4]
            fxch st(2)
            fsub dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fsub dword ptr [edi + 4]
            fxch st(4)
            fsub dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(5)
            _emit 0xd8
        _emit 0x27
            mov ax, word ptr [ebx + 0x1c]
            mov dword ptr [esp + 0x24], eax
            fld st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [edi + 4]
            fxch st(7)
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fxch st(2)
            fmul st(0), st(1)
            faddp st(2), st(0)
            fxch st(5)
            fsub dword ptr [edx + 4]
            fld dword ptr [edi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            _emit 0xd8
        _emit 0x22
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [edx + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x07
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(4)
            _emit 0xd8
        _emit 0x22
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(5)
            faddp st(3), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fcomp dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fnstsw ax
            fstp dword ptr [esp + 0x28]
            test ah, 0x41
            fstp st(0)
            jne L004f1f35
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 0x41
            jne L004f1f35
            mov eax, edi
            mov edi, edx
            mov dword ptr [esp + 0x4c], edi
            jmp L004f1f5b
    L004f1f35:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004f1f5f
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x34]
            fnstsw ax
            test ah, 0x41
            jne L004f1f5f
            mov eax, ecx
            mov ecx, edx
            mov dword ptr [esp + 0x48], ecx
    L004f1f5b:
            mov dword ptr [esp + 0x50], eax
    L004f1f5f:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x24]
            sub ecx, eax
            sub edi, eax
            sar ecx, 5
            sar edi, 5
            xor ebp, ebp
            mov eax, esi
            test edx, edx
            jle L004f1ff0
    L004f1f79:
            cmp dword ptr [esp + 0x40], eax
            je L004f1fe4
            xor esi, esi
            mov si, word ptr [eax]
            cmp esi, ecx
            jne L004f1f96
            xor edx, edx
            mov dx, word ptr [eax + 2]
            cmp edx, edi
            je L004f34f6
    L004f1f96:
            xor ebx, ebx
            mov bx, word ptr [eax + 2]
            cmp ebx, ecx
            jne L004f1fa8
            cmp esi, edi
            je L004f34f6
    L004f1fa8:
            cmp esi, ecx
            jne L004f1fba
            xor edx, edx
            mov dx, word ptr [eax + 4]
            cmp edx, edi
            je L004f350e
    L004f1fba:
            xor edx, edx
            mov dx, word ptr [eax + 4]
            cmp edx, ecx
            jne L004f1fcc
            cmp esi, edi
            je L004f350e
    L004f1fcc:
            cmp ebx, ecx
            jne L004f1fd8
            cmp edx, edi
            je L004f3526
    L004f1fd8:
            cmp edx, ecx
            jne L004f1fe4
            cmp ebx, edi
            je L004f3526
    L004f1fe4:
            mov edx, dword ptr [esp + 0x24]
            inc ebp
            add eax, 0x1c
            cmp ebp, edx
            jl L004f1f79
    L004f1ff0:
            mov edi, dword ptr [esp + 0x54]
    L004f1ff4:
            cmp ebp, dword ptr [esp + 0x24]
            jge L004f2ca2
            lea ebp, [esp + 0x94]
            lea esi, [esp + 0x48]
            mov ebx, 4
    L004f200e:
            mov eax, dword ptr [esp + 0x2d4]
            mov edx, dword ptr [esi]
            add edx, 0xc
            mov ecx, dword ptr [eax]
            add ecx, 0x24
            push ecx
            push edx
            push ebp
            call BrMatrix23ApplyP
            add esp, 0xc
            add esi, 4
            add ebp, 8
            dec ebx
            jne L004f200e
            mov eax, dword ptr [esp + 0x40]
            mov ebx, dword ptr [esp + 0xb4]
            add eax, 0xc
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0xbc], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0xc0], edx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [esp + 0xc4], ecx
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [eax + 0xc]
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0xc8], edx
            mov edx, dword ptr [esp + 0x50]
    L004f2074:
            mov esi, dword ptr [esp + 0x2d4]
            fld dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x34]
            fabs
            fxch st(1)
            fld st(1)
            fxch st(1)
            fabs
            fstp dword ptr [esp + 0x1c]
            fcomp dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fxch st(5)
            _emit 0xd8
        _emit 0x21
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x50], eax
            mov dword ptr [esp + 0x4c], edx
            fstp dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x9c]
            fxch st(4)
            fsub dword ptr [ecx + 4]
            fnstsw ax
            test ah, 0x41
            fstp dword ptr [esp + 0x78]
            fld dword ptr [esp + 0xa0]
            fxch st(3)
            fsub dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0xa4]
            fxch st(2)
            _emit 0xd8
        _emit 0x21
            fstp dword ptr [esp + 0x58]
            fld dword ptr [esp + 0xa8]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x5c]
            fxch st(4)
            fsub dword ptr [ecx + 8]
            fxch st(3)
            fsub dword ptr [esp + 0x94]
            fxch st(2)
            fsub dword ptr [esp + 0x98]
            fxch st(1)
            fsub dword ptr [esp + 0x94]
            fxch st(4)
            fsub dword ptr [esp + 0x98]
            fld dword ptr [esi + 0x3c]
            fxch st(4)
            fstp dword ptr [esp + 0x60]
            fxch st(3)
            fabs
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x40]
            jne L004f2174
            fcom dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L004f2174
            fstp st(0)
            mov eax, 2
            mov ebp, 1
            mov dword ptr [esp + 0x1c], 0
            jmp L004f21b2
    L004f2174:
            fld dword ptr [esp + 0x1c]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004f21a3
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L004f21a3
            xor eax, eax
            mov ebp, 2
            mov dword ptr [esp + 0x1c], 1
            jmp L004f21b2
    L004f21a3:
            xor eax, eax
            mov ebp, 1
            mov dword ptr [esp + 0x1c], 2
    L004f21b2:
            lea edx, [ebp*4]
            lea esi, [eax*4]
            mov dword ptr [esp + 0xdc], eax
            mov eax, dword ptr [esp + 0x1c]
            fld dword ptr [esp + edx + 0x74]
            fld dword ptr [esp + esi + 0x74]
            fmul dword ptr [esp + edx + 0x58]
            fld dword ptr [esp + edx + 0x58]
            fxch st(2)
            fmul dword ptr [esp + esi + 0x58]
            fld dword ptr [esp + edx + 0x74]
            fld dword ptr [esp + esi + 0x58]
            fld dword ptr [esp + esi + 0x74]
            fxch st(4)
            fst dword ptr [esp + 0x10]
            fld st(3)
            fxch st(1)
            fsub st(0), st(4)
            mov dword ptr [esp + 0xe4], eax
            mov eax, dword ptr [esp + 0xbc]
            mov dword ptr [esp + 0xe0], ebp
            mov ebp, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0xe8], eax
            mov eax, dword ptr [esp + 0xc0]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esp + edx + 0x58]
            fxch st(6)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            mov dword ptr [esp + 0xec], eax
            mov eax, dword ptr [esp + 0xc4]
            mov dword ptr [esp + 0x104], ebp
            mov ebp, dword ptr [esp + 0x50]
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            mov dword ptr [esp + 0xf0], eax
            mov eax, dword ptr [esp + 0xc8]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fdiv dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x108], ebp
            mov ebp, dword ptr [esp + 0x94]
            mov dword ptr [esp + 0xf4], eax
            mov eax, dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x10c], ebp
            mov ebp, dword ptr [esp + 0x98]
            mov dword ptr [esp + 0x100], eax
            mov dword ptr [esp + 0x110], ebp
            fstp dword ptr [esp + 0x11c]
            fld dword ptr [esp + edx + 0x74]
            fld dword ptr [esp + esi + 0x58]
            fld dword ptr [esp + esi + 0x74]
            fxch st(5)
            fmul dword ptr [esp + 0x28]
            fsubp st(3), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0xa4]
            fxch st(3)
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x120]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0xa8]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x114]
            fdiv dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x124]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [esp + 0x118]
            fxch st(2)
            fsubp st(1), st(0)
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x128]
            fstp st(0)
            fld dword ptr [edi + 4]
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x21
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x58]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [edi + 8]
            fsub dword ptr [ecx + 8]
            fld dword ptr [esp + 0xac]
            fld dword ptr [esp + 0xb0]
            fld dword ptr [esp + esi + 0x74]
            fld dword ptr [esp + edx + 0x74]
            fxch st(3)
            fsub dword ptr [esp + 0x94]
            fxch st(2)
            fsub dword ptr [esp + 0x98]
            fxch st(4)
            fstp dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x130], eax
            fmul dword ptr [esp + edx + 0x58]
            fld dword ptr [esp + edx + 0x58]
            fxch st(3)
            fmul dword ptr [esp + esi + 0x58]
            fld dword ptr [esp + edx + 0x74]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + esi + 0x58]
            fxch st(5)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + esi + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(3)
            fxch st(1)
            fsub st(0), st(4)
            mov eax, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x134], ecx
            mov ecx, dword ptr [esp + 0x94]
            mov dword ptr [esp + 0x138], eax
            mov dword ptr [esp + 0x13c], ecx
            mov dword ptr [esp + 0x140], ebp
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esp + edx + 0x58]
            fxch st(5)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fsubp st(2), st(0)
            fsub dword ptr [esp + 0x10]
            fxch st(5)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fdiv dword ptr [esp + 0x18]
            fxch st(5)
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x14c]
            fld dword ptr [esp + edx + 0x74]
            fld dword ptr [esp + esi + 0x58]
            fld dword ptr [esp + esi + 0x74]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fsubp st(6), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0xac]
            fxch st(6)
            fdiv dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0xb0]
            mov dword ptr [esp + 0x148], eax
            fstp dword ptr [esp + 0x150]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0xac]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fxch st(5)
            fstp dword ptr [esp + 0x144]
            fdiv dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x154]
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fcomp dword ptr [esp + 0xa4]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x158]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L004f24b4
            fld dword ptr [esp + 0xb0]
            fcomp dword ptr [esp + 0xa8]
            fnstsw ax
            test ah, 0x40
            jne L004f2ca2
    L004f24b4:
            fld dword ptr [esp + edx + 0xd0]
            mov ecx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x38]
            fld dword ptr [esp + esi + 0xd0]
            mov dword ptr [esp + 0xf8], ecx
            mov dword ptr [esp + 0xfc], eax
            fsub dword ptr [esp + esi + 0x100]
            fxch st(1)
            fsub dword ptr [esp + edx + 0x100]
            fld dword ptr [esp + 0x120]
            fld dword ptr [esp + 0x11c]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [esp + 0x128]
            fld dword ptr [esp + 0x124]
            fxch st(4)
            faddp st(2), st(0)
            mov ecx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x15c], ebx
            mov dword ptr [esp + 0x12c], ecx
            fmul st(0), st(2)
            fxch st(1)
            fadd dword ptr [esp + 0x94]
            fxch st(3)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fst dword ptr [esp + 0x40]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            fstp qword ptr [esp + 0x1c]
            mov esi, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x1c]
            fxch st(1)
            fadd dword ptr [esp + 0x98]
            push esi
            push edi
            fstp dword ptr [esp + 0x4c]
            fstp st(0)
            call floor
            fld dword ptr [esp + 0x4c]
            add esp, 8
            fstp qword ptr [esp + 0x40]
            mov ebx, dword ptr [esp + 0x44]
            mov ebp, dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x24]
            push ebx
            push ebp
            call floor
            fstp dword ptr [esp + 0x1c]
            add esp, 8
            push esi
            push edi
            call ceil
            fstp dword ptr [esp + 0x3c]
            add esp, 8
            push ebx
            push ebp
            call ceil
            mov edx, dword ptr [esp + 0x9c]
            mov eax, dword ptr [esp + 0xa0]
            fld dword ptr [esp + 0xa0]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            mov ecx, edx
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x20], eax
            add esp, 8
            lea ecx, [esp + 0xa0]
            mov edx, 3
    L004f25db:
            fld dword ptr [ecx - 4]
            fcomp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 1
            je L004f25f0
            mov eax, dword ptr [ecx - 4]
            mov dword ptr [esp + 0x30], eax
    L004f25f0:
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004f2603
            mov eax, dword ptr [ecx]
            mov dword ptr [esp + 0x18], eax
    L004f2603:
            fld dword ptr [ecx - 4]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004f2618
            mov eax, dword ptr [ecx - 4]
            mov dword ptr [esp + 0x10], eax
    L004f2618:
            _emit 0xd8
        _emit 0x11
            fnstsw ax
            test ah, 1
            je L004f2625
            fstp st(0)
            _emit 0xd9
        _emit 0x01
    L004f2625:
            add ecx, 8
            dec edx
            jne L004f25db
            mov eax, dword ptr [esp + 0xb4]
            xor ebp, ebp
            cmp eax, ebp
            je L004f2654
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x24], ecx
            fst dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x34], eax
    L004f2654:
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x3c], ebp
            fabs
            fcomp qword ptr [gDOUBLE_0058afa8]
            fnstsw ax
            test ah, 1
            je L004f2682
            mov ecx, dword ptr [esp + 0x30]
            mov byte ptr [esp + 0x3c], 1
            mov dword ptr [esp + 0x24], ecx
            jmp L004f26a3
    L004f2682:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 1
            je L004f26a3
            mov edx, dword ptr [esp + 0x30]
            mov byte ptr [esp + 0x3c], 1
            mov dword ptr [esp + 0x24], edx
            mov byte ptr [esp + 0x1c], 1
    L004f26a3:
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x18]
            fabs
            fcomp qword ptr [gDOUBLE_0058afa8]
            fnstsw ax
            test ah, 1
            je L004f26c9
            mov eax, dword ptr [esp + 0x18]
            mov byte ptr [esp + 0x3d], 1
            mov dword ptr [esp + 0x14], eax
            jmp L004f26ea
    L004f26c9:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004f26ea
            mov ecx, dword ptr [esp + 0x18]
            mov byte ptr [esp + 0x3d], 1
            mov dword ptr [esp + 0x14], ecx
            mov byte ptr [esp + 0x1d], 1
    L004f26ea:
            fld dword ptr [esp + 0x34]
            fsub dword ptr [esp + 0x10]
            fabs
            fcomp qword ptr [gDOUBLE_0058afa8]
            fnstsw ax
            test ah, 1
            je L004f2710
            mov edx, dword ptr [esp + 0x10]
            mov byte ptr [esp + 0x3e], 1
            mov dword ptr [esp + 0x34], edx
            jmp L004f2731
    L004f2710:
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004f2731
            mov eax, dword ptr [esp + 0x10]
            mov byte ptr [esp + 0x3e], 1
            mov dword ptr [esp + 0x34], eax
            mov byte ptr [esp + 0x1e], 1
    L004f2731:
            fld dword ptr [esp + 0x28]
            fsub st(0), st(1)
            fabs
            fcomp qword ptr [gDOUBLE_0058afa8]
            fnstsw ax
            test ah, 1
            je L004f2751
            fstp dword ptr [esp + 0x28]
            mov byte ptr [esp + 0x3f], 1
            jmp L004f2770
    L004f2751:
            fld dword ptr [esp + 0x28]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004f276e
            fstp dword ptr [esp + 0x28]
            mov byte ptr [esp + 0x3f], 1
            mov byte ptr [esp + 0x1f], 1
            jmp L004f2770
    L004f276e:
            fstp st(0)
    L004f2770:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [esp + 0x34]
            fnstsw ax
            test ah, 0x40
            jne L004f2ca2
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 0x40
            jne L004f2ca2
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x2d4]
            mov dword ptr [esp + 0x18c], ecx
            mov dword ptr [esp + 0x190], edx
            lea esi, [esp + 0x18c]
            mov ecx, dword ptr [eax + 0x34]
            mov edx, dword ptr [eax + 0x38]
            mov dword ptr [esp + 0x19c], ecx
            mov ecx, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x1a0], edx
            mov edx, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x1a4], ecx
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x1b4], edx
            mov edx, dword ptr [eax + 0x34]
            mov dword ptr [esp + 0x1b8], ecx
            mov ecx, dword ptr [eax + 0x38]
            mov dword ptr [esp + 0x1c4], edx
            mov edx, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x1c8], ecx
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x1cc], edx
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x1dc], ecx
            mov ecx, dword ptr [eax + 0x34]
            mov dword ptr [esp + 0x1e0], edx
            mov edx, dword ptr [eax + 0x38]
            mov dword ptr [esp + 0x1ec], ecx
            mov ecx, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x1f0], edx
            mov edx, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x1f4], ecx
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x204], edx
            mov edx, dword ptr [eax + 0x34]
            mov dword ptr [esp + 0x208], ecx
            mov ecx, dword ptr [eax + 0x38]
            mov dword ptr [esp + 0x214], edx
            mov edx, dword ptr [eax + 0x3c]
            mov al, 0xff
            mov dword ptr [esp + 0x218], ecx
            mov dword ptr [esp + 0x21c], edx
            mov byte ptr [esp + 0x195], al
            mov byte ptr [esp + 0x196], al
            mov byte ptr [esp + 0x197], al
            mov byte ptr [esp + 0x1bd], al
            mov byte ptr [esp + 0x1be], al
            mov byte ptr [esp + 0x1bf], al
            mov byte ptr [esp + 0x1e5], al
            mov byte ptr [esp + 0x1e6], al
            mov byte ptr [esp + 0x1e7], al
            mov byte ptr [esp + 0x20d], al
            mov byte ptr [esp + 0x20e], al
            mov byte ptr [esp + 0x20f], al
            mov edi, 4
    L004f28cf:
            lea eax, [esi - 0xc]
            mov edx, esi
            push eax
            lea ecx, [esp + 0xe0]
            call FUN_004f36c0
            add esi, 0x28
            dec edi
            jne L004f28cf
            fld dword ptr [esp + 0x208]
            fld dword ptr [esp + 0x204]
            fadd dword ptr [esp + 0x1dc]
            fxch st(1)
            fadd dword ptr [esp + 0x1e0]
            fxch st(1)
            fadd dword ptr [esp + 0x1b4]
            fxch st(1)
            fadd dword ptr [esp + 0x1b8]
            fxch st(1)
            fadd dword ptr [esp + 0x18c]
            fxch st(1)
            fadd dword ptr [esp + 0x190]
            fxch st(1)
            fmul dword ptr [gFloat_0058afb0]
            fxch st(1)
            fmul dword ptr [gFloat_0058afb0]
            mov ecx, dword ptr [esp + 0x2c8]
            lea edx, [esp + 0x190]
            mov dword ptr [esp + 0x10], ecx
            mov esi, 4
    L004f2950:
            fld dword ptr [edx - 4]
            fcomp st(2)
            fnstsw ax
            test ah, 1
            je L004f2960
            xor ecx, ecx
            jmp L004f2965
    L004f2960:
            mov ecx, 1
    L004f2965:
            _emit 0xd8
        _emit 0x12
            fnstsw ax
            test ah, 1
            je L004f2971
            or ecx, 2
    L004f2971:
            lea ecx, [ecx + ecx*2]
            lea eax, [edx - 0x10]
            add edx, 0x28
            dec esi
            mov edi, dword ptr [eax]
            lea ecx, [ecx*4 + gMatrix34_006b78a0]
            mov dword ptr [ecx], edi
            mov edi, dword ptr [eax + 4]
            mov eax, dword ptr [eax + 8]
            mov dword ptr [ecx + 4], edi
            mov dword ptr [ecx + 8], eax
            jne L004f2950
            mov ecx, dword ptr [esp + 0xe8]
            mov edx, dword ptr [esp + 0xec]
            mov eax, dword ptr [esp + 0xf0]
            mov esi, dword ptr [esp + 0x2d0]
            mov dword ptr [gVector3_006a4688], ecx
            mov dword ptr [gVector3_006a4688+0x4], edx
            mov dword ptr [gVector3_006a4688+0x8], eax
            mov dword ptr [gINT_006a3334], 1
            mov al, byte ptr [esi + 0x2dc]
            fstp st(0)
            test al, al
            fstp st(0)
            jne L004f2cb5
            mov ecx, dword ptr [esp + 0x2cc]
            mov ebx, dword ptr [ecx + 0x2d8]
            cmp ebx, ebp
            mov ebp, dword ptr [esp + 0x70]
            je L004f2a85
    L004f29f6:
            test ebp, ebp
            jne L004f2a85
            mov edi, dword ptr [ebx + 0x2d4]
            test edi, edi
            je L004f2a77
            mov edx, dword ptr [edi + 0x18]
            xor esi, esi
            mov ecx, dword ptr [edx + 8]
            lea edx, [esp + ecx + 0x188]
            sub edx, ecx
    L004f2a19:
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [edx - 8]
            fabs
            fcomp qword ptr [gDOUBLE_0058afa8]
            fnstsw ax
            test ah, 1
            je L004f2a62
            fld dword ptr [ecx + 4]
            fsub dword ptr [edx - 4]
            fabs
            fcomp qword ptr [gDOUBLE_0058afa8]
            fnstsw ax
            test ah, 1
            je L004f2a62
            fld dword ptr [ecx + 8]
            _emit 0xd8
        _emit 0x22
            fabs
            fcomp qword ptr [gDOUBLE_0058afa8]
            fnstsw ax
            test ah, 1
            je L004f2a62
            inc esi
            add ecx, 0x28
            add edx, 0x28
            cmp esi, 4
            jl L004f2a19
    L004f2a62:
            cmp esi, 4
            jne L004f2a77
            mov dword ptr [esp + 0x2d0], ebx
            mov dword ptr [esp + 0x10], edi
            mov ebp, 1
    L004f2a77:
            mov ebx, dword ptr [ebx + 0x2d8]
            test ebx, ebx
            jne L004f29f6
    L004f2a85:
            mov esi, dword ptr [esp + 0x2d0]
            test ebp, ebp
            jne L004f2cb5
            mov eax, esi
            test dword ptr [eax], 0x80000000
            jne L004f2cb5
            mov eax, dword ptr [gCount_track_smashable_environment_specs]
            mov ecx, dword ptr [gTrack_smashable_environment_specs]
            mov ebx, esi
            lea ebp, [eax + eax*2]
            shl ebp, 3
            sub ebp, eax
            shl ebp, 5
            add ebp, ecx
            mov ecx, 0xb8
            mov edi, ebp
            rep movsd
            cmp dword ptr [ebx + 8], -1
            je L004f2b13
            mov eax, dword ptr [ebx + 0xc]
            cmp eax, 1
            je L004f2ad8
            cmp eax, 2
            jne L004f2b13
    L004f2ad8:
            mov esi, dword ptr [ebx + 0x64]
            test esi, esi
            je L004f2b13
            mov eax, dword ptr [ebx + 0x5c]
            push 0xfb
            lea ecx, [eax + eax*4]
            lea edi, [eax + ecx*2]
            shl edi, 4
            add edi, eax
            shl edi, 2
            push edi
            call BrMemAllocate
            mov ecx, edi
            mov edi, eax
            mov edx, ecx
            add esp, 8
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov dword ptr [ebp + 0x64], eax
    L004f2b13:
            mov ecx, dword ptr [ebp + 4]
            test ecx, ecx
            je L004f2b70
            xor edx, edx
            call DRMaterialClone
            mov dword ptr [ebp + 4], eax
            mov ecx, dword ptr [ebx + 4]
            mov edx, dword ptr [ecx + 4]
            push edx
            push eax
            call BrResStrDup
            mov ecx, dword ptr [ebp + 4]
            add esp, 8
            mov dword ptr [ecx + 4], eax
            mov esi, dword ptr [ebp]
            mov ecx, dword ptr [ebp + 4]
            or esi, 0x80000000
            mov dword ptr [ebp + 0x58], ecx
            mov dword ptr [ebp], esi
            mov edx, dword ptr [gTrack_smashable_environment_specs]
            mov eax, 0xb21642c9
            sub ebp, edx
            imul ebp
            add edx, ebp
            sar edx, 9
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            push edx
            lea edx, [ecx + 4]
            call MungeSmashMaterialName
    L004f2b70:
            mov eax, dword ptr [gCount_track_smashable_environment_specs]
            mov edi, dword ptr [gTrack_smashable_environment_specs]
            push 0xbe
            push 0xc
            lea esi, [eax + eax*2]
            shl esi, 3
            sub esi, eax
            shl esi, 5
            add esi, edi
            inc eax
            mov dword ptr [gCount_track_smashable_environment_specs], eax
            mov dword ptr [esi + 0x88], 2
            call BrMemAllocate
            add esp, 8
            mov dword ptr [esi + 0x8c], eax
            mov dword ptr [esi + 0x80], 4
            push 0xbf
            push 8
            call BrMemAllocate
            mov ecx, dword ptr [esi + 4]
            xor edi, edi
            add esp, 8
            mov dword ptr [esi + 0x84], eax
            mov dword ptr [esi + 0x98], edi
            mov dword ptr [esi + 0x9c], edi
            mov byte ptr [esi + 0x2dc], 1
            call FogAccordingToGPSCDE
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0x84]
            mov edx, dword ptr [esi + 0x8c]
            cmp eax, 1
            mov eax, dword ptr [esi + 4]
            push ecx
            push edx
            push eax
            jne L004f2c22
            mov ecx, dword ptr [esp + 0x2e0]
            lea edx, [esp + 0x18c]
            call FUN_004f3820
            mov dword ptr [esi + 0x2d4], eax
            mov dword ptr [esp + 0x10], eax
            jmp L004f2c8c
    L004f2c22:
            lea ecx, [esp + 0x8c]
            lea edx, [esp + 0x48]
            push ecx
            mov ecx, dword ptr [esp + 0x2e4]
            push edx
            lea eax, [esp + 0x194]
            mov edx, dword ptr [ecx + 0x48]
            push eax
            lea ecx, [esp + 0xf4]
            call FUN_004f39a0
            test eax, eax
            jne L004f2c67
            mov ecx, esi
            call FreeEnvSmash
            mov eax, dword ptr [gCount_track_smashable_environment_specs]
            dec eax
            xor esi, esi
            mov dword ptr [gCount_track_smashable_environment_specs], eax
            jmp L004f2c9e
    L004f2c67:
            mov edx, dword ptr [gFace_num__car]
            mov eax, dword ptr [esp + 0x90]
            add edx, -2
            mov word ptr [eax + 0x178], dx
            mov word ptr [eax + 0x176], di
            mov word ptr [eax + 0x174], di
    L004f2c8c:
            mov eax, dword ptr [ebx + 0x2d8]
            mov dword ptr [esi + 0x2d8], eax
            mov dword ptr [ebx + 0x2d8], esi
    L004f2c9e:
            cmp esi, edi
            jne L004f2cb5
    L004f2ca2:
            fld dword ptr [gFLOAT_0058af20]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2b4
            ret 0x30
    L004f2cb5:
            mov ebp, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esp + 0x2f4]
            mov eax, dword ptr [esp + 0x2d8]
            xor edx, edx
            cmp ebp, 1
            push ecx
            setne dl
            push edx
            mov edx, dword ptr [esp + 0x2d4]
            lea ecx, [esi + 0x14]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push ecx
            mov ecx, dword ptr [esp + 0x2f4]
            push edx
            push eax
            lea edx, [esp + 0xe8]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0xb0]
            xor ecx, ecx
            call FUN_004ee290
            test eax, eax
            je L004f2d14
            cmp dword ptr [eax + 0x2c0], 2
            jne L004f2d14
            mov edx, 1
            jmp L004f2d16
    L004f2d14:
            xor edx, edx
    L004f2d16:
            test eax, eax
            mov dword ptr [esp + 0x70], edx
            je L004f2d38
            mov ecx, dword ptr [eax + 0x2c0]
            cmp ecx, 1
            je L004f2d2e
            cmp ecx, 2
            jne L004f2d38
    L004f2d2e:
            mov eax, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0xcc], eax
    L004f2d38:
            mov ecx, dword ptr [esp + 0x2f0]
            mov dword ptr [ecx], 1
            mov ecx, dword ptr [esp + 0x2e8]
            test ecx, ecx
            jl L004f301f
            test edx, edx
            je L004f2dac
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f2d70
            mov edi, dword ptr [esi + 0x9c]
            test edi, edi
            je L004f2dac
            test eax, eax
            je L004f2d7e
    L004f2d70:
            mov dl, byte ptr [esi + 0xa0]
            mov bl, byte ptr [eax + 0x10]
            or bl, dl
            mov byte ptr [eax + 0x10], bl
    L004f2d7e:
            mov eax, dword ptr [esi + 0x9c]
            test eax, eax
            je L004f301f
            mov dl, byte ptr [esi + 0xa1]
            mov bl, byte ptr [eax + 0x10]
            mov edi, dword ptr [esp + 0x2ec]
            or bl, dl
            mov byte ptr [eax + 0x10], bl
            xor ebx, ebx
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f2dac:
            cmp ecx, 3
            ja L004f301f
            jmp dword ptr [ecx*4 + 0x4f3540]
            test edx, edx
            je L004f2de2
            mov eax, dword ptr [esp + 0x15c]
            mov edi, dword ptr [esp + 0x2ec]
            mov dl, byte ptr [eax + 0x10]
            or dl, 4
            xor ebx, ebx
            mov byte ptr [eax + 0x10], dl
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f2de2:
            mov edi, dword ptr [esp + 0x2ec]
            test edi, edi
            je L004f3026
            mov eax, dword ptr [esp + 0x15c]
            mov edx, dword ptr [esi + 0x98]
            cmp edx, eax
            jne L004f2e0b
            or byte ptr [esi + 0xa0], 4
            jmp L004f2e1a
    L004f2e0b:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f2e1a
            or byte ptr [esi + 0xa1], 4
    L004f2e1a:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f2e31
            mov al, byte ptr [esi + 0xa0]
            or al, 4
            jmp L004f2fe1
    L004f2e31:
            mov al, byte ptr [esi + 0xa1]
            or al, 4
            jmp L004f3004
            test edx, edx
            je L004f2e64
            mov eax, dword ptr [esp + 0x12c]
            mov edi, dword ptr [esp + 0x2ec]
            mov dl, byte ptr [eax + 0x10]
            or dl, 1
            xor ebx, ebx
            mov byte ptr [eax + 0x10], dl
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f2e64:
            mov edi, dword ptr [esp + 0x2ec]
            test edi, edi
            je L004f3026
            mov eax, dword ptr [esp + 0x12c]
            mov edx, dword ptr [esi + 0x98]
            cmp edx, eax
            jne L004f2e8d
            or byte ptr [esi + 0xa0], 1
            jmp L004f2e9c
    L004f2e8d:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f2e9c
            or byte ptr [esi + 0xa1], 1
    L004f2e9c:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f2eb0
            mov al, byte ptr [esi + 0xa0]
            or al, 1
            jmp L004f2f2d
    L004f2eb0:
            mov al, byte ptr [esi + 0xa1]
            or al, 1
            jmp L004f2f53
            test edx, edx
            je L004f2ee3
            mov eax, dword ptr [esp + 0x12c]
            mov edi, dword ptr [esp + 0x2ec]
            mov dl, byte ptr [eax + 0x10]
            or dl, 2
            xor ebx, ebx
            mov byte ptr [eax + 0x10], dl
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f2ee3:
            mov edi, dword ptr [esp + 0x2ec]
            test edi, edi
            je L004f3026
            mov eax, dword ptr [esp + 0x12c]
            mov edx, dword ptr [esi + 0x98]
            cmp edx, eax
            jne L004f2f0c
            or byte ptr [esi + 0xa0], 2
            jmp L004f2f1b
    L004f2f0c:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f2f1b
            or byte ptr [esi + 0xa1], 2
    L004f2f1b:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f2f4b
            mov al, byte ptr [esi + 0xa0]
            or al, 2
    L004f2f2d:
            mov byte ptr [esi + 0xa0], al
            mov eax, dword ptr [esp + 0x12c]
            xor ebx, ebx
            mov dword ptr [esi + 0x98], eax
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f2f4b:
            mov al, byte ptr [esi + 0xa1]
            or al, 2
    L004f2f53:
            mov byte ptr [esi + 0xa1], al
            mov edx, dword ptr [esp + 0x12c]
            xor ebx, ebx
            mov dword ptr [esi + 0x9c], edx
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
            test edx, edx
            je L004f2f97
            mov eax, dword ptr [esp + 0x15c]
            mov edi, dword ptr [esp + 0x2ec]
            mov dl, byte ptr [eax + 0x10]
            or dl, 2
            xor ebx, ebx
            mov byte ptr [eax + 0x10], dl
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f2f97:
            mov edi, dword ptr [esp + 0x2ec]
            test edi, edi
            je L004f3026
            mov eax, dword ptr [esp + 0x15c]
            mov edx, dword ptr [esi + 0x98]
            cmp edx, eax
            jne L004f2fc0
            or byte ptr [esi + 0xa0], 2
            jmp L004f2fcf
    L004f2fc0:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f2fcf
            or byte ptr [esi + 0xa1], 2
    L004f2fcf:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f2ffc
            mov al, byte ptr [esi + 0xa0]
            or al, 2
    L004f2fe1:
            mov byte ptr [esi + 0xa0], al
            mov eax, dword ptr [esp + 0x15c]
            xor ebx, ebx
            mov dword ptr [esi + 0x98], eax
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f2ffc:
            mov al, byte ptr [esi + 0xa1]
            or al, 2
    L004f3004:
            mov byte ptr [esi + 0xa1], al
            mov edx, dword ptr [esp + 0x15c]
            xor ebx, ebx
            mov dword ptr [esi + 0x9c], edx
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f301f:
            mov edi, dword ptr [esp + 0x2ec]
    L004f3026:
            xor ebx, ebx
            mov dword ptr [esp + 0x10], ebx
            jmp L004f3035
    L004f302e:
            mov ecx, dword ptr [esp + 0x2e8]
    L004f3035:
            cmp ebx, ecx
            je L004f34d4
            mov al, byte ptr [esp + ebx + 0x1c]
            test al, al
            je L004f34d4
            mov ecx, dword ptr [esp + ebx*4 + 0x160]
            mov eax, dword ptr [esp + ebx*4 + 0x170]
            lea ecx, [ecx + ecx*4]
            lea eax, [eax + eax*4]
            shl ecx, 3
            shl eax, 3
            fld dword ptr [esp + ecx + 0x180]
            fadd dword ptr [esp + eax + 0x180]
            fld dword ptr [esp + ecx + 0x184]
            fadd dword ptr [esp + eax + 0x184]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [esp + ecx + 0x188]
            fadd dword ptr [esp + eax + 0x188]
            lea eax, [ebx + 2]
            cdq
            fstp dword ptr [esp + 0x6c]
            xor eax, edx
            fmul qword ptr [gDOUBLE_0058af88]
            fstp dword ptr [esp + 0x64]
            sub eax, edx
            fld dword ptr [esp + 0x68]
            and eax, 3
            fmul qword ptr [gDOUBLE_0058af88]
            fstp dword ptr [esp + 0x68]
            xor eax, edx
            fld dword ptr [esp + 0x6c]
            mov ebp, eax
            fmul qword ptr [gDOUBLE_0058af88]
            sub ebp, edx
            fstp dword ptr [esp + 0x6c]
            mov eax, dword ptr [esp + ebp*4 + 0x170]
            mov ecx, dword ptr [esp + ebp*4 + 0x160]
            lea eax, [eax + eax*4]
            lea ecx, [ecx + ecx*4]
            shl eax, 3
            shl ecx, 3
            fld dword ptr [esp + eax + 0x180]
            fadd dword ptr [esp + ecx + 0x180]
            fmul qword ptr [gDOUBLE_0058af88]
            fld dword ptr [esp + eax + 0x184]
            fadd dword ptr [esp + ecx + 0x184]
            fmul qword ptr [gDOUBLE_0058af88]
            fld dword ptr [esp + eax + 0x188]
            fadd dword ptr [esp + ecx + 0x188]
            fmul qword ptr [gDOUBLE_0058af88]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x6c]
            fxch st(2)
            fsubrp st(5), st(0)
            fsub st(0), st(3)
            fxch st(1)
            fsub st(0), st(2)
            fxch st(4)
            fmul qword ptr [gDouble_0058aee8]
            fxch st(1)
            fmul qword ptr [gDouble_0058aee8]
            fxch st(4)
            fmul qword ptr [gDouble_0058aee8]
            fxch st(1)
            fxch st(4)
            fst dword ptr [esp + 0x4c]
            fxch st(1)
            fst dword ptr [esp + 0x50]
            fxch st(4)
            fadd dword ptr [esp + 0x64]
            fxch st(1)
            fadd dword ptr [esp + 0x68]
            fxch st(4)
            fadd dword ptr [esp + 0x6c]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fxch st(3)
            fstp dword ptr [esp + 0x68]
            mov ecx, dword ptr [esp + 0x2d4]
            lea eax, [esp + 0x224]
            fxch st(2)
            fstp dword ptr [esp + 0x6c]
            fxch st(1)
            fstp st(0)
            push 0
            push eax
            lea edx, [esp + 0x6c]
            fstp st(0)
            call FUN_004f4c70
            test eax, eax
            je L004f34d4
            mov ecx, dword ptr [esp + 0x70]
            test ecx, ecx
            je L004f31f9
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f31ca
            mov edx, dword ptr [esi + 0x9c]
            test edx, edx
            je L004f31f9
            test eax, eax
            je L004f31d8
    L004f31ca:
            mov cl, byte ptr [esi + 0xa0]
            mov dl, byte ptr [eax + 0x10]
            or dl, cl
            mov byte ptr [eax + 0x10], dl
    L004f31d8:
            mov eax, dword ptr [esi + 0x9c]
            test eax, eax
            je L004f3410
            mov dl, byte ptr [esi + 0xa1]
            mov cl, byte ptr [eax + 0x10]
            or cl, dl
            mov byte ptr [eax + 0x10], cl
            jmp L004f3410
    L004f31f9:
            cmp ebx, 3
            ja L004f3410
            jmp dword ptr [ebx*4 + 0x4f3550]
            test ecx, ecx
            je L004f321d
            mov eax, dword ptr [esp + 0x15c]
            or byte ptr [eax + 0x10], 4
            jmp L004f3410
    L004f321d:
            test edi, edi
            je L004f3410
            mov eax, dword ptr [esp + 0x15c]
            mov ecx, dword ptr [esi + 0x98]
            cmp ecx, eax
            jne L004f323f
            or byte ptr [esi + 0xa0], 4
            jmp L004f324e
    L004f323f:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f324e
            or byte ptr [esi + 0xa1], 4
    L004f324e:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f3265
            mov al, byte ptr [esi + 0xa0]
            or al, 4
            jmp L004f33e0
    L004f3265:
            mov al, byte ptr [esi + 0xa1]
            or al, 4
            jmp L004f33fd
            test ecx, ecx
            je L004f3286
            mov eax, dword ptr [esp + 0x12c]
            or byte ptr [eax + 0x10], 1
            jmp L004f3410
    L004f3286:
            test edi, edi
            je L004f3410
            mov eax, dword ptr [esp + 0x12c]
            mov ecx, dword ptr [esi + 0x98]
            cmp ecx, eax
            jne L004f32a8
            or byte ptr [esi + 0xa0], 1
            jmp L004f32b7
    L004f32a8:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f32b7
            or byte ptr [esi + 0xa1], 1
    L004f32b7:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f32e1
            mov al, byte ptr [esi + 0xa0]
            or al, 1
            mov byte ptr [esi + 0xa0], al
            mov edx, dword ptr [esp + 0x12c]
            mov dword ptr [esi + 0x98], edx
            jmp L004f3410
    L004f32e1:
            mov al, byte ptr [esi + 0xa1]
            or al, 1
            mov byte ptr [esi + 0xa1], al
            mov eax, dword ptr [esp + 0x12c]
            mov dword ptr [esi + 0x9c], eax
            jmp L004f3410
            test ecx, ecx
            je L004f3315
            mov eax, dword ptr [esp + 0x12c]
            or byte ptr [eax + 0x10], 2
            jmp L004f3410
    L004f3315:
            test edi, edi
            je L004f3410
            mov eax, dword ptr [esp + 0x12c]
            mov ecx, dword ptr [esi + 0x98]
            cmp ecx, eax
            jne L004f3337
            or byte ptr [esi + 0xa0], 2
            jmp L004f3346
    L004f3337:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f3346
            or byte ptr [esi + 0xa1], 2
    L004f3346:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f3370
            mov al, byte ptr [esi + 0xa0]
            or al, 2
            mov byte ptr [esi + 0xa0], al
            mov ecx, dword ptr [esp + 0x12c]
            mov dword ptr [esi + 0x98], ecx
            jmp L004f3410
    L004f3370:
            mov al, byte ptr [esi + 0xa1]
            or al, 2
            mov byte ptr [esi + 0xa1], al
            mov edx, dword ptr [esp + 0x12c]
            mov dword ptr [esi + 0x9c], edx
            jmp L004f3410
            test ecx, ecx
            je L004f33a1
            mov eax, dword ptr [esp + 0x15c]
            or byte ptr [eax + 0x10], 2
            jmp L004f3410
    L004f33a1:
            test edi, edi
            je L004f3410
            mov eax, dword ptr [esp + 0x15c]
            mov ecx, dword ptr [esi + 0x98]
            cmp ecx, eax
            jne L004f33bf
            or byte ptr [esi + 0xa0], 2
            jmp L004f33ce
    L004f33bf:
            cmp dword ptr [esi + 0x9c], eax
            jne L004f33ce
            or byte ptr [esi + 0xa1], 2
    L004f33ce:
            mov eax, dword ptr [esi + 0x98]
            test eax, eax
            jne L004f33f5
            mov al, byte ptr [esi + 0xa0]
            or al, 2
    L004f33e0:
            mov byte ptr [esi + 0xa0], al
            mov eax, dword ptr [esp + 0x15c]
            mov dword ptr [esi + 0x98], eax
            jmp L004f3410
    L004f33f5:
            mov al, byte ptr [esi + 0xa1]
            or al, 2
    L004f33fd:
            mov byte ptr [esi + 0xa1], al
            mov ecx, dword ptr [esp + 0x15c]
            mov dword ptr [esi + 0x9c], ecx
    L004f3410:
            mov edx, dword ptr [esp + 0x2d0]
            mov al, byte ptr [edx + 0x2dc]
            test al, al
            je L004f3470
            mov edi, dword ptr [gCount_track_smashable_environment_specs]
            mov eax, dword ptr [gTrack_smashable_environment_specs]
            xor edx, edx
            test edi, edi
            jle L004f3469
            mov ebx, dword ptr [esp + 0x224]
    L004f3439:
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            jne L004f3452
            cmp dword ptr [eax + 4], ebx
            jne L004f3452
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, 2
            je L004f345e
            cmp ecx, 1
            je L004f345e
    L004f3452:
            inc edx
            add eax, 0x2e0
            cmp edx, edi
            jl L004f3439
            jmp L004f3465
    L004f345e:
            mov dword ptr [esp + 0x2d0], eax
    L004f3465:
            mov ebx, dword ptr [esp + 0x10]
    L004f3469:
            mov edi, dword ptr [esp + 0x2ec]
    L004f3470:
            mov eax, dword ptr [esp + 0x2f4]
            mov edx, dword ptr [esp + 0x2e4]
            lea ecx, [esp + 0x220]
            push eax
            mov eax, dword ptr [esp + 0x2e4]
            push ecx
            push edi
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x2ec]
            lea ecx, [esp + 0x78]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x2ec]
            lea eax, [esp + 0x240]
            push edx
            mov edx, dword ptr [esp + 0x2ec]
            push eax
            mov eax, dword ptr [esp + 0x2ec]
            push ecx
            mov ecx, dword ptr [esp + 0xb8]
            push edx
            mov edx, dword ptr [esp + 0xe4]
            push eax
            call L004f18d0
            fstp st(0)
    L004f34d4:
            inc ebx
            cmp ebx, 4
            mov dword ptr [esp + 0x10], ebx
            jl L004f302e
    L004f34e2:
            fld dword ptr [esp + 0xcc]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2b4
            ret 0x30
    L004f34f6:
            xor edi, edi
            mov di, word ptr [eax + 4]
            mov eax, dword ptr [esp + 0x14]
            shl edi, 5
            add edi, eax
            mov dword ptr [esp + 0x54], edi
            jmp L004f1ff4
    L004f350e:
            xor edi, edi
            mov di, word ptr [eax + 2]
            mov eax, dword ptr [esp + 0x14]
            shl edi, 5
            add edi, eax
            mov dword ptr [esp + 0x54], edi
            jmp L004f1ff4
    L004f3526:
            xor edi, edi
            mov di, word ptr [eax]
            mov eax, dword ptr [esp + 0x14]
            shl edi, 5
            add edi, eax
            mov dword ptr [esp + 0x54], edi
            jmp L004f1ff4
            lea ecx, [ecx]
            _emit 0xbc
            _emit 0x2d
            _emit 0x4f
            _emit 0x00
            _emit 0x3e
            _emit 0x2e
            _emit 0x4f
            _emit 0x00
            _emit 0xbd
            _emit 0x2e
            _emit 0x4f
            _emit 0x00
            _emit 0x71
            _emit 0x2f
            _emit 0x4f
            _emit 0x00
            _emit 0x09
            _emit 0x32
            _emit 0x4f
            _emit 0x00
            _emit 0x72
            _emit 0x32
            _emit 0x4f
            _emit 0x00
            _emit 0x01
            _emit 0x33
            _emit 0x4f
            _emit 0x00
            _emit 0x90
            _emit 0x33
            _emit 0x4f
            _emit 0x00
    }
}
