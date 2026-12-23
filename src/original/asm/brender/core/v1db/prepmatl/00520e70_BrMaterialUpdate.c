/* Original assembly of BrMaterialUpdate. prepmatl.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00520e70
void C2_NAKED C2_HOOK_CDECL BrMaterialUpdate(br_material* mat, br_uint_16 flags) {
    __asm {
            mov eax, dword ptr [v1db+0xc]
            sub esp, 0x10c
            push edi
            xor edi, edi
            cmp eax, edi
            je L00521452
            mov ecx, dword ptr [eax]
            push esi
            push ebp
            push ebx
            push 0x80000041
            push eax
            call dword ptr [ecx + 0xb8]
            mov eax, dword ptr [v1db+0xc]
            add esp, 8
            mov edx, dword ptr [eax]
            push 0x80000041
            push eax
            call dword ptr [edx + 0xcc]
            mov esi, dword ptr [esp + 0x128]
            add esp, 8
            mov eax, dword ptr [esi + 0x98]
            lea ebp, [esi + 0x98]
            cmp eax, edi
            mov dword ptr [esp + 0x14], ebp
            je L00520ee3
            mov ecx, dword ptr [v1db+0xc]
            push 0x80000041
            push eax
            push ecx
            mov edx, dword ptr [ecx]
            call dword ptr [edx + 0xc4]
            add esp, 0xc
    L00520ee3:
            mov bl, byte ptr [esp + 0x124]
            test bl, 1
            je L00520f0c
            mov eax, dword ptr [v1db+0xc]
            lea edx, [esi + 0x24]
            push edx
            push 0xc8
            mov ecx, dword ptr [eax]
            push edi
            push 0x75
            push eax
            call dword ptr [ecx + 0x80]
            add esp, 0x14
    L00520f0c:
            test bl, 2
            je L005211ce
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esp + 0x1c], 0xe
            mov dword ptr [esp + 0x20], eax
            mov al, byte ptr [esi + 0xc]
            mov ecx, eax
            mov dword ptr [esp + 0x24], 0xbf
            and ecx, 0xff
            mov dword ptr [esp + 0x2c], 0x86
            mov dword ptr [esp + 0x18], ecx
            mov ecx, dword ptr [esi + 0x20]
            mov edx, ecx
            mov dword ptr [esp + 0x34], 0x85
            and dl, 3
            mov dword ptr [esp + 0x3c], 0x7e
            fild dword ptr [esp + 0x18]
            neg dl
            sbb edx, edx
            mov dword ptr [esp + 0x44], 0x1bb
            neg edx
            cmp al, 0xff
            mov dword ptr [esp + 0x30], edx
            sbb eax, eax
            mov edx, ecx
            neg eax
            mov dword ptr [esp + 0x38], eax
            mov eax, ecx
            fmul dword ptr [gFloat_0058b7a0]
            shr edx, 2
            shr eax, 0x15
            and edx, 1
            and eax, 1
            fstp dword ptr [esp + 0x28]
            test ecx, 0x100000
            mov dword ptr [esp + 0x40], edx
            mov dword ptr [esp + 0x48], eax
            je L00520fcd
            mov edx, dword ptr [esi + 0x90]
            mov dword ptr [esp + 0x4c], 0x121
            mov dword ptr [esp + 0x50], 0x17d
            mov dword ptr [esp + 0x54], 0x17e
            mov dword ptr [esp + 0x58], edx
            lea eax, [esp + 0x5c]
            jmp L00520fe5
    L00520fcd:
            mov eax, ecx
            mov dword ptr [esp + 0x4c], 0x7f
            shr eax, 5
            and eax, 1
            mov dword ptr [esp + 0x50], eax
            lea eax, [esp + 0x54]
    L00520fe5:
            mov edx, ecx
            mov dword ptr [eax], 0x80
            shr edx, 6
            and edx, 1
            mov ebx, 0x135
            mov dword ptr [eax + 4], edx
            mov edx, ecx
            shr edx, 0xe
            add eax, 8
            and edx, 1
            mov dword ptr [eax], 0x82
            mov dword ptr [eax + 4], edx
            add eax, 8
            mov dword ptr [eax + 4], edx
            mov dword ptr [eax], 0x81
            xor edx, edx
            add eax, 8
            mov dl, byte ptr [esi + 0x3c]
            mov dword ptr [eax + 4], edx
            mov dword ptr [eax], 0x8b
            xor edx, edx
            add eax, 8
            mov dl, byte ptr [esi + 0x3d]
            mov dword ptr [eax + 4], edx
            mov edx, dword ptr [esi + 0x68]
            mov edi, edx
            mov dword ptr [eax], 0x8c
            and edi, 0x100
            add eax, 8
            neg edi
            sbb edi, edi
            mov dword ptr [eax], 0x12a
            and edi, 0x89
            add eax, 8
            inc edi
            mov dword ptr [eax - 4], edi
            mov edi, ecx
            and edi, 0x10000
            mov dword ptr [eax], 0x8d
            neg edi
            sbb edi, edi
            add eax, 8
            and edi, 0x92
            inc edi
            mov dword ptr [eax - 4], edi
            mov edi, ecx
            and edi, 0x20000
            mov dword ptr [eax], 0x91
            neg edi
            sbb edi, edi
            add eax, 8
            and edi, 0x92
            inc edi
            mov dword ptr [eax - 4], edi
            mov edi, ecx
            and edi, 0x40000
            mov dword ptr [eax], 0x94
            neg edi
            sbb edi, edi
            add eax, 8
            and edi, 0x92
            inc edi
            mov dword ptr [eax - 4], edi
            mov edi, 0x133
            test dl, 1
            mov dword ptr [eax], 0x131
            mov dword ptr [eax + 4], edi
            je L005210d5
            mov dword ptr [eax + 4], ebx
    L005210d5:
            test dl, 2
            mov ebp, 0x134
            je L005210e2
            mov dword ptr [eax + 4], ebp
    L005210e2:
            add eax, 8
            test dl, 4
            mov dword ptr [eax], 0x136
            mov dword ptr [eax + 4], edi
            je L005210f6
            mov dword ptr [eax + 4], ebx
    L005210f6:
            test dl, 8
            je L005210fe
            mov dword ptr [eax + 4], ebp
    L005210fe:
            mov edx, ecx
            add eax, 8
            and edx, 0x80000
            mov edi, edx
            mov dword ptr [eax], 0x95
            neg edi
            sbb edi, edi
            add eax, 8
            and edi, 0x92
            inc edi
            mov dword ptr [eax - 4], edi
            test edx, edx
            je L00521153
            mov edx, dword ptr [esi + 0x5c]
            mov dword ptr [eax], 0x97
            mov dword ptr [eax + 4], edx
            mov edx, dword ptr [esi + 0x60]
            add eax, 8
            mov dword ptr [eax], 0x99
            mov dword ptr [eax + 4], edx
            mov edx, dword ptr [esi + 0x64]
            add eax, 8
            mov dword ptr [eax], 0x96
            mov dword ptr [eax + 4], edx
            add eax, 8
    L00521153:
            shr ecx, 0x16
            and ecx, 1
            mov dword ptr [eax], 0x1af
            mov dword ptr [eax + 4], ecx
            add eax, 8
            lea edx, [esp + 0x10]
            push edx
            mov dword ptr [eax], 0
            mov eax, dword ptr [v1db+0xc]
            lea edx, [esp + 0x20]
            push edx
            push 0
            mov ecx, dword ptr [eax]
            push 0x7c
            push eax
            call dword ptr [ecx + 0x84]
            mov eax, dword ptr [esi + 0x20]
            add esp, 0x14
            test ah, 8
            mov ecx, 0xad
            je L0052119c
            mov ecx, 1
    L0052119c:
            test ah, 0x10
            je L005211a6
            mov ecx, 0xae
    L005211a6:
            mov eax, dword ptr [v1db+0xc]
            push ecx
            push 0xac
            push 0
            mov edx, dword ptr [eax]
            push 0x74
            push eax
            call dword ptr [edx + 0x80]
            mov ebp, dword ptr [esp + 0x28]
            mov bl, byte ptr [esp + 0x138]
            add esp, 0x14
            xor edi, edi
    L005211ce:
            test bl, 4
            je L005212db
            xor eax, eax
            mov ecx, dword ptr [esi + 0x20]
            mov al, byte ptr [esi + 0xc]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x14], eax
            mov eax, ecx
            fild dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x10]
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fxch st(4)
            fmul dword ptr [gFloat_0058b7a0]
            and eax, 2
            mov dword ptr [esp + 0x20], edx
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x1c], 0xe
            mov dword ptr [esp + 0x24], 0xbf
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x2c], 0xc1
            mov dword ptr [esp + 0x34], 0xc3
            mov dword ptr [esp + 0x3c], 0xc5
            mov dword ptr [esp + 0x44], 0xc7
            mov dword ptr [esp + 0x4c], 0xb2
            je L0052125d
            mov dword ptr [esp + 0x50], edi
            jmp L00521266
    L0052125d:
            mov edx, ecx
            and edx, 1
            mov dword ptr [esp + 0x50], edx
    L00521266:
            mov edx, ecx
            mov dword ptr [esp + 0x54], 0xb3
            shr edx, 0xd
            and edx, 1
            mov dword ptr [esp + 0x5c], 0xb4
            neg eax
            sbb eax, eax
            mov dword ptr [esp + 0x58], edx
            and al, 0xb9
            mov dword ptr [esp + 0x64], 0xb6
            add eax, 0x75
            mov dword ptr [esp + 0x68], 0xb9
            test cl, 0x10
            mov dword ptr [esp + 0x60], eax
            je L005212ac
            mov dword ptr [esp + 0x68], 0xb7
    L005212ac:
            test cl, 8
            je L005212b9
            mov dword ptr [esp + 0x68], 0xb8
    L005212b9:
            mov eax, dword ptr [v1db+0xc]
            lea edx, [esp + 0x10]
            push edx
            lea edx, [esp + 0x20]
            push edx
            mov dword ptr [esp + 0x74], edi
            mov ecx, dword ptr [eax]
            push edi
            push 0x75
            push eax
            call dword ptr [ecx + 0x84]
            add esp, 0x14
    L005212db:
            test bl, 8
            je L0052136e
            mov eax, dword ptr [esi + 0x40]
            mov dword ptr [esp + 0x1c], 0xa5
            cmp eax, edi
            je L005212f8
            mov eax, dword ptr [eax + 0x40]
            jmp L005212fa
    L005212f8:
            xor eax, eax
    L005212fa:
            mov dword ptr [esp + 0x20], eax
            mov eax, dword ptr [esi + 0x48]
            cmp eax, edi
            mov dword ptr [esp + 0x24], 0xa6
            je L00521312
            mov eax, dword ptr [eax + 0x40]
            jmp L00521314
    L00521312:
            xor eax, eax
    L00521314:
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [esi + 0x4c]
            cmp eax, edi
            mov dword ptr [esp + 0x2c], 0xa7
            je L0052132c
            mov eax, dword ptr [eax + 0x40]
            jmp L0052132e
    L0052132c:
            xor eax, eax
    L0052132e:
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esi + 0x50]
            cmp eax, edi
            mov dword ptr [esp + 0x34], 0x18a
            je L00521346
            mov eax, dword ptr [eax + 0x40]
            jmp L00521348
    L00521346:
            xor eax, eax
    L00521348:
            lea edx, [esp + 0x10]
            mov dword ptr [esp + 0x38], eax
            mov eax, dword ptr [v1db+0xc]
            push edx
            lea edx, [esp + 0x20]
            mov dword ptr [esp + 0x40], edi
            mov ecx, dword ptr [eax]
            push edx
            push edi
            push 0x7c
            push eax
            call dword ptr [ecx + 0x84]
            add esp, 0x14
    L0052136e:
            test bl, 0x10
            je L005213af
            mov eax, dword ptr [esi + 0x44]
            mov dword ptr [esp + 0x1c], 0xa8
            cmp eax, edi
            je L00521387
            mov eax, dword ptr [eax + 0x40]
            jmp L00521389
    L00521387:
            xor eax, eax
    L00521389:
            lea edx, [esp + 0x10]
            mov dword ptr [esp + 0x20], eax
            mov eax, dword ptr [v1db+0xc]
            push edx
            lea edx, [esp + 0x20]
            mov dword ptr [esp + 0x28], edi
            mov ecx, dword ptr [eax]
            push edx
            push edi
            push 0x7c
            push eax
            call dword ptr [ecx + 0x84]
            add esp, 0x14
    L005213af:
            test bl, 0x20
            je L005213dd
            mov eax, dword ptr [esi + 0x54]
            cmp eax, edi
            je L005213dd
            mov ecx, dword ptr [v1db+0xc]
            lea ebx, [esp + 0x10]
            push ebx
            push eax
            mov edx, dword ptr [ecx]
            push edi
            push 0x75
            push ecx
            call dword ptr [edx + 0x84]
            mov bl, byte ptr [esp + 0x138]
            add esp, 0x14
    L005213dd:
            test bl, 0x40
            je L00521403
            mov esi, dword ptr [esi + 0x58]
            cmp esi, edi
            je L00521403
            mov eax, dword ptr [v1db+0xc]
            lea edx, [esp + 0x10]
            push edx
            push esi
            mov ecx, dword ptr [eax]
            push edi
            push 0x7c
            push eax
            call dword ptr [ecx + 0x84]
            add esp, 0x14
    L00521403:
            mov eax, dword ptr [ebp]
            cmp eax, edi
            je L00521424
            mov ecx, dword ptr [v1db+0xc]
            push 0x80000041
            push eax
            push ecx
            mov edx, dword ptr [ecx]
            call dword ptr [edx + 0xc0]
            add esp, 0xc
            jmp L00521439
    L00521424:
            mov eax, dword ptr [v1db+0xc]
            push edi
            push 0x80000041
            push ebp
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x70]
            add esp, 0x10
    L00521439:
            mov eax, dword ptr [v1db+0xc]
            push 0x80000041
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0xbc]
            add esp, 8
            pop ebx
            pop ebp
            pop esi
    L00521452:
            pop edi
            add esp, 0x10c
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
