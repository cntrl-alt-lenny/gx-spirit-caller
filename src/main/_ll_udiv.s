; Clear r4 for division and branch past the prologue of _ull_mod.

        .text
        .global _ll_udiv
        .arm
_ll_udiv:
        stmdb   sp!, {r4, r5, r6, r7, r11, ip, lr}
        mov     r4, #0x0
        .word   0xea000001                      ; b .L_020b381c (_ull_mod + 8)
