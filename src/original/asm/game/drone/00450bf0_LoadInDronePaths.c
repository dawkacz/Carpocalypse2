/* Original assembly of LoadInDronePaths. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00450bf0
void C2_NAKED C2_HOOK_FASTCALL LoadInDronePaths(FILE* pF) {
    __asm {
            sub esp, 0x23c
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            push offset gMatchData_005950f4
            mov dword ptr [esp + 0x14], ebp
            call DoNotDprintf
            add esp, 4
    L00450c0d:
            lea edx, [esp + 0x4c]
            mov ecx, ebp
            call GetALineAndDontArgue
            mov edi, eax
            test edi, edi
            je L00450c5c
            lea esi, [esp + 0x4c]
            mov ecx, offset gMatchFloat_005950dc
    L00450c27:
            mov al, byte ptr [ecx]
            mov bl, byte ptr [esi]
            mov dl, al
            cmp al, bl
            jne L00450c4f
            test dl, dl
            je L00450c4b
            mov al, byte ptr [ecx + 1]
            mov bl, byte ptr [esi + 1]
            mov dl, al
            cmp al, bl
            jne L00450c4f
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L00450c27
    L00450c4b:
            xor ecx, ecx
            jmp L00450c54
    L00450c4f:
            sbb ecx, ecx
            sbb ecx, -1
    L00450c54:
            test ecx, ecx
            jne L00450c0d
            test edi, edi
            jne L00450c66
    L00450c5c:
            mov ecx, offset gMatchData_005950b0
            call PDFatalError
    L00450c66:
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [gCount_drones], 0
            test eax, eax
            mov dword ptr [gCount_drone_path_nodes], 0
            jne L00450f57
            mov eax, dword ptr [gTraffic_disabled]
            test eax, eax
            jne L00450f57
            mov ecx, ebp
            call GetAnInt
            test eax, eax
            jle L00450f57
            cmp eax, 2
            je L00450cb2
            mov ecx, offset gMatchFloat_00595090
            call PDFatalError
    L00450cb2:
            mov ecx, ebp
            call GetAnInt
            test eax, eax
            mov dword ptr [gCount_drone_path_nodes], eax
            je L00450ce6
            lea ecx, [eax + eax*8]
            push 0xeb
            lea edx, [eax + ecx*2]
            lea eax, [eax + edx*4]
            shl eax, 2
            push eax
            call BrMemAllocate
            mov dword ptr [gDrone_path_nodes], eax
            mov eax, dword ptr [gCount_drone_path_nodes]
            add esp, 8
    L00450ce6:
            xor ebx, ebx
            test eax, eax
            mov dword ptr [esp + 0x18], ebx
            jle L00450f57
            mov dword ptr [esp + 0x14], ebx
    L00450cf8:
            mov ecx, dword ptr [gDrone_path_nodes]
            mov edx, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x10]
            lea eax, [esp + 0x1c]
            lea ebp, [ecx + edx]
            push eax
            mov edx, 3
            mov ecx, esi
            call GetNScalars
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [ebp], ecx
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [ebp + 4], edx
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [ebp + 8], eax
            lea edx, [esp + 0x4c]
            mov ecx, esi
            mov byte ptr [esp + 0x4c], 0
            call GetAString
            lea edx, [esp + 0x4c]
            lea ecx, [esp + 0x4c]
            call Uppercaseificate
            or ecx, 0xffffffff
            lea edi, [esp + 0x4c]
            xor eax, eax
            mov word ptr [ebp + 0x130], cx
            repne scasb
            not ecx
            dec ecx
            je L0045104b
            mov esi, 0x58f3bc
            lea eax, [esp + 0x4c]
    L00450d70:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00450d94
            test cl, cl
            je L00450d90
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00450d94
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00450d70
    L00450d90:
            xor eax, eax
            jmp L00450d99
    L00450d94:
            sbb eax, eax
            sbb eax, -1
    L00450d99:
            test eax, eax
            je L00450e30
            mov eax, dword ptr [gCount_drone_forms]
            xor edi, edi
            test eax, eax
            jle L00450dff
            mov edx, offset gDrone_forms
    L00450db1:
            mov esi, edx
            lea eax, [esp + 0x4c]
    L00450db7:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L00450ddb
            test cl, cl
            je L00450dd7
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00450ddb
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00450db7
    L00450dd7:
            xor eax, eax
            jmp L00450de0
    L00450ddb:
            sbb eax, eax
            sbb eax, -1
    L00450de0:
            test eax, eax
            jne L00450deb
            mov word ptr [ebp + 0x130], di
    L00450deb:
            mov eax, dword ptr [gCount_drone_forms]
            inc edi
            add edx, 0x88
            cmp edi, eax
            jl L00450db1
            mov ebx, dword ptr [esp + 0x18]
    L00450dff:
            cmp word ptr [ebp + 0x130], 0
            jge L00450e30
            lea eax, [esp + 0x4c]
            push ebx
            push eax
            lea ecx, [esp + 0x154]
            push offset gMatchFloat_0059505c
            push ecx
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x14c]
            call PDFatalError
    L00450e30:
            mov esi, dword ptr [esp + 0x10]
    L00450e34:
            lea eax, [esp + 0x1c]
            mov edx, 1
            push eax
            mov ecx, esi
            call GetNScalars
            fld dword ptr [esp + 0x1c]
            call _ftol
            mov ecx, esi
            mov byte ptr [ebp + 0x12e], al
            call GetAnInt
            cmp ax, 8
            mov word ptr [ebp + 0x12c], ax
            jbe L00450e84
            push ebx
            lea ecx, [esp + 0x50]
            push offset gMatchFloat_00595030
            push ecx
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x4c]
            call PDFatalError
    L00450e84:
            xor edi, edi
            cmp word ptr [ebp + 0x12c], di
            jbe L00450ef5
            lea esi, [ebp + 0xe]
    L00450e92:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x1c]
            push edx
            mov edx, 4
            call GetNScalars
            fld dword ptr [esp + 0x1c]
            call _ftol
            mov word ptr [esi - 2], ax
            fld dword ptr [esp + 0x20]
            call _ftol
            mov word ptr [esi], ax
            fld dword ptr [esp + 0x24]
            call _ftol
            mov byte ptr [esi + 0x1f], al
            fld dword ptr [esp + 0x28]
            call _ftol
            cmp al, 7
            mov byte ptr [esi + 0x1e], al
            jbe L00450ee4
            mov ecx, offset gMatchData_00595010
            call PDEnterDebugger
    L00450ee4:
            xor eax, eax
            inc edi
            mov ax, word ptr [ebp + 0x12c]
            add esi, 0x24
            cmp edi, eax
            jl L00450e92
    L00450ef5:
            cmp word ptr [ebp + 0x130], 0
            jl L00450f33
            mov eax, dword ptr [gCount_drones]
            cmp eax, 0xc8
            jge L00450f13
            inc eax
            mov dword ptr [gCount_drones], eax
            jmp L00450f33
    L00450f13:
            push 0xc8
            lea ecx, [esp + 0x50]
            push offset gMatchFloat_00594fec
            push ecx
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x4c]
            call PDFatalError
    L00450f33:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [gCount_drone_path_nodes]
            inc ebx
            add ecx, 0x134
            cmp ebx, eax
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x14], ecx
            jl L00450cf8
            mov ebp, dword ptr [esp + 0x10]
    L00450f57:
            lea edx, [esp + 0x4c]
            mov ecx, ebp
            call GetALineAndDontArgue
            test eax, eax
            je L00450fa0
            lea esi, [esp + 0x4c]
            mov eax, offset gMatchFloat_00594fd8
    L00450f6f:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00450f97
            test cl, cl
            je L00450f93
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00450f97
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00450f6f
    L00450f93:
            xor eax, eax
            jmp L00450f9c
    L00450f97:
            sbb eax, eax
            sbb eax, -1
    L00450f9c:
            test eax, eax
            jne L00450f57
    L00450fa0:
            call PreprocessDronePaths
            mov ecx, dword ptr [gCount_drones]
            xor ebp, ebp
            mov eax, ecx
            push 0xea
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            shl ecx, 3
            push ecx
            call BrMemAllocate
            mov dword ptr [gDrone_specs], eax
            mov eax, dword ptr [gCount_drone_path_nodes]
            add esp, 8
            xor edi, edi
            test eax, eax
            jle L0045101f
            xor esi, esi
            xor ebx, ebx
    L00450fdf:
            mov edx, dword ptr [gDrone_path_nodes]
            cmp word ptr [edx + ebx + 0x130], 0
            jl L0045100f
            mov eax, dword ptr [gDrone_specs]
            mov edx, edi
            lea ecx, [eax + esi]
            call InitDroneSpec
            mov ecx, dword ptr [gDrone_specs]
            mov dword ptr [ecx + esi], ebp
            inc ebp
            add esi, 0x5d8
    L0045100f:
            mov eax, dword ptr [gCount_drone_path_nodes]
            inc edi
            add ebx, 0x134
            cmp edi, eax
            jl L00450fdf
    L0045101f:
            push offset gMatchFloat_00594fb4
            call DoNotDprintf
            mov edx, dword ptr [gCount_drone_path_nodes]
            add esp, 4
            push edx
            push offset gMatchString_00594fa8
            call DoNotDprintf
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x23c
            ret
    L0045104b:
            push ebx
            lea edx, [esp + 0x50]
            push offset gMatchData_00594f68
            push edx
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x4c]
            call PDFatalError
            jmp L00450e34
            nop
            nop
            nop
            nop
    }
}
