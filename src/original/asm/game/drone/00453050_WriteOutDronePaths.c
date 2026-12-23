/* Original assembly of WriteOutDronePaths. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00453050
void C2_NAKED C2_HOOK_FASTCALL WriteOutDronePaths(void) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            mov eax, dword ptr [gDrone_path_output_ready]
            sub esp, 0x118
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L00453115
            xor esi, esi
            lea eax, [esp + 0x18]
            push esi
            push offset gMatchString_005954d8
            push eax
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x18]
            mov edx, offset gApplication_path
            push ecx
            lea ecx, [esp + 0x2c]
            call PathCat
            mov edx, offset gMatchData_005954d4
            lea ecx, [esp + 0x28]
            call DRfopen
            test eax, eax
            je L004530e7
    L004530a7:
            mov ecx, eax
            call PFfclose
            inc esi
            lea edx, [esp + 0x18]
            push esi
            push offset gMatchString_005954d8
            push edx
            call sprintf
            add esp, 0xc
            lea eax, [esp + 0x18]
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x28]
            push eax
            call PathCat
            mov edx, offset gMatchData_005954d4
            lea ecx, [esp + 0x28]
            call DRfopen
            test eax, eax
            jne L004530a7
    L004530e7:
            lea edi, [esp + 0x28]
            or ecx, 0xffffffff
            xor eax, eax
            mov dword ptr [gDrone_path_output_ready], 1
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gDrone_path_output_name
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L00453115:
            mov edx, 0x5954d0
            mov ecx, offset gDrone_path_output_name
            call DRfopen
            mov ebx, eax
            test ebx, ebx
            je L004532c2
            push offset gMatchFloat_005950dc
            push offset gMatchData_005954cc
            push ebx
            call fprintf
            add esp, 0xc
            push 2
            push offset gMatchFloat_005954b8
            push ebx
            call fprintf
            mov eax, dword ptr [gCount_drone_path_nodes]
            add esp, 0xc
            push eax
            push offset gMatchFloat_005954a4
            push ebx
            call fprintf
            mov eax, dword ptr [gCount_drone_path_nodes]
            add esp, 0xc
            xor esi, esi
            test eax, eax
            mov dword ptr [esp + 0x14], esi
            jle L004532a0
            xor edi, edi
    L0045317a:
            push esi
            push offset gMatchFloat_00595498
            push ebx
            call fprintf
            mov eax, dword ptr [gDrone_path_nodes]
            add esp, 0xc
            sub esp, 8
            fld dword ptr [eax + edi + 8]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [eax + edi + 4]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [eax + edi]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_00595484
            push ebx
            call fprintf
            mov ecx, dword ptr [gDrone_path_nodes]
            add esp, 0x20
            mov ax, word ptr [ecx + edi + 0x130]
            test ax, ax
            jl L004531e0
            movsx eax, ax
            mov edx, eax
            shl edx, 4
            add edx, eax
            lea eax, [edx*8 + gDrone_forms]
            push eax
            jmp L004531e5
    L004531e0:
            push 0x58f3bc
    L004531e5:
            push offset gMatchData_0059547c
            push ebx
            call fprintf
            mov edx, dword ptr [gDrone_path_nodes]
            xor ecx, ecx
            add esp, 0xc
            mov cl, byte ptr [edx + edi + 0x12e]
            push ecx
            push offset gMatchData_00595474
            push ebx
            call fprintf
            mov ecx, dword ptr [gDrone_path_nodes]
            xor eax, eax
            add esp, 0xc
            mov ax, word ptr [ecx + edi + 0x12c]
            push eax
            push offset gMatchData_00595474
            push ebx
            call fprintf
            mov eax, dword ptr [gDrone_path_nodes]
            xor ebp, ebp
            add esp, 0xc
            cmp word ptr [eax + edi + 0x12c], bp
            jbe L00453288
            mov esi, edi
    L00453243:
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax + esi + 0x2c]
            mov cl, byte ptr [eax + esi + 0x2d]
            push edx
            xor edx, edx
            mov dx, word ptr [eax + esi + 0xe]
            push ecx
            movsx eax, word ptr [eax + esi + 0xc]
            push edx
            push eax
            push offset gMatchFloat_00595460
            push ebx
            call fprintf
            mov eax, dword ptr [gDrone_path_nodes]
            xor ecx, ecx
            add esp, 0x18
            inc ebp
            mov cx, word ptr [eax + edi + 0x12c]
            add esi, 0x24
            cmp ebp, ecx
            jl L00453243
            mov esi, dword ptr [esp + 0x14]
    L00453288:
            mov eax, dword ptr [gCount_drone_path_nodes]
            inc esi
            add edi, 0x134
            cmp esi, eax
            mov dword ptr [esp + 0x14], esi
            jl L0045317a
    L004532a0:
            push offset gMatchFloat_00594fd8
            push offset gMatchData_00595458
            push ebx
            call fprintf
            add esp, 0xc
            mov ecx, ebx
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
    L004532c2:
            mov ecx, offset gMatchFloat_00595430
            call PDFatalError
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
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
