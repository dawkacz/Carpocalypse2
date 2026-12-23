/* Original assembly of V1Model_Render. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00542960
br_error C2_NAKED C2_HOOK_STDCALL V1Model_Render(br_geometry_v1_model_soft* self, br_soft_renderer* renderer, v11model* model, br_renderer_state_stored* default_state, br_token type, br_boolean on_screen) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x18]
            push edi
            push esi
            call CheckPrimitiveState
            mov dword ptr [rend+0x58], esi
            mov edi, 1
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [rend+0x5c], eax
            mov ecx, dword ptr [esi + 0x568]
            mov dword ptr [scache+0xe4], ecx
            mov edx, dword ptr [esi + 0x56c]
            mov dword ptr [scache+0xe8], edx
            mov eax, dword ptr [esi + 0x570]
            mov dword ptr [scache+0xec], eax
            mov eax, dword ptr [scache+0x4ac]
            mov ecx, dword ptr [esi + 0x574]
            test eax, eax
            mov dword ptr [scache+0xf0], ecx
            jne L005429c7
            push esi
            call StaticCacheUpdate_PerScene
            mov dword ptr [scache+0x4ac], edi
    L005429c7:
            mov eax, dword ptr [scache+0x4a8]
            test eax, eax
            jne L005429dc
            push esi
            call StaticCacheUpdate_PerModel
            mov dword ptr [scache+0x4a8], edi
    L005429dc:
            mov ecx, dword ptr [esp + 0x20]
            xor eax, eax
            mov dword ptr [esp + 0x1c], eax
            cmp word ptr [ecx + 8], ax
            jbe L00542f50
            jmp L005429fa
    L005429f2:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x20]
    L005429fa:
            mov edx, dword ptr [ecx + 0x18]
            lea eax, [eax + eax*8]
            shl eax, 2
            xor edi, edi
            mov edx, dword ptr [edx + eax + 4]
            mov dword ptr [rend+0x24], edx
            mov edx, dword ptr [ecx + 0x18]
            mov edx, dword ptr [edx + eax + 0x10]
            mov dword ptr [rend+0x28], edx
            mov edx, dword ptr [ecx + 0x18]
            mov edx, dword ptr [edx + eax + 8]
            mov dword ptr [rend+0x2c], edx
            mov edx, dword ptr [ecx + 0x18]
            mov edx, dword ptr [edx + eax + 0x14]
            mov dword ptr [rend+0x30], edx
            mov edx, dword ptr [ecx + 0x18]
            mov di, word ptr [edx + eax + 0x1c]
            mov dword ptr [rend+0x34], edi
            mov edx, dword ptr [ecx + 0x18]
            xor edi, edi
            mov di, word ptr [edx + eax + 0x1e]
            mov dword ptr [rend+0x38], edi
            mov edx, dword ptr [ecx + 0x18]
            xor edi, edi
            mov di, word ptr [edx + eax + 0x20]
            mov dword ptr [rend+0x3c], edi
            mov ecx, dword ptr [ecx + 0x18]
            mov eax, dword ptr [ecx + eax]
            test eax, eax
            jne L00542a72
            mov eax, dword ptr [esp + 0x24]
    L00542a72:
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            je L00542a89
            mov edx, dword ptr [esi]
            push -1
            push eax
            push esi
            call dword ptr [edx + 0xc4]
            add esp, 0xc
    L00542a89:
            cmp dword ptr [esi + 0x580], 0x101
            jne L00542ab0
            mov eax, dword ptr [esi + 0x584]
            test eax, eax
            je L00542ab0
            mov eax, dword ptr [esi + 0x588]
            test eax, eax
            je L00542ab0
            mov ebx, 1
            jmp L00542ab2
    L00542ab0:
            xor ebx, ebx
    L00542ab2:
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esi + 0x794]
            push edx
            push ebx
            mov ecx, dword ptr [eax]
            push offset rend+0x54
            push offset rend+0x50
            push offset rend+0x4c
            push eax
            call dword ptr [ecx + 0x70]
            add esp, 0x18
            test eax, eax
            jne L00542f81
            mov ebp, dword ptr [rend+0x4c]
            test byte ptr [ebp + 0x14], 8
            je L00542b11
            cmp dword ptr [esi + 0x580], 0x1b3
            jne L00542b11
            mov eax, dword ptr [esi + 0x584]
            test eax, eax
            je L00542b11
            mov eax, dword ptr [esi + 0x588]
            test eax, eax
            je L00542b11
            mov eax, 1
            jmp L00542b13
    L00542b11:
            xor eax, eax
    L00542b13:
            mov edi, dword ptr [esi + 0x24]
            or ebx, eax
            and edi, 0xffffff
            mov dword ptr [scache+0xe0], edi
            fld dword ptr [esi + 0x28]
            fmul dword ptr [gMatchFloat_0058c8dc]
            call _ftol
            shl eax, 0x18
            or edi, eax
            mov dword ptr [scache+0xe0], edi
            mov dword ptr [esi + 0x6b0], ebp
            mov eax, dword ptr [rend+0x4c]
            mov dword ptr [esi + 0x6e8], eax
            mov eax, dword ptr [rend+0x50]
            test eax, eax
            jne L00542b6e
            mov eax, dword ptr [rend+0x54]
            test eax, eax
            jne L00542b6e
            mov eax, dword ptr [esi + 0x788]
            test eax, eax
            jne L00542e99
    L00542b6e:
            push esi
            call CacheUpdate
            push esi
            call GeometryFunctionReset
            push esi
            call PrimBlockReset
            push offset V1Faces_ScratchAllocate
            push esi
            call GeometryFunctionBothAdd
            push offset Vertex_ClearFlags
            push esi
            call GeometryFunctionAdd
            mov eax, dword ptr [esi + 0x18]
            mov edi, 0xae
            cmp eax, edi
            jne L00542bad
            push offset Vertex_ClearFlags
            push esi
            call GeometryFunctionOnScreenAdd
    L00542bad:
            mov eax, dword ptr [esi + 0x18]
            sub eax, 0xad
            je L00542bde
            dec eax
            je L00542bcc
            push offset V1Face_CullNone
            push esi
            call GeometryFunctionAdd
            push offset V1Face_OS_CullNone
            jmp L00542bee
    L00542bcc:
            push offset V1Face_CullTwoSided
            push esi
            call GeometryFunctionAdd
            push offset V1Face_OS_CullTwoSided
            jmp L00542bee
    L00542bde:
            push offset V1Face_CullOneSided
            push esi
            call GeometryFunctionAdd
            push offset V1Face_OS_CullOneSided
    L00542bee:
            push esi
            call GeometryFunctionOnScreenAdd
            push offset V1Face_Outcode
            push esi
            call VertexGeometryFns
            push offset V1Face_Render
            push esi
            call GeometryFunctionAdd
            cmp dword ptr [esi + 0x18], 0xad
            jne L00542c1a
            push offset V1Face_OS_Render
            jmp L00542c1f
    L00542c1a:
            push offset V1Face_OSV_Render
    L00542c1f:
            push esi
            call GeometryFunctionOnScreenAdd
            push offset ScratchFree
            push esi
            call GeometryFunctionBothAdd
            mov eax, dword ptr [rend+0x4c]
            test ebx, ebx
            mov ecx, dword ptr [eax + 0x28]
            je L00542c95
            test ecx, ecx
            jne L00542c6e
            mov ecx, dword ptr [eax + 0x24]
            test ecx, ecx
            jne L00542c6e
            mov eax, dword ptr [eax + 0x10]
            sub eax, 0xd1
            je L00542c67
            sub eax, 0x39
            je L00542c60
            dec eax
            jne L00542ccb
            push offset OpHeapAddTriangle
            jmp L00542cc5
    L00542c60:
            push offset OpHeapAddLine
            jmp L00542cc5
    L00542c67:
            push offset OpHeapAddPoint
            jmp L00542cc5
    L00542c6e:
            mov eax, dword ptr [eax + 0x10]
            sub eax, 0xd1
            je L00542c8e
            sub eax, 0x39
            je L00542c87
            dec eax
            jne L00542ccb
            push offset OpHeapAddTriangleConvert
            jmp L00542cc5
    L00542c87:
            push offset OpHeapAddLineConvert
            jmp L00542cc5
    L00542c8e:
            push offset OpHeapAddPointConvert
            jmp L00542cc5
    L00542c95:
            test ecx, ecx
            jne L00542ca0
            mov ecx, dword ptr [eax + 0x24]
            test ecx, ecx
            je L00542ccb
    L00542ca0:
            mov eax, dword ptr [eax + 0x10]
            sub eax, 0xd1
            je L00542cc0
            sub eax, 0x39
            je L00542cb9
            dec eax
            jne L00542ccb
            push offset RenderConvert3
            jmp L00542cc5
    L00542cb9:
            push offset RenderConvert2
            jmp L00542cc5
    L00542cc0:
            push offset RenderConvert1
    L00542cc5:
            push esi
            call PrimBlockAddBoth
    L00542ccb:
            mov ecx, dword ptr [rend+0x4c]
            mov eax, dword ptr [ecx + 0x10]
            sub eax, 0xd1
            je L00542ddd
            sub eax, 0x39
            je L00542da2
            dec eax
            jne L00542e4f
            mov eax, dword ptr [esi + 0x748]
            test eax, eax
            je L00542d5e
            test byte ptr [ecx + 0x14], 2
            je L00542d34
            mov eax, dword ptr [ecx + 0x2c]
            cmp eax, 0x400
            jne L00542d10
            push offset OpTriangleReplicateConstantI
            jmp L00542d2e
    L00542d10:
            xor ecx, ecx
            cmp eax, 0x800
            sete cl
            or ecx, 0x3000
            je L00542d29
            push offset OpTriangleReplicateConstantRGB
            jmp L00542d2e
    L00542d29:
            push offset OpTriangleReplicateConstant
    L00542d2e:
            push esi
            call PrimBlockAddBoth
    L00542d34:
            push offset OpTriangleClipConstantSurf
            push esi
            call PrimBlockAdd
            cmp dword ptr [esi + 0x18], edi
            jne L00542d51
            push offset OpTriangleTwoSidedConstantSurf
            push esi
            call PrimBlockOnScreenAdd
            jmp L00542d69
    L00542d51:
            push offset OpTriangleConstantSurf
            push esi
            call PrimBlockOnScreenAdd
            jmp L00542d69
    L00542d5e:
            push offset OpTriangleClip
            push esi
            call PrimBlockAdd
    L00542d69:
            mov edx, dword ptr [rend+0x4c]
            test byte ptr [edx + 0x14], 4
            je L00542e4f
            push offset OpTriangleSubdivide
            push esi
            call PrimBlockAdd
            push offset OpTriangleSubdivideOnScreen
            push esi
            call PrimBlockOnScreenAdd
            mov eax, dword ptr [rend+0x4c]
            mov ecx, dword ptr [eax + 0x30]
            push ecx
            call SubdivideSetThreshold
            jmp L00542e4f
    L00542da2:
            push offset OpLineClip
            push esi
            call PrimBlockAdd
            push offset OpTriangleToLines
            push esi
            call PrimBlockAddBoth
            mov eax, dword ptr [esi + 0x748]
            test eax, eax
            je L00542e4f
            mov edx, dword ptr [rend+0x4c]
            mov eax, dword ptr [edx + 0x2c]
            cmp eax, 0x400
            jne L00542e14
            push offset OpTriangleReplicateConstantI
            jmp L00542e32
    L00542ddd:
            push offset OpTriangleToPoints
            push esi
            call PrimBlockAdd
            push offset OpTriangleToPoints_OS
            push esi
            call PrimBlockOnScreenAdd
            mov eax, dword ptr [esi + 0x748]
            test eax, eax
            je L00542e4f
            mov edx, dword ptr [rend+0x4c]
            mov eax, dword ptr [edx + 0x2c]
            cmp eax, 0x400
            jne L00542e14
            push offset OpTriangleReplicateConstantI
            jmp L00542e32
    L00542e14:
            xor ecx, ecx
            cmp eax, 0x800
            sete cl
            or ecx, 0x3000
            je L00542e2d
            push offset OpTriangleReplicateConstantRGB
            jmp L00542e32
    L00542e2d:
            push offset OpTriangleReplicateConstant
    L00542e32:
            push esi
            call PrimBlockAddBoth
            cmp dword ptr [esi + 0x18], edi
            jne L00542e44
            push offset OpTriangleTwoSidedConstantSurf
            jmp L00542e49
    L00542e44:
            push offset OpTriangleConstantSurf
    L00542e49:
            push esi
            call PrimBlockAddBoth
    L00542e4f:
            cmp dword ptr [esi + 0x18], edi
            jne L00542e69
            mov eax, dword ptr [esi + 0x724]
            test eax, eax
            je L00542e69
            push offset OpTriangleRelightTwoSided
            push esi
            call PrimBlockAddBoth
    L00542e69:
            mov eax, dword ptr [esi + 0x48]
            cmp eax, 0xb8
            je L00542e7a
            cmp eax, 0xb7
            jne L00542e85
    L00542e7a:
            push offset OpTriangleMappingWrapFix
            push esi
            call PrimBlockAddBoth
    L00542e85:
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esi + 0x788], 1
            mov dword ptr [esi + 0x720], edx
    L00542e99:
            mov eax, dword ptr [esp + 0x2c]
            test eax, eax
            je L00542ecf
            mov eax, dword ptr [esi + 0x668]
            xor edi, edi
            test eax, eax
            jle L00542efb
            mov ebx, dword ptr [esp + 0x18]
            lea ebp, [esi + 0x66c]
    L00542eb7:
            push esi
            push ebx
            call dword ptr [ebp]
            mov eax, dword ptr [esi + 0x668]
            add esp, 8
            inc edi
            add ebp, 4
            cmp edi, eax
            jl L00542eb7
            jmp L00542efb
    L00542ecf:
            mov eax, dword ptr [esi + 0x624]
            xor edi, edi
            test eax, eax
            jle L00542efb
            lea ebp, [esi + 0x628]
    L00542ee1:
            mov eax, dword ptr [esp + 0x18]
            push esi
            push eax
            call dword ptr [ebp]
            mov eax, dword ptr [esi + 0x624]
            add esp, 8
            inc edi
            add ebp, 4
            cmp edi, eax
            jl L00542ee1
    L00542efb:
            mov edi, dword ptr [esp + 0x10]
            test edi, edi
            je L00542f1f
            mov ecx, dword ptr [esi]
            push 0x100
            push edi
            push esi
            call dword ptr [ecx + 0xc0]
            add esp, 0xc
            mov dword ptr [edi + 0x250], 1
    L00542f1f:
            mov eax, dword ptr [esi + 0x794]
            mov ecx, dword ptr [rend+0x4c]
            push ecx
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0x74]
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x24]
            xor edx, edx
            add esp, 8
            mov dx, word ptr [ecx + 8]
            inc eax
            cmp eax, edx
            mov dword ptr [esp + 0x1c], eax
            jl L005429f2
    L00542f50:
            mov edx, dword ptr [scache+0xe4]
            mov dword ptr [esi + 0x568], edx
            mov eax, dword ptr [scache+0xe8]
            mov dword ptr [esi + 0x56c], eax
            mov ecx, dword ptr [scache+0xec]
            mov dword ptr [esi + 0x570], ecx
            mov edx, dword ptr [scache+0xf0]
            mov dword ptr [esi + 0x574], edx
            xor eax, eax
    L00542f81:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 0x18
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
