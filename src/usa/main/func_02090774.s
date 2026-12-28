; Os_ForwardCartridgeUnlock — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern Os_UnlockCartridgeBus
        .global Os_ForwardCartridgeUnlock
        .arm
Os_ForwardCartridgeUnlock:
    ldr r1, _LIT0
    bx r1
_LIT0: .word Os_UnlockCartridgeBus
