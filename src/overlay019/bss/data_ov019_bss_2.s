; Variables of overlay 19 that start at zero.

        .bss

        .global gOv019_TextBuffer
gOv019_TextBuffer:
        .space 0x500
        .global gOv019_PortraitPalettes
gOv019_PortraitPalettes:
        .space 0x8
        .global gOv019_InfoDestructor
gOv019_InfoDestructor:
        .space 0xc
