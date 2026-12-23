/* Original assembly of CreateAccentPolyActor. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045aa60
void C2_NAKED C2_HOOK_STDCALL CreateAccentPolyActor(float pX, float pY, float pWidth, float pHeight) {
    __asm {
            mov eax, dword ptr [gAcc_poly_material]
            test eax, eax
            jne L0045aaca
            push offset gMatchString_00596428
            call BrMaterialAllocate
            mov dword ptr [gAcc_poly_material], eax
            mov dword ptr [eax + 8], 0x80
            mov eax, dword ptr [gAcc_poly_material]
            add esp, 4
            mov dword ptr [eax + 0x20], 0x800
            mov ecx, dword ptr [gAcc_poly_material]
            push ecx
            call BrMaterialAdd
            mov edx, dword ptr [gAcc_poly_material]
            add esp, 4
            mov dword ptr [edx + 0x58], 0x5962f8
            mov eax, dword ptr [gAcc_poly_material]
            push 0x40
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [ecx + 0xc], 0x800000
            mov edx, dword ptr [gAcc_poly_material]
            push edx
            call BrMaterialUpdate
            add esp, 8
    L0045aaca:
            mov eax, dword ptr [gAcc_poly_actor]
            test eax, eax
            jne L0045acc2
            push 2
            push 6
            push offset gMatchString_0059641c
            call BrModelAllocate
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [gAcc_poly_model], eax
            mov eax, dword ptr [eax + 8]
            add esp, 0xc
            fld dword ptr [esp + 8]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gAcc_poly_model]
            fchs
            mov eax, dword ptr [edx + 8]
            fst dword ptr [eax + 4]
            mov ecx, dword ptr [gAcc_poly_model]
            mov eax, 0xbf8147ae
            fld dword ptr [esp + 0xc]
            mov edx, dword ptr [ecx + 8]
            fadd dword ptr [esp + 4]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [ecx + 8]
            fst dword ptr [esp + 0xc]
            fst dword ptr [edx + 0x28]
            mov ecx, dword ptr [gAcc_poly_model]
            fld st(1)
            mov edx, dword ptr [ecx + 8]
            fstp dword ptr [edx + 0x2c]
            mov ecx, dword ptr [gAcc_poly_model]
            fld dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            fadd dword ptr [esp + 8]
            mov dword ptr [edx + 0x30], eax
            mov ecx, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 4]
            mov dword ptr [edx + 0x50], ecx
            mov edx, dword ptr [gAcc_poly_model]
            fchs
            mov ecx, dword ptr [edx + 8]
            fst dword ptr [esp + 8]
            fstp dword ptr [ecx + 0x54]
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x58], eax
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            fstp dword ptr [ecx + 0x78]
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            fstp dword ptr [ecx + 0x7c]
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0x80], eax
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + 0xc]
            mov dword ptr [ecx + 0xa0], edx
            mov ecx, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 8]
            mov dword ptr [edx + 0xa4], ecx
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0xa8], eax
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [esp + 4]
            mov dword ptr [ecx + 0xc8], edx
            mov ecx, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 8]
            mov dword ptr [edx + 0xcc], ecx
            mov edx, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ecx + 0xd0], eax
            mov edx, dword ptr [gAcc_poly_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax], 0
            mov ecx, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [ecx + 0xc]
            push 0
            push 1
            mov word ptr [edx + 2], 1
            mov eax, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 4], 2
            mov edx, dword ptr [gAcc_poly_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x28], 3
            mov ecx, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 0x2a], 4
            mov eax, dword ptr [gAcc_poly_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2c], 5
            call BrActorAllocate
            mov edx, dword ptr [gAcc_poly_material]
            mov dword ptr [gAcc_poly_actor], eax
            mov dword ptr [eax + 0x1c], edx
            mov eax, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [gAcc_poly_material]
            add esp, 8
            mov ecx, dword ptr [eax + 0xc]
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [gAcc_poly_model]
            mov edx, dword ptr [gAcc_poly_material]
            mov ecx, dword ptr [eax + 0xc]
            mov dword ptr [ecx + 0x30], edx
            mov ecx, dword ptr [gAcc_poly_actor]
            mov eax, dword ptr [gAcc_poly_model]
            mov dword ptr [ecx + 0x18], eax
            mov edx, dword ptr [gAcc_poly_model]
            push edx
            call BrModelAdd
            add esp, 4
    L0045acc2:
            mov eax, dword ptr [gRender_acc_poly_actor]
            test eax, eax
            jne L0045acea
            mov eax, dword ptr [gAcc_poly_actor]
            mov ecx, dword ptr [g2d_camera]
            push eax
            push ecx
            mov dword ptr [gRender_acc_poly_actor], 1
            call BrActorAdd
            add esp, 8
    L0045acea:
            ret 0x10
            nop
            nop
            nop
    }
}
