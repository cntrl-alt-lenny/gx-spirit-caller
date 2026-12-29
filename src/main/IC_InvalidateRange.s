; Invalidate the instruction cache lines covering the requested byte range.

        .text

        .global IC_InvalidateRange
        .arm
IC_InvalidateRange:
        add     r1, r1, r0
        bic     r0, r0, #0x1f
.L_02092948:
        mcr     p15, 0, r0, c7, c5, 1
        add     r0, r0, #0x20
        cmp     r0, r1
        blt     .L_02092948
        bx      lr
