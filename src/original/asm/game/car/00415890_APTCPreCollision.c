/* Original assembly of APTCPreCollision. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00415890
void C2_NAKED C2_HOOK_FASTCALL APTCPreCollision(void) {
    __asm {
            push ecx
            mov eax, dword ptr [gList_collision_infos]
            push ebx
            push ebp
            xor ecx, ecx
            push esi
            push edi
            test eax, eax
            mov dword ptr [gDrivable_on_count], ecx
            je L004158cd
    L004158a6:
            cmp ecx, 0x32
            jae L004158cd
            mov dl, byte ptr [eax + 0x4d4]
            test dl, dl
            je L004158c3
            mov dword ptr [ecx*4 + gDrivable_on_list], eax
            inc ecx
            mov dword ptr [gDrivable_on_count], ecx
    L004158c3:
            mov eax, dword ptr [eax + 0x220]
            test eax, eax
            jne L004158a6
    L004158cd:
            mov eax, dword ptr [gCar_to_view]
            xor ebp, ebp
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x68]
            mov dword ptr [gCar_to_view_original_v], edx
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x6c]
            mov dword ptr [gCar_to_view_original_v+0x4], edx
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [eax + 0x70]
            mov eax, dword ptr [gNum_active_cars]
            test eax, eax
            mov dword ptr [gCar_to_view_original_v+0x8], ecx
            jle L00415a7c
            mov ebx, offset gActive_car_list
    L0041590a:
            mov esi, dword ptr [ebx]
            test esi, esi
            je L00415a6b
            cmp dword ptr [esi + 0xc], 5
            jle L00415a6b
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x10]
            add edx, 0x8c
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            mov eax, dword ptr [esi + 8]
            add esp, 8
            cmp byte ptr [eax + 0x261], 0x10
            jne L00415998
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov edx, dword ptr [eax + 0x268]
            cmp edx, ecx
            jne L00415998
            test esi, esi
            je L0041595d
            cmp dword ptr [esi + 0xc], 8
            je L0041597e
    L0041595d:
            movsx edx, word ptr [eax + 0x278]
            mov dword ptr [esp + 0x10], edx
            fild dword ptr [esp + 0x10]
            fmul dword ptr [esi + 0x1258]
            fmul dword ptr [gMatchFloat_00589690]
            fstp dword ptr [esi + 0x1254]
    L0041597e:
            cmp dword ptr [gNet_mode], 2
            jne L00415991
            mov dword ptr [eax + 0xf0], 1
    L00415991:
            mov ecx, esi
            call SetCollisionFlagsAndStuff
    L00415998:
            mov eax, dword ptr [esi + 4]
            test eax, eax
            jne L00415a6b
            mov ecx, dword ptr [esi + 8]
            mov al, byte ptr [ecx + 0xec]
            test al, al
            je L004159c7
            mov eax, dword ptr [gPalette_fade_time]
            test eax, eax
            je L004159c7
            test esi, esi
            je L004159c7
            cmp dword ptr [esi + 0xc], 8
            je L00415a6b
    L004159c7:
            mov edx, dword ptr [gFace_num__car]
            xor eax, eax
            mov ax, word ptr [ecx + 0x178]
            cmp eax, edx
            je L004159fc
            dec edx
            cmp eax, edx
            jne L004159f2
            mov edx, dword ptr [gFace_count]
            xor eax, eax
            mov ax, word ptr [ecx + 0x174]
            cmp eax, edx
            jg L004159fc
    L004159f2:
            mov edx, offset gWorld_callbacks
            call GetFacesInBox
    L004159fc:
            fld dword ptr [esi + 0xc4]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00415a1b
            push 0x3d23d70a
            mov ecx, esi
            call MoveAndCollideCar
    L00415a1b:
            mov ecx, dword ptr [esi + 8]
            mov ecx, dword ptr [ecx + 0x224]
            test ecx, ecx
            je L00415a6b
            call PhysicsObjectMoveVelocityList
            mov edx, dword ptr [esi + 8]
            mov edi, dword ptr [edx + 0x224]
            test edi, edi
            je L00415a63
    L00415a3a:
            push 0x3d23d70a
            mov edx, edi
            mov ecx, esi
            call AddDrag
            mov edx, dword ptr [edi + 0x224]
            test edx, edx
            je L00415a59
            mov ecx, esi
            call DragChildren
    L00415a59:
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L00415a3a
    L00415a63:
            mov ecx, dword ptr [esi + 8]
            call PositionChildren
    L00415a6b:
            mov eax, dword ptr [gNum_active_cars]
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L0041590a
    L00415a7c:
            mov eax, dword ptr [gNum_active_non_cars]
            xor ebp, ebp
            test eax, eax
            jle L00415b70
            mov edi, offset gActive_non_car_list
            mov ebx, 0x10000
    L00415a95:
            mov esi, dword ptr [edi]
            mov eax, dword ptr [esi + 8]
            mov cl, byte ptr [eax + 0x261]
            test cl, cl
            je L00415abb
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov edx, dword ptr [eax + 0x268]
            cmp edx, ecx
            jne L00415abb
            mov ecx, esi
            call SetCollisionFlagsAndStuff
    L00415abb:
            test dword ptr [esi + 0x100], ebx
            je L00415b03
            mov eax, dword ptr [esi + 0xf8]
            test eax, eax
            je L00415b03
            call GetRaceTime
            cmp dword ptr [esi + 0xf8], eax
            jae L00415b03
            mov edx, dword ptr [esi + 0x100]
            mov eax, dword ptr [esi + 8]
            and edx, 0xffff0100
            mov dword ptr [esi + 0xf8], 0
            or dh, 1
            mov dword ptr [esi + 0x100], edx
            mov byte ptr [eax + 0xec], 0
    L00415b03:
            mov eax, dword ptr [esi + 8]
            mov cl, byte ptr [eax + 0xec]
            test cl, cl
            je L00415b26
            mov ecx, dword ptr [esi + 0x100]
            test cl, cl
            jne L00415b1f
            test ch, 0xff
            je L00415b5f
    L00415b1f:
            mov byte ptr [eax + 0xec], 0
    L00415b26:
            fld dword ptr [esi + 0xc4]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00415b45
            push 0x3d23d70a
            mov ecx, esi
            call MoveAndCollideNonCar
    L00415b45:
            mov ecx, dword ptr [esi + 8]
            mov ecx, dword ptr [ecx + 0x224]
            test ecx, ecx
            je L00415b5f
            call PhysicsObjectMoveVelocityList
            mov ecx, dword ptr [esi + 8]
            call PositionChildren
    L00415b5f:
            mov eax, dword ptr [gNum_active_non_cars]
            inc ebp
            add edi, 4
            cmp ebp, eax
            jl L00415a95
    L00415b70:
            mov eax, dword ptr [gNum_active_cars]
            xor edx, edx
            test eax, eax
            jle L00415bd6
            mov esi, offset gActive_car_list
    L00415b80:
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x4c8]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            jne L00415bc9
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x4c8]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0xc]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            mov ecx, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x10]
            fstp st(0)
    L00415bc9:
            mov eax, dword ptr [gNum_active_cars]
            inc edx
            add esi, 4
            cmp edx, eax
            jl L00415b80
    L00415bd6:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            je L00415c28
            mov esi, dword ptr [gCar_to_view]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0xb4]
            fsub dword ptr [gFneg1000]
            fstp dword ptr [eax + 0xb4]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x10]
            add edx, 0x8c
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            mov ecx, dword ptr [esi + 8]
            add esp, 8
            call PositionChildren
            mov ecx, dword ptr [esi + 8]
            mov edx, 1
            call SetCollisionInfoChildsDoNothing
    L00415c28:
            call MinePreCollisionStuff
            call PedPreCollisionStuff
            call DronePreCollisionStuff
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
    }
}
