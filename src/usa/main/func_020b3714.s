; _ll_udiv — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .global _ll_udiv
        .arm
_ll_udiv:
    stmdb sp!, {r4, r5, r6, r7, fp, ip, lr}
    mov r4, #0x0
    .word 0xea000001
