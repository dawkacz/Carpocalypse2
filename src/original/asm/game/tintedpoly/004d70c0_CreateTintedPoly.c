/* Original assembly of CreateTintedPoly. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d70c0
int C2_NAKED C2_HOOK_FASTCALL CreateTintedPoly(int x0, int y0, int width, int height, int class, int arg1, int arg2, int arg3) {
    __asm {
            sub esp, 0x124
            push ebx
            push ebp
            mov dword ptr [esp + 0x10], ecx
            or ebp, 0xffffffff
            push esi
            push edi
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x24], ebp
            xor ecx, ecx
            mov eax, offset gTintedPolys+0x30
    L004d70e0:
            cmp dword ptr [eax], 0
            je L004d70f4
            add eax, 0x6450
            inc ecx
            cmp eax, offset gBlind_pedestrians
            jl L004d70e0
            jmp L004d70fa
    L004d70f4:
            mov ebp, ecx
            mov dword ptr [esp + 0x24], ebp
    L004d70fa:
            cmp ebp, -1
            jne L004d710e
            or eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x124
            ret 0x18
    L004d710e:
            mov eax, dword ptr [esp + 0x140]
            lea ecx, [eax - 2]
            cmp ecx, 4
            ja L004d7915
            jmp dword ptr [ecx*4 + 0x4d7ab4]
            lea esi, [ebp + ebp*4]
            mov edi, dword ptr [gDefaultOpacity_TintedPoly]
            shl esi, 6
            add esi, ebp
            push offset gMatchString_0065e8d8
            lea esi, [esi + esi*4]
            shl esi, 4
            mov dword ptr [esi + gTintedPolys+0x38], eax
            call BrMaterialAllocate
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            je L004d718c
            push ebx
            mov dword ptr [ebx + 8], 0xc8c8c8
            mov dword ptr [ebx + 0x20], 0x800
            call BrMaterialAdd
            add esp, 4
            test edi, edi
            je L004d718c
            shl edi, 0x10
            push 0x40
            mov dword ptr [ebx + 0x58], 0x65e840
            push ebx
            mov dword ptr [gTinted_poly_material_tokens+0xc], edi
            call BrMaterialUpdate
            add esp, 8
    L004d718c:
            mov eax, dword ptr [esp + 0x13c]
            mov ecx, dword ptr [esp + 0x138]
            mov edx, dword ptr [esp + 0x1c]
            push 1
            push 1
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [esi + gTintedPolys+0x4], ebx
            call BuildTintedPolyModel
            mov dword ptr [esi + gTintedPolys+0x8], eax
            push 0
            push 1
            call BrActorAllocate
            mov dword ptr [esi + gTintedPolys], eax
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            mov dword ptr [eax + 0x1c], edx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor ecx, ecx
            add esp, 8
            cmp word ptr [eax + 0x12], cx
            jbe L004d7205
            xor edx, edx
    L004d71e4:
            mov eax, dword ptr [eax + 0xc]
            mov edi, dword ptr [esi + gTintedPolys+0x4]
            inc ecx
            mov dword ptr [eax + edx + 8], edi
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor edi, edi
            add edx, 0x28
            mov di, word ptr [eax + 0x12]
            cmp ecx, edi
            jl L004d71e4
    L004d7205:
            mov ecx, dword ptr [esi + gTintedPolys]
            mov edx, dword ptr [esi + gTintedPolys+0x8]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            push eax
            call BrModelAdd
            add esp, 4
            jmp L004d7a57
            lea esi, [ebp + ebp*4]
            mov edi, dword ptr [gDefaultOpacity_TintedPoly]
            shl esi, 6
            add esi, ebp
            push offset gMatchString_0065e8d8
            lea esi, [esi + esi*4]
            shl esi, 4
            mov dword ptr [esi + gTintedPolys+0x38], eax
            call BrMaterialAllocate
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            je L004d728e
            push ebx
            mov dword ptr [ebx + 8], 0xc8c8c8
            mov dword ptr [ebx + 0x20], 0x800
            call BrMaterialAdd
            add esp, 4
            test edi, edi
            je L004d728c
            shl edi, 0x10
            push 0x40
            mov dword ptr [ebx + 0x58], 0x65e840
            push ebx
            mov dword ptr [gTinted_poly_material_tokens+0xc], edi
            call BrMaterialUpdate
            add esp, 8
    L004d728c:
            mov eax, ebx
    L004d728e:
            mov dword ptr [esi + gTintedPolys+0x4], eax
            mov ebx, dword ptr [eax + 0x20]
            or ebx, 6
            push 0x7fff
            mov dword ptr [eax + 0x20], ebx
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            push ecx
            call BrMaterialUpdate
            mov edx, dword ptr [esp + 0x144]
            mov eax, dword ptr [esp + 0x140]
            mov ecx, dword ptr [esp + 0x20]
            add esp, 8
            push 4
            push 4
            push edx
            mov edx, dword ptr [esp + 0x28]
            push eax
            call BuildTintedPolyModel
            mov dword ptr [esi + gTintedPolys+0x8], eax
            push 0
            push 1
            call BrActorAllocate
            mov dword ptr [esi + gTintedPolys], eax
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            mov dword ptr [eax + 0x1c], ecx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor ecx, ecx
            add esp, 8
            cmp word ptr [eax + 0x12], cx
            jbe L004d7324
            xor edx, edx
    L004d7303:
            mov eax, dword ptr [eax + 0xc]
            mov edi, dword ptr [esi + gTintedPolys+0x4]
            inc ecx
            mov dword ptr [eax + edx + 8], edi
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor edi, edi
            add edx, 0x28
            mov di, word ptr [eax + 0x12]
            cmp ecx, edi
            jl L004d7303
    L004d7324:
            mov ecx, dword ptr [esi + gTintedPolys]
            mov edx, dword ptr [esi + gTintedPolys+0x8]
            mov eax, dword ptr [esp + 0x144]
            mov dword ptr [ecx + 0x18], edx
            mov dword ptr [esi + gTintedPolys+0x40], eax
            mov ecx, dword ptr [esi + gTintedPolys+0x8]
            push ecx
            call BrModelAdd
            add esp, 4
            jmp L004d7a57
            lea esi, [ebp + ebp*4]
            mov edi, dword ptr [gDefaultOpacity_TintedPoly]
            shl esi, 6
            add esi, ebp
            push offset gMatchString_0065e8d8
            lea esi, [esi + esi*4]
            shl esi, 4
            mov dword ptr [esi + gTintedPolys+0x38], eax
            call BrMaterialAllocate
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            je L004d73ba
            push ebx
            mov dword ptr [ebx + 8], 0xc8c8c8
            mov dword ptr [ebx + 0x20], 0x800
            call BrMaterialAdd
            add esp, 4
            test edi, edi
            je L004d73b8
            shl edi, 0x10
            push 0x40
            mov dword ptr [ebx + 0x58], 0x65e840
            push ebx
            mov dword ptr [gTinted_poly_material_tokens+0xc], edi
            call BrMaterialUpdate
            add esp, 8
    L004d73b8:
            mov eax, ebx
    L004d73ba:
            mov dword ptr [esi + gTintedPolys+0x4], eax
            mov ecx, dword ptr [eax + 0x20]
            or ecx, 6
            xor edi, edi
            mov dword ptr [eax + 0x20], ecx
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            push 0x7fff
            mov dword ptr [edx + 0x58], 0x65e850
            mov eax, dword ptr [esi + gTintedPolys+0x4]
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [ecx + 0xc], edi
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            push edx
            call BrMaterialUpdate
            mov eax, dword ptr [esp + 0x144]
            mov ecx, dword ptr [esp + 0x140]
            mov edx, dword ptr [esp + 0x24]
            add esp, 8
            push 1
            push 1
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x28]
            call BuildTintedPolyModel
            mov dword ptr [esi + gTintedPolys+0x8], eax
            push edi
            push 1
            call BrActorAllocate
            mov dword ptr [esi + gTintedPolys], eax
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            mov dword ptr [eax + 0x1c], edx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            add esp, 8
            xor ecx, ecx
            cmp word ptr [eax + 0x12], di
            jbe L004d746a
            xor edx, edx
    L004d7449:
            mov eax, dword ptr [eax + 0xc]
            mov ebx, dword ptr [esi + gTintedPolys+0x4]
            inc ecx
            mov dword ptr [eax + edx + 8], ebx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor ebx, ebx
            add edx, 0x28
            mov bx, word ptr [eax + 0x12]
            cmp ecx, ebx
            jl L004d7449
    L004d746a:
            mov ecx, dword ptr [esi + gTintedPolys]
            mov edx, dword ptr [esi + gTintedPolys+0x8]
            mov eax, dword ptr [esp + 0x144]
            mov dword ptr [ecx + 0x18], edx
            mov dword ptr [esi + gTintedPolys+0x6448], edi
            mov dword ptr [esi + gTintedPolys+0x644c], eax
            mov ecx, dword ptr [esi + gTintedPolys+0x8]
            push ecx
            call BrModelAdd
            add esp, 4
            xor edx, edx
            mov ecx, ebp
            push edi
            push edi
            call SetTintedPolyColour
            jmp L004d7a57
            lea esi, [ebp + ebp*4]
            push offset gMatchString_0065e8d8
            shl esi, 6
            add esi, ebp
            lea esi, [esi + esi*4]
            shl esi, 4
            mov dword ptr [esi + gTintedPolys+0x38], eax
            call BrMaterialAllocate
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            je L004d74ec
            push ebx
            mov dword ptr [ebx + 8], 0xc8c8c8
            mov dword ptr [ebx + 0x20], 0x800
            call BrMaterialAdd
            add esp, 4
            mov eax, ebx
    L004d74ec:
            mov dword ptr [esi + gTintedPolys+0x4], eax
            mov ebx, dword ptr [eax + 0x20]
            or ebx, 0x400000
            push offset gMatchString_0065e8d0
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x38]
            mov dword ptr [eax + 0x20], ebx
            call PathCat
            lea edx, [esp + 0x34]
            mov ecx, offset gMisc_storage_space
            call LoadAllImagesInDirectory
            push offset gMatchString_0065e8c4
            call BrMapFind
            mov dword ptr [esi + gTintedPolys+0x44], eax
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            add esp, 4
            mov dword ptr [edx + 0x40], eax
            mov eax, dword ptr [esi + gTintedPolys+0x4]
            push 0x7fff
            push eax
            call BrMaterialUpdate
            add esp, 8
            push offset gMatchString_0065e8b8
            call BrMapFind
            add esp, 4
            mov ebp, eax
            xor edi, edi
            lea ebx, [esi + gTintedPolys+0x48]
    L004d7566:
            push edi
            push 0
            push ebp
            call BrPixelmapPixelGet
            add esp, 0xc
            mov dword ptr [ebx], eax
            inc edi
            add ebx, 4
            cmp edi, 0x100
            jl L004d7566
            push offset gMatchString_0065e8ac
            call BrMapFind
            mov ebx, eax
            xor eax, eax
            add esp, 4
            mov ebp, 0xff
            cmp word ptr [ebx + 0x36], ax
            mov dword ptr [esp + 0x20], ebp
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], eax
            jbe L004d75f4
    L004d75a8:
            xor edi, edi
            cmp word ptr [ebx + 0x34], di
            jbe L004d75dd
    L004d75b0:
            mov ecx, dword ptr [esp + 0x14]
            push ecx
            push edi
            push ebx
            call BrPixelmapPixelGet
            and eax, 0x1f
            add esp, 0xc
            cmp eax, ebp
            jge L004d75c8
            mov ebp, eax
    L004d75c8:
            cmp eax, dword ptr [esp + 0x10]
            jle L004d75d2
            mov dword ptr [esp + 0x10], eax
    L004d75d2:
            xor edx, edx
            inc edi
            mov dx, word ptr [ebx + 0x34]
            cmp edi, edx
            jl L004d75b0
    L004d75dd:
            mov eax, dword ptr [esp + 0x14]
            xor ecx, ecx
            mov cx, word ptr [ebx + 0x36]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L004d75a8
            mov dword ptr [esp + 0x20], ebp
    L004d75f4:
            mov edx, dword ptr [esp + 0x144]
            xor eax, eax
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x28], edx
            fild qword ptr [esp + 0x28]
            sub eax, ebp
            mov dword ptr [esp + 0x10], eax
            lea eax, [esi + gTintedPolys+0x448]
            fidiv dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], eax
            fstp dword ptr [esp + 0x28]
    L004d7629:
            mov ebp, dword ptr [esp + 0x10]
            xor edi, edi
    L004d762f:
            mov ecx, dword ptr [esp + 0x14]
            push ecx
            push edi
            push ebx
            call BrPixelmapPixelGet
            mov edx, dword ptr [esp + 0x2c]
            and eax, 0x1f
            sub eax, edx
            add esp, 0xc
            mov dword ptr [esp + 0x30], eax
            fild dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x28]
            call _ftol
            test eax, eax
            jge L004d7665
            mov dword ptr [ebp], 0
            jmp L004d7678
    L004d7665:
            mov ecx, dword ptr [esp + 0x144]
            cmp eax, ecx
            jbe L004d7675
            mov dword ptr [ebp], ecx
            jmp L004d7678
    L004d7675:
            mov dword ptr [ebp], eax
    L004d7678:
            inc edi
            add ebp, 0x100
            cmp edi, 0x20
            jl L004d762f
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            inc eax
            add edx, 4
            cmp eax, 0x40
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edx
            jl L004d7629
            mov edx, dword ptr [esp + 0x13c]
            mov ecx, 0x800
            xor eax, eax
            lea edi, [esi + gTintedPolys+0x2448]
            rep stosd
            mov ecx, 0x800
            lea edi, [esi + gTintedPolys+0x4448]
            rep stosd
            mov eax, dword ptr [esp + 0x138]
            mov ecx, dword ptr [esp + 0x18]
            push 1
            push 1
            push edx
            mov edx, dword ptr [esp + 0x28]
            push eax
            call BuildTintedPolyModel
            mov dword ptr [esi + gTintedPolys+0x8], eax
            push 0
            push 1
            call BrActorAllocate
            mov dword ptr [esi + gTintedPolys], eax
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            mov dword ptr [eax + 0x1c], ecx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor ecx, ecx
            add esp, 8
            cmp word ptr [eax + 0x12], cx
            jbe L004d772c
            xor edx, edx
    L004d770b:
            mov eax, dword ptr [eax + 0xc]
            mov edi, dword ptr [esi + gTintedPolys+0x4]
            inc ecx
            mov dword ptr [eax + edx + 8], edi
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor edi, edi
            add edx, 0x28
            mov di, word ptr [eax + 0x12]
            cmp ecx, edi
            jl L004d770b
    L004d772c:
            mov ecx, dword ptr [esi + gTintedPolys]
            mov edx, dword ptr [esi + gTintedPolys+0x8]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            push eax
            call BrModelAdd
            mov ebp, dword ptr [esp + 0x28]
            add esp, 4
            jmp L004d7a57
            lea esi, [ebp + ebp*4]
            mov edi, dword ptr [gDefaultOpacity_TintedPoly]
            shl esi, 6
            add esi, ebp
            push offset gMatchString_0065e8d8
            lea esi, [esi + esi*4]
            shl esi, 4
            mov dword ptr [esi + gTintedPolys+0x38], eax
            call BrMaterialAllocate
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            je L004d77b7
            push ebx
            mov dword ptr [ebx + 8], 0xc8c8c8
            mov dword ptr [ebx + 0x20], 0x800
            call BrMaterialAdd
            add esp, 4
            test edi, edi
            je L004d77b7
            shl edi, 0x10
            push 0x40
            mov dword ptr [ebx + 0x58], 0x65e840
            push ebx
            mov dword ptr [gTinted_poly_material_tokens+0xc], edi
            call BrMaterialUpdate
            add esp, 8
    L004d77b7:
            mov ecx, dword ptr [esp + 0x13c]
            mov edx, dword ptr [esp + 0x138]
            push 1
            push 1
            push ecx
            mov ecx, dword ptr [esp + 0x24]
            push edx
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [esi + gTintedPolys+0x4], ebx
            call BuildTintedPolyModel
            mov dword ptr [esi + gTintedPolys+0x8], eax
            push 0
            push 1
            call BrActorAllocate
            mov dword ptr [esi + gTintedPolys], eax
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            mov dword ptr [eax + 0x1c], ecx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor ecx, ecx
            add esp, 8
            cmp word ptr [eax + 0x12], cx
            jbe L004d7830
            xor edx, edx
    L004d780f:
            mov eax, dword ptr [eax + 0xc]
            mov edi, dword ptr [esi + gTintedPolys+0x4]
            inc ecx
            mov dword ptr [eax + edx + 8], edi
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor edi, edi
            add edx, 0x28
            mov di, word ptr [eax + 0x12]
            cmp ecx, edi
            jl L004d780f
    L004d7830:
            mov ecx, dword ptr [esi + gTintedPolys]
            mov edx, dword ptr [esi + gTintedPolys+0x8]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            push eax
            call BrModelAdd
            mov eax, dword ptr [esp + 0x148]
            add esp, 4
            mov dword ptr [esi + gTintedPolys+0x24], eax
            sub eax, 0
            je L004d78a7
            dec eax
            je L004d7872
            mov ecx, offset gMatchFloat_0065e890
            call PDFatalError
            jmp L004d7a57
    L004d7872:
            mov eax, dword ptr [esi + gTintedPolys+0x4]
            push 0x7fff
            mov ebx, dword ptr [eax + 0x20]
            or ebx, 6
            mov dword ptr [eax + 0x20], ebx
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            push ecx
            call BrMaterialUpdate
            mov edx, dword ptr [esp + 0x150]
            add esp, 8
            mov dword ptr [esi + gTintedPolys+0x40], edx
            jmp L004d7a57
    L004d78a7:
            xor eax, eax
            mov edx, dword ptr [esp + 0x14c]
            mov al, byte ptr [esp + 0x14a]
            xor ecx, ecx
            mov dword ptr [esi + gTintedPolys+0x18], eax
            mov eax, dword ptr [esp + 0x148]
            mov cl, ah
            and eax, 0xff
            mov dword ptr [esi + gTintedPolys+0x1c], ecx
            mov dword ptr [esi + gTintedPolys+0x20], eax
            mov dword ptr [esi + gTintedPolys+0x40], edx
            mov eax, dword ptr [esi + gTintedPolys+0x18]
            mov ecx, dword ptr [esi + gTintedPolys+0x1c]
            mov edi, dword ptr [esi + gTintedPolys+0x20]
            shl eax, 8
            or eax, ecx
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            shl eax, 8
            or eax, edi
            push 0x7fff
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            push edx
            jmp L004d7a4f
    L004d7915:
            lea esi, [ebp + ebp*4]
            mov edi, dword ptr [gDefaultOpacity_TintedPoly]
            shl esi, 6
            add esi, ebp
            push offset gMatchString_0065e8d8
            lea esi, [esi + esi*4]
            shl esi, 4
            mov dword ptr [esi + gTintedPolys+0x38], eax
            call BrMaterialAllocate
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            je L004d7979
            push ebx
            mov dword ptr [ebx + 8], 0xc8c8c8
            mov dword ptr [ebx + 0x20], 0x800
            call BrMaterialAdd
            add esp, 4
            test edi, edi
            je L004d7979
            shl edi, 0x10
            push 0x40
            mov dword ptr [ebx + 0x58], 0x65e840
            push ebx
            mov dword ptr [gTinted_poly_material_tokens+0xc], edi
            call BrMaterialUpdate
            add esp, 8
    L004d7979:
            mov eax, dword ptr [esp + 0x13c]
            mov ecx, dword ptr [esp + 0x138]
            mov edx, dword ptr [esp + 0x1c]
            push 1
            push 1
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [esi + gTintedPolys+0x4], ebx
            call BuildTintedPolyModel
            mov dword ptr [esi + gTintedPolys+0x8], eax
            push 0
            push 1
            call BrActorAllocate
            mov dword ptr [esi + gTintedPolys], eax
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            mov dword ptr [eax + 0x1c], edx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor ecx, ecx
            add esp, 8
            cmp word ptr [eax + 0x12], cx
            jbe L004d79f2
            xor edx, edx
    L004d79d1:
            mov eax, dword ptr [eax + 0xc]
            mov edi, dword ptr [esi + gTintedPolys+0x4]
            inc ecx
            mov dword ptr [eax + edx + 8], edi
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            xor edi, edi
            add edx, 0x28
            mov di, word ptr [eax + 0x12]
            cmp ecx, edi
            jl L004d79d1
    L004d79f2:
            mov ecx, dword ptr [esi + gTintedPolys]
            mov edx, dword ptr [esi + gTintedPolys+0x8]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [esi + gTintedPolys+0x8]
            push eax
            call BrModelAdd
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            mov edx, dword ptr [esp + 0x148]
            add esp, 4
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [esi + gTintedPolys+0x4]
            mov ecx, dword ptr [esp + 0x148]
            push 0x7fff
            mov dword ptr [eax + 0x58], 0x65e860
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            shl ecx, 0x10
            mov eax, dword ptr [edx + 0x58]
            mov dword ptr [eax + 0xc], ecx
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            push ecx
    L004d7a4f:
            call BrMaterialUpdate
            add esp, 8
    L004d7a57:
            mov eax, dword ptr [esi + gTintedPolys]
            xor edi, edi
            cmp eax, edi
            je L004d7a73
            mov edx, dword ptr [gTintedPolyCamera]
            push eax
            push edx
            call BrActorAdd
            add esp, 8
    L004d7a73:
            mov ecx, 1
            mov dword ptr [esi + gTintedPolys+0x30], ecx
            mov eax, dword ptr [esi + gTintedPolys]
            cmp eax, edi
            je L004d7a8b
            mov byte ptr [eax + 0x20], cl
    L004d7a8b:
            mov dword ptr [esi + gTintedPolys+0xc], edi
            mov dword ptr [esi + gTintedPolys+0x10], edi
            mov dword ptr [esi + gTintedPolys+0x14], edi
            mov dword ptr [esi + gTintedPolys+0x34], edi
            pop edi
            mov eax, ebp
            pop esi
            pop ebp
            pop ebx
            add esp, 0x124
            ret 0x18
            mov edi, edi
            _emit 0x28
            _emit 0x71
            _emit 0x4d
            _emit 0x00
            _emit 0x28
            _emit 0x72
            _emit 0x4d
            _emit 0x00
            _emit 0xab
            _emit 0x74
            _emit 0x4d
            _emit 0x00
            _emit 0x54
            _emit 0x73
            _emit 0x4d
            _emit 0x00
            _emit 0x53
            _emit 0x77
            _emit 0x4d
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
