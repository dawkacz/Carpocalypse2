/* Original assembly of FUN_004287a0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004287a0
int C2_NAKED C2_HOOK_FASTCALL FUN_004287a0(tPhysics_object* pObject1, tPhysics_object* pObject2, tPhysics_shape* pShape1, tPhysics_shape* pShape2, const br_vector3* pVertices1, const br_vector3* pVertices2, void* pRecords, int pRecord_count, undefined4 pArg11, const tU8* pVisibility1, const tU8* pVisibility2) {
    __asm {
            mov eax, 0x12ec
            call _chkstk
            mov eax, dword ptr [esp + 0x12f0]
            mov dword ptr [esp + 0x28], ecx
            push ebx
            push ebp
            mov ecx, dword ptr [eax]
            push esi
            cmp ecx, 3
            push edi
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x70], 0x40000000
            mov esi, offset gBox_edges_0058f7f0
            ja L00428806
            jmp dword ptr [ecx*4 + 0x428cbc]
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], 0xc
            jmp L00428815
            mov ecx, dword ptr [eax + 0x44]
            mov edx, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], edx
            jmp L00428815
            mov ecx, dword ptr [eax + 0x48]
            mov edx, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], edx
            jmp L00428815
    L00428806:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
    L00428815:
            mov edi, dword ptr [esp + 0x1304]
            mov eax, dword ptr [edi]
            cmp eax, 3
            ja L00428858
            jmp dword ptr [eax*4 + 0x428ccc]
            mov dword ptr [esp + 0x18], esi
            mov dword ptr [esp + 0x20], 0xc
            jmp L00428867
            mov eax, dword ptr [edi + 0x44]
            mov ecx, dword ptr [edi + 0x3c]
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x20], ecx
            jmp L00428867
            mov edx, dword ptr [edi + 0x48]
            mov eax, dword ptr [edi + 0x3c]
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x20], eax
            jmp L00428867
    L00428858:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
    L00428867:
            mov eax, dword ptr [esp + 0x20]
            xor esi, esi
            cmp eax, esi
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x30], esi
            jle L00428a0c
            mov ebp, dword ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0x1320]
    L00428888:
            mov al, byte ptr [ebp]
            xor ecx, ecx
            mov cl, byte ptr [ebp + 1]
            and eax, 0xff
            mov dl, byte ptr [ebx + eax]
            test byte ptr [ebx + ecx], dl
            jne L004289f4
            mov ecx, dword ptr [edi]
            cmp ecx, 3
            ja L00428990
            jmp dword ptr [ecx*4 + 0x428cdc]
            test byte ptr [ebp], 2
            je L004288be
            fld dword ptr [edi + 4]
            jmp L004288c1
    L004288be:
            fld dword ptr [edi + 0x10]
    L004288c1:
            fstp dword ptr [esp + esi + 0x18c]
            test byte ptr [ebp], 1
            je L004288d3
            fld dword ptr [edi + 8]
            jmp L004288d6
    L004288d3:
            fld dword ptr [edi + 0x14]
    L004288d6:
            fstp dword ptr [esp + esi + 0x190]
            test byte ptr [ebp], 4
            je L004288e8
            fld dword ptr [edi + 0xc]
            jmp L004288eb
    L004288e8:
            fld dword ptr [edi + 0x18]
    L004288eb:
            fstp dword ptr [esp + esi + 0x194]
            mov al, byte ptr [ebp + 1]
            test al, 2
            je L00428902
            mov ecx, dword ptr [edi + 4]
            mov dword ptr [esp + 0x24], ecx
            jmp L00428909
    L00428902:
            mov edx, dword ptr [edi + 0x10]
            mov dword ptr [esp + 0x24], edx
    L00428909:
            test al, 1
            je L00428916
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [esp + 0x28], ecx
            jmp L0042891d
    L00428916:
            mov edx, dword ptr [edi + 0x14]
            mov dword ptr [esp + 0x28], edx
    L0042891d:
            test al, 4
            je L0042892a
            mov eax, dword ptr [edi + 0xc]
            mov dword ptr [esp + 0x2c], eax
            jmp L0042899f
    L0042892a:
            mov ecx, dword ptr [edi + 0x18]
            mov dword ptr [esp + 0x2c], ecx
            jmp L0042899f
            mov ecx, dword ptr [edi + 0x40]
            jmp L0042893b
            mov ecx, dword ptr [edi + 0x44]
    L0042893b:
            lea edx, [eax + eax*2]
            mov eax, dword ptr [ecx + edx*4]
            mov dword ptr [esp + esi + 0x18c], eax
            xor eax, eax
            mov al, byte ptr [ebp]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [ecx + edx*4 + 4]
            mov dword ptr [esp + esi + 0x190], eax
            xor eax, eax
            mov al, byte ptr [ebp]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [ecx + edx*4 + 8]
            mov dword ptr [esp + esi + 0x194], eax
            xor eax, eax
            mov al, byte ptr [ebp + 1]
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*4]
            mov ecx, dword ptr [ecx + edx*4]
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x2c], eax
            jmp L0042899f
    L00428990:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
    L0042899f:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esp + esi + 0x18c]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fsub dword ptr [esp + esi + 0x190]
            fxch st(2)
            fsub dword ptr [esp + esi + 0x194]
            fxch st(1)
            fstp dword ptr [esp + esi + 0xa44]
            mov eax, dword ptr [esp + 0x1c]
            mov cl, byte ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + esi + 0xa48]
            mov byte ptr [esp + eax + 0xd0], cl
            inc eax
            fstp dword ptr [esp + esi + 0xa4c]
            mov dword ptr [esp + 0x1c], eax
            add esi, 0xc
    L004289f4:
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x20]
            inc eax
            add ebp, 2
            cmp eax, ecx
            mov dword ptr [esp + 0x30], eax
            jl L00428888
    L00428a0c:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jle L00428ca8
            mov edi, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x1308]
            mov dword ptr [esp + 0x14], eax
    L00428a27:
            mov ecx, dword ptr [esp + 0x131c]
            xor edx, edx
            mov dl, byte ptr [edi]
            xor eax, eax
            mov al, byte ptr [edi + 1]
            mov ebp, edx
            mov dl, byte ptr [ecx + eax]
            mov cl, byte ptr [ecx + ebp]
            test cl, dl
            jne L00428c96
            cmp cl, 0xff
            je L00428c96
            cmp dl, 0xff
            je L00428c96
            lea eax, [eax + eax*2]
            lea ecx, [ebp + ebp*2]
            xor ebx, ebx
            fld dword ptr [esi + eax*8]
            fsub dword ptr [esi + ecx*8]
            xor eax, eax
            fstp dword ptr [esp + 0x48]
            mov al, byte ptr [edi + 1]
            lea edx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [edi]
            fld dword ptr [esi + edx*8 + 4]
            lea eax, [eax + eax*2]
            fsub dword ptr [esi + eax*8 + 4]
            xor eax, eax
            fstp dword ptr [esp + 0x4c]
            mov al, byte ptr [edi + 1]
            lea ecx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [edi]
            fld dword ptr [esi + ecx*8 + 8]
            lea edx, [eax + eax*2]
            xor eax, eax
            fsub dword ptr [esi + edx*8 + 8]
            fstp dword ptr [esp + 0x50]
            mov al, byte ptr [edi + 1]
            lea ecx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [edi]
            fld dword ptr [esi + ecx*8 + 0xc]
            lea edx, [eax + eax*2]
            xor eax, eax
            fsub dword ptr [esi + edx*8 + 0xc]
            fstp dword ptr [esp + 0x3c]
            mov al, byte ptr [edi + 1]
            lea ecx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [edi]
            fld dword ptr [esi + ecx*8 + 0x10]
            lea edx, [eax + eax*2]
            xor eax, eax
            fsub dword ptr [esi + edx*8 + 0x10]
            fstp dword ptr [esp + 0x40]
            mov al, byte ptr [edi + 1]
            lea ecx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [edi]
            fld dword ptr [esi + ecx*8 + 0x14]
            lea edx, [eax + eax*2]
            xor eax, eax
            fsub dword ptr [esi + edx*8 + 0x14]
            fld dword ptr [esp + 0x3c]
            fsub dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fsub dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x40]
            fsub dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x44]
            mov al, byte ptr [edi]
            lea eax, [eax + eax*2]
            fld dword ptr [esi + eax*8 + 0xc]
            fsub dword ptr [esi + eax*8]
            lea eax, [esi + eax*8]
            xor eax, eax
            fstp dword ptr [esp + 0x58]
            mov al, byte ptr [edi]
            lea ecx, [eax + eax*2]
            fld dword ptr [esi + ecx*8 + 0x10]
            fsub dword ptr [esi + ecx*8 + 4]
            lea eax, [esi + ecx*8]
            xor eax, eax
            fstp dword ptr [esp + 0x5c]
            mov al, byte ptr [edi]
            lea edx, [eax + eax*2]
            fld dword ptr [esi + edx*8 + 0x14]
            fsub dword ptr [esi + edx*8 + 8]
            lea eax, [esi + edx*8]
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            fstp dword ptr [esp + 0x60]
            jle L00428c96
            xor ecx, ecx
            mov dword ptr [esp + 0x10], ecx
    L00428b62:
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x38]
            push eax
            push edx
            lea eax, [esp + 0x78]
            push 0
            push eax
            lea edx, [esp + 0x4c]
            lea eax, [esp + 0x68]
            push edx
            push eax
            xor eax, eax
            mov al, byte ptr [edi]
            lea edx, [esp + 0x60]
            push edx
            lea eax, [eax + eax*2]
            lea edx, [esi + eax*8]
            push edx
            lea edx, [esp + ecx + 0xa64]
            lea ecx, [esp + ecx + 0x1ac]
            call FUN_00424990
            test eax, eax
            je L00428c7e
            xor eax, eax
            lea ecx, [esp + 0x54]
            mov al, byte ptr [esp + ebx + 0xd0]
            push 0
            mov ebp, eax
            mov eax, dword ptr [esp + 0x1308]
            lea edx, [esp + 0x68]
            push ecx
            push edx
            push eax
            xor eax, eax
            mov al, byte ptr [edi + 1]
            lea ecx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [edi]
            lea edx, [esi + ecx*8]
            lea eax, [eax + eax*2]
            lea ecx, [esi + eax*8]
            call ShapeRayCast
            test eax, eax
            jne L00428c7e
            lea ecx, [esp + 0x54]
            push eax
            mov eax, dword ptr [esp + 0x1304]
            lea edx, [esp + 0x68]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            push eax
            xor eax, eax
            mov al, byte ptr [ecx + ebp*2 + 1]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x131c]
            lea edx, [eax + edx*8]
            xor eax, eax
            mov al, byte ptr [ecx + ebp*2]
            lea ecx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x131c]
            lea ecx, [eax + ecx*8]
            call ShapeRayCast
            test eax, eax
            jne L00428c7e
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x38]
            push eax
            push eax
            mov eax, dword ptr [esp + 0x131c]
            push 6
            push ecx
            push edx
            lea ecx, [esp + 0xb0]
            push eax
            mov eax, dword ptr [esp + 0x88]
            lea edx, [esp + 0xa8]
            push ecx
            mov ecx, dword ptr [esp + 0x132c]
            push edx
            lea edx, [esp + 0xa4]
            push eax
            call AddObjectObjectForce
            mov dword ptr [esp + 0x70], 0x40000000
            mov dword ptr [esp + 0x1314], eax
    L00428c7e:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x1c]
            inc ebx
            add ecx, 0xc
            cmp ebx, eax
            mov dword ptr [esp + 0x10], ecx
            jl L00428b62
    L00428c96:
            mov eax, dword ptr [esp + 0x14]
            add edi, 2
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L00428a27
    L00428ca8:
            mov eax, dword ptr [esp + 0x1314]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12ec
            ret 0x24
            _emit 0xd8
            _emit 0x87
            _emit 0x42
            _emit 0x00
            _emit 0xf6
            _emit 0x87
            _emit 0x42
            _emit 0x00
            _emit 0xe6
            _emit 0x87
            _emit 0x42
            _emit 0x00
            _emit 0xf6
            _emit 0x87
            _emit 0x42
            _emit 0x00
            _emit 0x2a
            _emit 0x88
            _emit 0x42
            _emit 0x00
            _emit 0x48
            _emit 0x88
            _emit 0x42
            _emit 0x00
            _emit 0x38
            _emit 0x88
            _emit 0x42
            _emit 0x00
            _emit 0x48
            _emit 0x88
            _emit 0x42
            _emit 0x00
            _emit 0xb3
            _emit 0x88
            _emit 0x42
            _emit 0x00
            _emit 0x38
            _emit 0x89
            _emit 0x42
            _emit 0x00
            _emit 0x33
            _emit 0x89
            _emit 0x42
            _emit 0x00
            _emit 0x38
            _emit 0x89
            _emit 0x42
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
