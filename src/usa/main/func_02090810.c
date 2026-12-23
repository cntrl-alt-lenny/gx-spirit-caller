/* func_02090810: set bit 11 (0x800) of REG_IME at 0x04000204. */

void func_02090810(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p |= 0x800;
}
