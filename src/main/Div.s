; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global Div
        .thumb
Div:
        swi     0x9
        bx      lr
