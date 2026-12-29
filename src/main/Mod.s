; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global Mod
        .thumb
Mod:
        swi     0x9
        mov     r0, r1
        bx      lr
