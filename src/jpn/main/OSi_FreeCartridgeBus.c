/* OSi_FreeCartridgeBus: set bit 7 (0x80) of REG_IME at 0x04000204. */

void OSi_FreeCartridgeBus(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p |= 0x80;
}
