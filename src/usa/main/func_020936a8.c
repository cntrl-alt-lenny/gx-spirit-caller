/* func_020936a8: clear the IRQ mask bit (CPSR bit 7), re-enabling IRQs; return the previous value of
 * that bit as r0.
 *
 * mrs/msr are privileged CPSR-access instructions with no C equivalent
 * — ships as `asm void` + `nofralloc`, same technique as
 * src/main/OS_DisableIrq.c.
 */

asm void func_020936a8(void) {
    nofralloc
    mrs     r0, cpsr
    bic     r1, r0, #0x80
    msr     cpsr_c, r1
    and     r0, r0, #0x80
    bx      lr
}
