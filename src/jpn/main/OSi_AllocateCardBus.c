/* OSi_AllocateCardBus: clear bit 11 (0x800) of REG_IME at 0x04000204.
 * Sibling of OSi_FreeCardBus with `bic` instead of `orr`.
 */

void OSi_AllocateCardBus(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p &= ~0x800u;
}
