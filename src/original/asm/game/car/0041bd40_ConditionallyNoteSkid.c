/* Original assembly of ConditionallyNoteSkid. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041bd40
void C2_NAKED C2_HOOK_FASTCALL ConditionallyNoteSkid(tCar_spec* pCar, tFace_ref** faces, int pIndex) {
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            push ebp
            push esi
            mov eax, dword ptr [edx + ebx*4]
            push edi
            test eax, eax
            mov dword ptr [esp + 0x10], edx
            mov ebp, ecx
            je L0041bec5
            mov eax, dword ptr [eax]
            test eax, eax
            je L0041bd99
            mov ecx, dword ptr [eax + 0x40]
            test ecx, ecx
            je L0041bd73
            cmp byte ptr [ecx + 0x2c], 0x12
            je L0041bec5
    L0041bd73:
            test eax, eax
            je L0041bd99
            mov edx, dword ptr [eax + 4]
            test edx, edx
            je L0041bd99
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L0041bd99
            cmp byte ptr [edx + 5], 0x7c
            je L0041bec5
    L0041bd99:
            mov eax, dword ptr [ebp + 0x159c]
            mov edx, 1
            mov ecx, ebx
            shl edx, cl
            test eax, edx
            jne L0041bec5
            or eax, edx
            mov dword ptr [ebp + 0x159c], eax
            lea eax, [ebx + 0x183]
            test bl, 1
            je L0041bdd2
            lea eax, [eax + eax*2]
            fld dword ptr [ebp + eax*4]
            fsub dword ptr [gFloat_005897fc]
            jmp L0041bddf
    L0041bdd2:
            lea ecx, [eax + eax*2]
            fld dword ptr [ebp + ecx*4]
            fsub dword ptr [gFloat_00589800]
    L0041bddf:
            fmul dword ptr [gFloat_005896d4]
            lea eax, [ebx + ebx*2]
            mov edx, dword ptr [ebp + 8]
            add edx, 0x8c
            lea ecx, [esp + 0x14]
            fld dword ptr [ebp + eax*4 + 0x1228]
            fsub dword ptr [ebp + ebx*4 + 0x1264]
            fld dword ptr [ebp + eax*4 + 0x122c]
            lea esi, [ebp + eax*4]
            push edx
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            lea edi, [esi + 0x15ac]
            push ecx
            fstp dword ptr [esp + 0x24]
            push edi
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x1c]
            lea ecx, [ebx + 0x1cf]
            add esp, 0xc
            mov eax, dword ptr [edx + ebx*4]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0xc]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [eax + 0x3c]
            fxch st(3)
            fmulp st(4), st(0)
            fld dword ptr [eax + 0x34]
            fld dword ptr [ebp + ecx*4]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(2)
            lea ebp, [ebp + ecx*4]
            faddp st(4), st(0)
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 4]
            fmul dword ptr [eax + 0x34]
            faddp st(5), st(0)
            fld dword ptr [esi + 0x15b0]
            fxch st(3)
            fmulp st(2), st(0)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fmul st(0), st(1)
            _emit 0xd8
        _emit 0x07
            _emit 0xd9
        _emit 0x1f
            mov eax, dword ptr [edx + ebx*4]
            fld dword ptr [eax + 0x38]
            fmul st(0), st(1)
            fadd dword ptr [esi + 0x15b0]
            fstp dword ptr [esi + 0x15b0]
            mov ecx, dword ptr [edx + ebx*4]
            fld dword ptr [ecx + 0x3c]
            fmul st(0), st(1)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fstp st(0)
    L0041bec5:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
            nop
    }
}
