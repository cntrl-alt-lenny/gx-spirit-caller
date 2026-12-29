; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global RLUnCompReadByCallbackWrite16bit
        .thumb
RLUnCompReadByCallbackWrite16bit:
        swi     0x15
        bx      lr
