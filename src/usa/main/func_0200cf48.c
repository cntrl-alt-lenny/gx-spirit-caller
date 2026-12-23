/* func_0200cf48: conditional shift count, write to mmio. */

void func_0200cf48(unsigned int x, int mode) {
    int shift = 4 - (mode == 2 ? 1 : 0);
    *(volatile unsigned int *)0x040004ac = x >> shift;
}
