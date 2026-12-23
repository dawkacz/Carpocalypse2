/* Original assembly of ConvexHull3D. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00420fb0
tPhysicsError C2_NAKED C2_HOOK_FASTCALL ConvexHull3D(tCollision_shape_polyhedron_data* pPolyhedron) {
    __asm {
            mov eax, 0x1518
            call _chkstk
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            cmp dword ptr [ebp], 0x12c
            jle L00420fd0
            mov dword ptr [ebp], 0x12c
    L00420fd0:
            mov ebx, dword ptr [ebp]
            mov esi, dword ptr [ebp + 0xc]
            lea edi, [esp + 0x718]
            lea edx, [esp + 0x1c]
            lea ecx, [ebx + ebx*2]
            mov dword ptr [esp + 0x18], ebx
            shl ecx, 2
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, ebp
            call ProcessTetrahedronPolyhedronCollisionShape
            test eax, eax
            je L00421054
            cmp eax, 1
            jne L00421014
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1518
            ret
    L00421014:
            mov edi, dword ptr [ebp + 0xc]
            lea ecx, [ebx + ebx*2]
            shl ecx, 2
            mov edx, ecx
            lea esi, [esp + 0x718]
            shr ecx, 2
            mov dword ptr [ebp], ebx
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, ebp
            call AddPolyhedronCollisionShapePlanes
            test eax, eax
            jne L004211d8
            mov eax, 2
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1518
            ret
    L00421054:
            test ebx, ebx
            mov byte ptr [esp + 0x10], 4
            mov byte ptr [esp + 0x14], 0
            jle L004210ed
            mov edi, dword ptr [esp + 0x10]
            xor eax, eax
    L0042106c:
            lea esi, [eax + eax*2]
            lea eax, [esp + 0x1c]
            shl esi, 2
            push eax
            push edi
            lea ebx, [esp + esi + 0x720]
            mov ecx, ebp
            mov edx, ebx
            call PolyhedronCollisionShape_AddPoint
            test eax, eax
            je L004210d0
            mov cl, byte ptr [esp + 0x10]
            mov al, byte ptr [esp + 0x14]
            cmp cl, al
            je L004210c8
            mov edx, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [ebx]
            and edi, 0xff
            lea eax, [edi + edi*2]
            shl eax, 2
            mov dword ptr [eax + edx], ecx
            mov edx, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [esp + esi + 0x71c]
            mov dword ptr [eax + edx + 4], ecx
            mov edx, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [esp + esi + 0x720]
            mov dword ptr [eax + edx + 8], ecx
    L004210c8:
            inc byte ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x10]
    L004210d0:
            mov bl, byte ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            inc bl
            mov byte ptr [esp + 0x14], bl
            mov eax, dword ptr [esp + 0x14]
            and eax, 0xff
            cmp eax, ecx
            jl L0042106c
            jmp L004210f1
    L004210ed:
            mov edi, dword ptr [esp + 0x10]
    L004210f1:
            and edi, 0xff
            xor bl, bl
            mov eax, edi
            mov dword ptr [ebp], edi
            test eax, eax
            mov byte ptr [esp + 0x10], 0
            mov byte ptr [esp + 0x14], bl
            jle L004211c9
            mov eax, dword ptr [esp + 0x14]
    L00421113:
            mov edi, dword ptr [ebp + 4]
            xor esi, esi
            test edi, edi
            jle L004211ac
            mov ecx, dword ptr [ebp + 0x10]
    L00421123:
            cmp byte ptr [ecx], bl
            je L00421136
            cmp byte ptr [ecx + 1], bl
            je L00421136
            inc esi
            add ecx, 2
            cmp esi, edi
            jl L00421123
            jmp L004211ac
    L00421136:
            cmp byte ptr [esp + 0x10], bl
            je L004211a8
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ebp + 0xc]
            and eax, 0xff
            and ecx, 0xff
            lea eax, [eax + eax*2]
            lea ecx, [ecx + ecx*2]
            shl eax, 2
            shl ecx, 2
            mov esi, dword ptr [eax + edx]
            mov dword ptr [ecx + edx], esi
            mov edx, dword ptr [ebp + 0xc]
            mov esi, dword ptr [eax + edx + 4]
            mov dword ptr [ecx + edx + 4], esi
            mov edx, dword ptr [ebp + 0xc]
            mov eax, dword ptr [eax + edx + 8]
            mov dword ptr [ecx + edx + 8], eax
            mov eax, dword ptr [ebp + 4]
            xor ecx, ecx
            test eax, eax
            jle L004211a8
    L0042117f:
            mov edx, dword ptr [ebp + 0x10]
            lea eax, [edx + ecx*2]
            mov dl, byte ptr [edx + ecx*2]
            cmp dl, bl
            jne L00421194
            mov dl, byte ptr [esp + 0x10]
            mov byte ptr [eax], dl
            jmp L004211a0
    L00421194:
            cmp byte ptr [eax + 1], bl
            jne L004211a0
            mov dl, byte ptr [esp + 0x10]
            mov byte ptr [eax + 1], dl
    L004211a0:
            mov eax, dword ptr [ebp + 4]
            inc ecx
            cmp ecx, eax
            jl L0042117f
    L004211a8:
            inc byte ptr [esp + 0x10]
    L004211ac:
            inc bl
            mov edx, dword ptr [ebp]
            mov byte ptr [esp + 0x14], bl
            mov eax, dword ptr [esp + 0x14]
            mov ecx, eax
            and ecx, 0xff
            cmp ecx, edx
            jl L00421113
    L004211c9:
            mov edx, dword ptr [esp + 0x10]
            and edx, 0xff
            xor eax, eax
            mov dword ptr [ebp], edx
    L004211d8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1518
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
            nop
    }
}
