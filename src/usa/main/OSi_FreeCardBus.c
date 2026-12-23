/* OSi_FreeCardBus: set bit 11 (0x800) of REG_IME at 0x04000204. */

void OSi_FreeCardBus(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p |= 0x800;
}
