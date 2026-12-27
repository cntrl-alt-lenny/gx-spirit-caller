void GXS_SetGraphicsMode(unsigned int v) {
    volatile unsigned int *p = (volatile unsigned int *)0x04001000;
    *p = (*p & ~0x7u) | v;
}
