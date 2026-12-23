/* Original assembly of DoInstruments. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044aad0
void C2_NAKED C2_HOOK_FASTCALL DoInstruments(tU32 pThe_time) {
    __asm {
            mov ecx, dword ptr [gCar_to_view]
            sub esp, 0x38
            test ecx, ecx
            push ebx
            push ebp
            push esi
            push edi
            je L0044b03c
            cmp dword ptr [ecx + 0xc], 5
            jle L0044b03c
            fld dword ptr [ecx + 0x4a4]
            fmul dword ptr [gFLOAT_00589d28]
            fmul qword ptr [gMatchDouble_00589d30]
            fst qword ptr [esp + 0x30]
            fcomp qword ptr [gMatchData_00589d38]
            fnstsw ax
            test ah, 1
            je L0044ab22
            mov dword ptr [esp + 0x30], 0
            mov dword ptr [esp + 0x34], 0
    L0044ab22:
            mov eax, dword ptr [gHeadup_detail_level]
            test eax, eax
            je L0044b001
            cmp eax, 3
            je L0044b001
            mov eax, dword ptr [gProgram_state+0x4c]
            mov edi, 2
            test eax, eax
            je L0044ab6e
            mov edx, dword ptr [gProgram_state+0x50]
            test edx, edx
            jl L0044ab6e
            cmp dword ptr [gProgram_state+0x90], edi
            jne L0044b03c
            mov ebx, dword ptr [gScreen_wobble_x]
            mov ebp, dword ptr [gScreen_wobble_y]
            mov dword ptr [esp + 0x20], ebx
            jmp L0044ab76
    L0044ab6e:
            xor ebx, ebx
            xor ebp, ebp
            mov dword ptr [esp + 0x20], ebx
    L0044ab76:
            mov edx, dword ptr [eax*4 + gProgram_state+0x368]
            mov dword ptr [esp + 0x18], ebp
            test edx, edx
            push 0xb
            jge L0044abe4
            fld dword ptr [ecx + 0x1340]
            call _ftol
            push eax
            call sub_576c00
            mov eax, dword ptr [eax*4 + gRevs]
            mov dword ptr [esp + 0x44], edx
            xor edx, edx
            add esp, 8
            mov dx, word ptr [eax + 0x36]
            mov ecx, dword ptr [gProgram_state+0x4c]
            push edx
            xor edx, edx
            mov dx, word ptr [eax + 0x34]
            push edx
            mov edx, dword ptr [gCurrent_rev]
            push 0
            push 0
            push eax
            mov eax, dword ptr [ecx*4 + gProgram_state+0x338]
            mov ecx, dword ptr [ecx*4 + gProgram_state+0x330]
            add eax, ebp
            add ecx, ebx
            push eax
            push ecx
            push edx
            call BrPixelmapRectangleCopy
            add esp, 0x20
            jmp L0044ac35
    L0044abe4:
            mov eax, dword ptr [ecx + 0x2ec]
            push eax
            call sub_576c00
            mov ecx, dword ptr [gCar_to_view]
            add esp, 8
            mov dword ptr [esp + 0x3c], edx
            fld dword ptr [ecx + 0x1340]
            push eax
            call _ftol
            push eax
            call sub_576c00
            add esp, 8
            mov dword ptr [esp + 0x3c], edx
            test eax, eax
            jge L0044ac1e
            xor eax, eax
            jmp L0044ac28
    L0044ac1e:
            cmp eax, 0xb
            jle L0044ac28
            mov eax, 0xb
    L0044ac28:
            mov edx, dword ptr [eax*4 + gRevs]
            mov dword ptr [gCurrent_rev], edx
    L0044ac35:
            mov esi, dword ptr [gProgram_state+0x4c]
            test esi, esi
            je L0044ac50
            mov eax, dword ptr [gProgram_state+0x50]
            test eax, eax
            jl L0044ac50
            cmp dword ptr [gProgram_state+0x90], edi
            jne L0044aca6
    L0044ac50:
            mov eax, dword ptr [gCar_to_view]
            mov edx, dword ptr [eax + 0x135c]
            test edx, edx
            jge L0044ac62
            or edx, 0xffffffff
    L0044ac62:
            mov ecx, dword ptr [gProgram_state+0x254]
            mov ax, word ptr [ecx + 0x36]
            mov di, word ptr [ecx + 0x34]
            shr ax, 3
            inc edx
            push eax
            imul edx, eax
            push edi
            push edx
            mov dx, word ptr [esi*4 + gProgram_state+0x388]
            push 0
            push ecx
            mov cx, word ptr [esi*4 + gProgram_state+0x390]
            add cx, bp
            add dx, bx
            push ecx
            mov ecx, dword ptr [gCurrent_rev]
            call DRPixelmapRectangleMaskedCopy
            mov esi, dword ptr [gProgram_state+0x4c]
    L0044aca6:
            mov eax, dword ptr [esi*4 + gProgram_state+0x310]
            mov edi, dword ptr [esi*4 + gProgram_state+0x204]
            test eax, eax
            jge L0044ad07
            test edi, edi
            je L0044b03c
            fld qword ptr [esp + 0x30]
            push 1
            push 3
            call _ftol
            mov edx, dword ptr [esi*4 + gProgram_state+0x300]
            mov ecx, dword ptr [esi*4 + gProgram_state+0x2e0]
            push eax
            mov eax, dword ptr [esi*4 + gProgram_state+0x2f8]
            push edx
            mov edx, dword ptr [esi*4 + gProgram_state+0x2d8]
            add ecx, ebp
            push eax
            add edx, ebx
            push ecx
            push edx
            mov edx, dword ptr [gCurrent_rev]
            mov ecx, edi
            call DrawNumberAt
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
    L0044ad07:
            test edi, edi
            je L0044ad4f
            test esi, esi
            je L0044ad18
            mov eax, dword ptr [gProgram_state+0x50]
            test eax, eax
            jge L0044ad4f
    L0044ad18:
            mov ax, word ptr [edi + 0x36]
            mov cx, word ptr [edi + 0x34]
            mov dx, word ptr [esi*4 + gProgram_state+0x2e0]
            push eax
            push ecx
            mov ecx, dword ptr [gCurrent_rev]
            push 0
            push 0
            add dx, bp
            push edi
            push edx
            mov dx, word ptr [esi*4 + gProgram_state+0x2d8]
            add dx, bx
            call DRPixelmapRectangleMaskedCopy
            mov esi, dword ptr [gProgram_state+0x4c]
    L0044ad4f:
            fild dword ptr [gProgram_state+0x410]
            fld qword ptr [esp + 0x30]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0044ad6f
            shl esi, 2
            fstp st(0)
            fild dword ptr [esi + gProgram_state+0x320]
            jmp L0044ad98
    L0044ad6f:
            shl esi, 2
            mov eax, dword ptr [esi + gProgram_state+0x318]
            mov ecx, dword ptr [esi + gProgram_state+0x320]
            mov dword ptr [esp + 0x28], eax
            sub ecx, eax
            fild dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            fmul qword ptr [esp + 0x30]
            fdivrp st(2), st(0)
            faddp st(1), st(0)
    L0044ad98:
            fmul qword ptr [gMatchDouble_00589d40]
            fcom qword ptr [gMatchData_00589d38]
            fnstsw ax
            test ah, 1
            je L0044adb3
            fsub qword ptr [gMatchDouble_00589d48]
            jmp L0044adc6
    L0044adb3:
            fcom qword ptr [gMatchDouble_00589d50]
            fnstsw ax
            test ah, 1
            jne L0044adc6
            fsub qword ptr [gMatchDouble_00589d50]
    L0044adc6:
            fld qword ptr [gMatchDouble_00589d58]
            fsub st(0), st(1)
            fld st(0)
            fcomp qword ptr [gMatchData_00589d38]
            fnstsw ax
            test ah, 1
            je L0044ade3
            fsub qword ptr [gMatchDouble_00589d48]
    L0044ade3:
            fcom qword ptr [gMatchDouble_00589d60]
            fnstsw ax
            test ah, 0x41
            jne L0044ae13
            fld qword ptr [gMatchDouble_00589d50]
            fsub st(0), st(1)
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            shl eax, 2
            mov edx, offset gCosine_array
            sub edx, eax
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            jmp L0044ae8a
    L0044ae13:
            fcom qword ptr [gMatchDouble_00589d70]
            fnstsw ax
            test ah, 0x41
            jne L0044ae41
            fsub qword ptr [gMatchDouble_00589d70]
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            mov ecx, offset gCosine_array
            shl eax, 2
            sub ecx, eax
            _emit 0xd9
        _emit 0x01
            fchs
            jmp L0044ae8a
    L0044ae41:
            fcom qword ptr [gMatchDouble_00589d58]
            fnstsw ax
            test ah, 0x41
            jne L0044ae73
            fld qword ptr [gMatchDouble_00589d70]
            fsub st(0), st(1)
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            mov edx, offset gCosine_array
            shl eax, 2
            sub edx, eax
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            fchs
            jmp L0044ae8a
    L0044ae73:
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            shl eax, 2
            mov ecx, offset gCosine_array
            sub ecx, eax
            _emit 0xd9
        _emit 0x01
    L0044ae8a:
            fld st(1)
            fcomp qword ptr [gMatchDouble_00589d60]
            fnstsw ax
            test ah, 0x41
            jne L0044aec1
            fld qword ptr [gMatchDouble_00589d50]
            fsub st(0), st(2)
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            shl eax, 2
            mov edx, offset gCosine_array
            sub edx, eax
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x10], eax
            jmp L0044af48
    L0044aec1:
            fld st(1)
            fcomp qword ptr [gMatchDouble_00589d70]
            fld st(1)
            fnstsw ax
            test ah, 0x41
            jne L0044aef7
            fsub qword ptr [gMatchDouble_00589d70]
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            mov ecx, offset gCosine_array
            shl eax, 2
            sub ecx, eax
            _emit 0xd9
        _emit 0x01
            fchs
            fstp dword ptr [esp + 0x10]
            jmp L0044af48
    L0044aef7:
            fcomp qword ptr [gMatchDouble_00589d58]
            fnstsw ax
            test ah, 0x41
            jne L0044af2b
            fld qword ptr [gMatchDouble_00589d70]
            fsub st(0), st(2)
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            mov edx, offset gCosine_array
            shl eax, 2
            sub edx, eax
            _emit 0xd9
        _emit 0x02
            fchs
            fstp dword ptr [esp + 0x10]
            jmp L0044af48
    L0044af2b:
            fld st(1)
            fmul qword ptr [gMatchDouble_00589d68]
            call _ftol
            shl eax, 2
            mov ecx, offset gCosine_array
            sub ecx, eax
            mov edx, dword ptr [ecx]
            mov dword ptr [esp + 0x10], edx
    L0044af48:
            fild dword ptr [esi + gProgram_state+0x310]
            fild dword ptr [esi + gProgram_state+0x2f0]
            fld st(2)
            fmul st(0), st(2)
            fxch st(1)
            fstp qword ptr [esp + 0x30]
            fild dword ptr [esp + 0x18]
            fxch st(1)
            fsubr qword ptr [esp + 0x30]
            fild dword ptr [esi + gProgram_state+0x2e8]
            fild dword ptr [esi + gProgram_state+0x308]
            fld dword ptr [esp + 0x10]
            fxch st(4)
            fstp qword ptr [esp + 0x28]
            fxch st(2)
            fadd qword ptr [esp + 0x28]
            fild dword ptr [esp + 0x20]
            fxch st(4)
            fstp qword ptr [esp + 0x20]
            mov eax, dword ptr [esi + gProgram_state+0x328]
            fxch st(1)
            fstp qword ptr [esp + 0x38]
            fxch st(2)
            fstp qword ptr [esp + 0x10]
            push eax
            fstp qword ptr [esp + 0x1c]
            call _ftol
            fld qword ptr [esp + 0x24]
            fmul st(0), st(1)
            push eax
            fadd qword ptr [esp + 0x18]
            fadd qword ptr [esp + 0x40]
            call _ftol
            fstp st(0)
            fmul qword ptr [esp + 0x20]
            push eax
            fsubr qword ptr [esp + 0x3c]
            fadd qword ptr [esp + 0x34]
            call _ftol
            fld qword ptr [esp + 0x2c]
            fmul qword ptr [esp + 0x24]
            push eax
            fadd qword ptr [esp + 0x20]
            fadd qword ptr [esp + 0x48]
            call _ftol
            push ecx
            mov ecx, dword ptr [gBack_screen]
            mov edx, eax
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call PoshDrawLine
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
    L0044b001:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L0044b03c
            fld qword ptr [esp + 0x30]
            call _ftol
            push eax
            lea ecx, [esp + 0x44]
            push offset gMatchString_005915dc
            push ecx
            call sprintf
            add esp, 0xc
            mov edx, 1
            lea ecx, [esp + 0x40]
            push 0
            push 0
            push 0x14
            push 1
            call PolyFontText
    L0044b03c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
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
