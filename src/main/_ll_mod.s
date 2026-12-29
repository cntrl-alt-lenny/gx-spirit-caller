; The encoded branch enters the shared body of _ll_sdiv after its prologue.

        .text
        .global _ll_mod
        .arm

_ll_mod:
        stmdb   sp!, {r4, r5, r6, r7, r11, ip, lr}
        mov     r4, r1
        orr     r4, r4, #0x1
        .word   0xea000003                  ; b .L_020b3668 (= _ll_sdiv + 0x10)
