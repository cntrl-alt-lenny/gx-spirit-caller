; Os_ForwardCartridgeUnlock: mwldarm interwork veneer (C-31) — brief 191 recipe,
; ARM variant. 12-byte ARM-mode long-distance veneer bridging an ARM
; caller to ARM target Os_UnlockCartridgeBus.
;
;     ldr   r1, [pc, #0]
;     bx    r1
;     .word 0x020909b0
;
; Uses r1 (not the linker's default `ip`/r12) — encoded into the
; orig binary. Brief 191 § "ARM 12-byte form" template.

        .text
        .extern Os_UnlockCartridgeBus
        .global Os_ForwardCartridgeUnlock
        .arm
Os_ForwardCartridgeUnlock:
        ldr     r1, [pc, #0]
        bx      r1
        .word   Os_UnlockCartridgeBus
