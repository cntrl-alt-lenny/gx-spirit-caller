; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global VBlankIntrWait
        .thumb
VBlankIntrWait:
        mov     r2, #0
        swi     0x5
        bx      lr
