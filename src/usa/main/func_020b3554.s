; _ll_mod — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .global _ll_mod
        .arm
_ll_mod:
    stmdb sp!, {r4, r5, r6, r7, fp, ip, lr}
    mov r4, r1
    orr r4, r4, #0x1
    .word 0xea000003
