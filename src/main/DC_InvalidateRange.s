; Start at the cache line containing the first byte and invalidate each line in the range.

        .text

        .global DC_InvalidateRange
        .arm
DC_InvalidateRange:
        add     r1, r1, r0
        bic     r0, r0, #0x1f
.L_020928d4:
        mcr     p15, 0, r0, c7, c6, 1
        add     r0, r0, #0x20
        cmp     r0, r1
        blt     .L_020928d4
        bx      lr
