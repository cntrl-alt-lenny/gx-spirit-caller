; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global IsDebugger
        .thumb
IsDebugger:
        swi     0xf
        bx      lr
