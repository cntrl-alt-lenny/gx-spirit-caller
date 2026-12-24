; Variables of overlay 5 that start at zero.

        .bss

        .global gOv005_KeyboardDestructor
gOv005_KeyboardDestructor:
        .space 0xc
        .global gOv005_Keyboard
gOv005_Keyboard:
        .space 0x3d4
        .global gOv005_DialogDestructor
gOv005_DialogDestructor:
        .space 0xc
        .global gOv005_Dialog
gOv005_Dialog:
        .space 0x34
