; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global BitUnPack
        .thumb
BitUnPack:
        swi     0x10
        bx      lr
