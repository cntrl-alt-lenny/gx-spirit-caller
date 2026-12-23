/* func_02090828: clear bit 11 (0x800) of REG_IME at 0x04000204.
 * Sibling of func_02090810 with `bic` instead of `orr`.
 */

void func_02090828(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p &= ~0x800u;
}
