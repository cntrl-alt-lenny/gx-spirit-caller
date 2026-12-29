; Set r4 for the remainder. The division entry joins this routine with r4 clear.

        .text
        .extern .L_020b3a84

        .global _ull_mod
        .arm
_ull_mod:
        stmdb   sp!, {r4, r5, r6, r7, r11, ip, lr}
        mov     r4, #0x1
loop_top:
        orrs    r5, r3, r2
        bne     not_zero
        ldmia   sp!, {r4, r5, r6, r7, r11, ip, lr}
        bx      lr
not_zero:
        orrs    r5, r1, r3
        .word   0x1affffa5                      ; bne .L_020b36cc (inside _ll_sdiv)
        mov     r1, r2
        bl      .L_020b3a84                     ; _u32_div_f + 8
        cmp     r4, #0x0
        movne   r0, r1
        mov     r1, #0x0
        ldmia   sp!, {r4, r5, r6, r7, r11, ip, lr}
        bx      lr
