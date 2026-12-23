/* OS_RestoreInterrupts_IrqAndFiq: replace the IRQ+FIQ mask bits (6, 7) of CPSR with the
 * bits passed in r0; return the previous mask bits as r0. Companion to
 * OS_DisableInterrupts_IrqAndFiq — restores whatever the caller passes (typically that
 * function's saved-mask result), mirroring the OS_DisableIrq/
 * OS_RestoreIrq pairing (likely OS_RestoreIrqFiq's real NitroSDK
 * identity, but not renamed here — see OS_EnableInterrupts.c for why).
 *
 * mrs/msr are privileged CPSR-access instructions with no C equivalent
 * — ships as `asm void` + `nofralloc`, same technique as
 * src/main/OS_DisableIrq.c.
 */

asm void OS_RestoreInterrupts_IrqAndFiq(void) {
    nofralloc
    mrs     r1, cpsr
    bic     r2, r1, #0xc0
    orr     r2, r2, r0
    msr     cpsr_c, r2
    and     r0, r1, #0xc0
    bx      lr
}
