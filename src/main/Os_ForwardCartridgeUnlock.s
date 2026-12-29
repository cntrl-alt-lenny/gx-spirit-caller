; Jump through r1 so the argument in r0 reaches Os_UnlockCartridgeBus unchanged.

        .text
        .extern Os_UnlockCartridgeBus
        .global Os_ForwardCartridgeUnlock
        .arm
Os_ForwardCartridgeUnlock:
        ldr     r1, [pc, #0]
        bx      r1
        .word   Os_UnlockCartridgeBus
