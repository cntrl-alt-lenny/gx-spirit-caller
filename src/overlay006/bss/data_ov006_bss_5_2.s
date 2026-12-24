; The dialog, the card on the pen and the glyphs: variables without a value at the start.

        .bss

        .global gOv006_DialogDestructor
gOv006_DialogDestructor:
        .space 0xc
        .global gOv006_Dialog
gOv006_Dialog:
        .space 0x8c
        .global gOv006_DragDestructor
gOv006_DragDestructor:
        .space 0xc
        .global gOv006_Drag
gOv006_Drag:
        .space 0x2c
        .global gOv006_GlyphsDestructor
gOv006_GlyphsDestructor:
        .space 0xc
        .global gOv006_Glyphs
gOv006_Glyphs:
        .space 0x68
