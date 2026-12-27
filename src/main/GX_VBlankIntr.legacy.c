int GX_VBlankIntr(int enable) {
    volatile unsigned short *reg = (volatile unsigned short *)0x04000004;
    int old = *reg & 8;
    if (enable) {
        *reg = *reg | 8;
    } else {
        *reg = *reg & ~8;
    }
    return old;
}
