/* Original assembly of NewCalcGetNearPlayerRoute. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ac9e0
void C2_NAKED C2_HOOK_FASTCALL NewCalcGetNearPlayerRoute(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee, int pForce) {
    __asm {
            sub esp, 0x94
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0x7c]
            mov ebp, edx
            xor esi, esi
            cmp eax, 0xc
            push edi
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x18], esi
            jge L004ace13
            cmp word ptr [ebp + 0x155c], si
            jl L004aca1c
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [ebp + 0x1540]
            cmp eax, ecx
            jbe L004aca61
    L004aca1c:
            mov edx, 0x64
            mov ecx, 0xffffff9c
            call IRandomBetween
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            lea edx, [eax + ecx + 0x3e8]
            lea eax, [esp + 0x10]
            mov dword ptr [ebp + 0x1540], edx
            lea ecx, [esp + 0x28]
            push eax
            lea edx, [esp + 0x40]
            push ecx
            push edx
            mov edx, dword ptr [ebp + 0x10]
            xor ecx, ecx
            add edx, 0x50
            call FindNearestGeneralSection
            mov word ptr [ebp + 0x155c], ax
    L004aca61:
            mov cx, word ptr [ebp + 0x155c]
            cmp cx, si
            jge L004aca84
            mov ecx, offset gMatchFloat_0065b21c
            call PDEnterDebugger
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret 4
    L004aca84:
            mov eax, dword ptr [ebx + 0x7c]
            cmp eax, esi
            mov eax, 1
            je L004aca97
            mov eax, dword ptr [esp + 0xa8]
    L004aca97:
            cmp eax, esi
            jne L004acaa5
            cmp cx, word ptr [ebx + 0x78]
            je L004accb8
    L004acaa5:
            lea eax, [esp + 0x38]
            lea ecx, [esp + 0x1c]
            push eax
            mov eax, dword ptr [ebx + 8]
            lea edx, [esp + 0x4c]
            push ecx
            push edx
            mov edx, dword ptr [eax + 0x10]
            add edx, 0x50
            xor ecx, ecx
            call FindNearestGeneralSection
            mov edx, eax
            cmp dx, si
            jge L004acae2
            mov ecx, offset gMatchFloat_0065b1f0
            call PDEnterDebugger
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret 4
    L004acae2:
            mov ecx, dword ptr [ebx + 0x7c]
            or edi, 0xffffffff
            xor eax, eax
            cmp ecx, esi
            jle L004acb09
            lea ecx, [ebx + 0x80]
    L004acaf4:
            cmp dx, si
            mov word ptr [ecx], dx
            jne L004acb07
            inc eax
            add ecx, 4
            cmp eax, dword ptr [ebx + 0x7c]
            jl L004acaf4
            jmp L004acb09
    L004acb07:
            mov edi, eax
    L004acb09:
            cmp edi, esi
            jl L004acc53
            mov ecx, dword ptr [ebx + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [DAT_0058a47c]
            fmul dword ptr [DAT_0058a55c]
            fmul qword ptr [DAT_0058a4e0]
            fstp st(1)
            fcom dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 0x41
            jne L004acc0e
            mov eax, dword ptr [ebx + 0x7c]
            xor edx, edx
            mov dl, byte ptr [ebx + edi*4 + 0x82]
            lea ecx, [edi + edi*4]
            mov esi, edx
            lea edx, [eax - 1]
            lea eax, [esi + ecx*2]
            mov esi, dword ptr [gProgram_state+0x5ec4]
            movsx ecx, word ptr [esi + eax*2]
            mov eax, dword ptr [gProgram_state+0x5ec0]
            shl ecx, 5
            cmp edi, edx
            fld dword ptr [ecx + eax + 4]
            fld dword ptr [ecx + eax]
            fsub dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            lea eax, [ecx + eax]
            fld dword ptr [eax + 8]
            fsub dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            jge L004acc04
            lea ecx, [ebx + edi*4 + 0x80]
    L004acbe0:
            fcom st(1)
            fnstsw ax
            test ah, 1
            je L004acc04
            movsx eax, word ptr [ecx + 4]
            fxch st(1)
            fsub st(0), st(1)
            fxch st(1)
            fstp st(0)
            add ecx, 4
            inc edi
            lea eax, [eax + eax*4]
            cmp edi, edx
            fld dword ptr [esi + eax*4 + 0xc]
            jl L004acbe0
    L004acc04:
            mov ebp, dword ptr [esp + 0x14]
            fstp st(0)
            fstp st(0)
            jmp L004acc10
    L004acc0e:
            fstp st(0)
    L004acc10:
            cmp dword ptr [ebx + 0x7c], edi
            jle L004accb8
            mov ecx, 0xc
            sub ecx, edi
            test ecx, ecx
            jle L004acc4c
            lea esi, [ebx + 0x82]
            lea eax, [ebx + edi*4 + 0x80]
            mov ebp, ecx
    L004acc33:
            mov cx, word ptr [eax]
            add eax, 4
            mov word ptr [esi - 2], cx
            mov dl, byte ptr [eax - 2]
            mov byte ptr [esi], dl
            add esi, 4
            dec ebp
            jne L004acc33
            mov ebp, dword ptr [esp + 0x14]
    L004acc4c:
            mov eax, dword ptr [ebx + 0x7c]
            sub eax, edi
            jmp L004accb5
    L004acc53:
            mov eax, dword ptr [ebx + 8]
            mov dword ptr [ebx + 0x7c], esi
            fld dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 0x10]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [eax + 0x58]
            fxch st(1)
            fsub dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x4c]
            fld dword ptr [eax + 0x44]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [eax + 0x54]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x48]
            faddp st(1), st(0)
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            jne L004acc9e
            mov eax, 1
            jmp L004acca0
    L004acc9e:
            xor eax, eax
    L004acca0:
            mov word ptr [ebx + 0x80], dx
            mov ecx, dword ptr [ebx + 0x7c]
            mov byte ptr [ebx + ecx*4 + 0x82], al
            mov eax, dword ptr [ebx + 0x7c]
            inc eax
    L004accb5:
            mov dword ptr [ebx + 0x7c], eax
    L004accb8:
            mov eax, dword ptr [ebx + 0x7c]
            cmp eax, 0xc
            jge L004ace08
    L004accc4:
            mov ecx, dword ptr [esp + 0x18]
            test ecx, ecx
            jne L004ace08
            mov dx, word ptr [ebx + eax*4 + 0x7c]
            mov esi, dword ptr [gSFS_count]
            mov word ptr [esp + 0x54], dx
            mov al, byte ptr [ebx + eax*4 + 0x7e]
            inc esi
            mov dword ptr [gSFS_cycles_this_time], 0
            mov dword ptr [gSFS_count], esi
            mov cx, word ptr [ebp + 0x155c]
            push ebx
            push 0
            push 1
            lea edx, [esp + 0x40]
            push ecx
            push edx
            lea edx, [esp + 0x90]
            lea ecx, [esp + 0x68]
            mov byte ptr [esp + 0x6a], al
            call SearchForSection
            mov eax, dword ptr [gSFS_cycles_this_time]
            mov edx, dword ptr [gSFS_total_cycles]
            mov ecx, dword ptr [gSFS_max_cycles]
            add edx, eax
            cmp eax, ecx
            mov dword ptr [gSFS_total_cycles], edx
            jle L004acd3d
            mov dword ptr [gSFS_max_cycles], eax
    L004acd3d:
            mov ecx, dword ptr [esp + 0x34]
            cmp ecx, 1
            jle L004acdbd
            mov esi, dword ptr [ebx + 0x7c]
            mov eax, 0xc
            sub eax, esi
            dec ecx
            cmp ecx, eax
            jge L004acd57
            mov eax, ecx
    L004acd57:
            mov edx, dword ptr [ebx + 0x7c]
            mov ecx, eax
            lea esi, [esp + 0x80]
            lea edi, [ebx + edx*4 + 0x80]
            rep movsd
            mov edx, dword ptr [ebx + 0x7c]
            add edx, eax
            mov eax, edx
            mov dword ptr [ebx + 0x7c], edx
            mov ax, word ptr [ebx + eax*4 + 0x80]
            cmp ax, word ptr [ebp + 0x155c]
            jne L004acdfc
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [gOpponents]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            shl ecx, 6
            cmp dword ptr [ecx + edx + 0x19c], 5
            jge L004acdb6
            mov edx, 2
            mov ecx, 1
            call IRandomBetween
            mov edx, eax
            jmp L004acdf5
    L004acdb6:
            mov edx, 1
            jmp L004acdf5
    L004acdbd:
            mov eax, dword ptr [ebx + 0x7c]
            mov dword ptr [esp + 0x18], 1
            cmp eax, 0xc
            jge L004acdfc
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [gOpponents]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            shl ecx, 6
            mov eax, dword ptr [ecx + edx + 0x19c]
            mov edx, 4
            cmp eax, 5
            jl L004acdf5
            mov edx, 2
    L004acdf5:
            mov ecx, ebx
            call TopUpRandomRoute
    L004acdfc:
            mov eax, dword ptr [ebx + 0x7c]
            cmp eax, 0xc
            jl L004accc4
    L004ace08:
            mov ax, word ptr [ebp + 0x155c]
            mov word ptr [ebx + 0x78], ax
    L004ace13:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret 4
    }
}
