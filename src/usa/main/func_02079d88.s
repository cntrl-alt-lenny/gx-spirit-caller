; OsCountZeroBits — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .global OsCountZeroBits
        .arm
OsCountZeroBits:
    clz r0, r0
    bx lr
