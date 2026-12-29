; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global LZ77UnCompReadByCallbackWrite16bit
        .thumb
LZ77UnCompReadByCallbackWrite16bit:
        swi     0x12
        bx      lr
