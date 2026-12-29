; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global RLUnCompReadNormalWrite8bit
        .thumb
RLUnCompReadNormalWrite8bit:
        swi     0x14
        bx      lr
