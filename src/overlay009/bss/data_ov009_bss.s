; The dialog, and the entries of the dialog and the display in the list of objects to destroy.

        .bss

        .global gOv009_DialogDestructor
gOv009_DialogDestructor:
        .space 0xc
        .global gOv009_Dialog
gOv009_Dialog:
        .space 0x28
        .global gOv009_DisplayDestructor
gOv009_DisplayDestructor:
        .space 0xc
