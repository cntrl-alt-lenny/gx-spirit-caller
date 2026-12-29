; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global SoftReset
        .thumb
SoftReset:
        swi     0x0
        bx      lr
