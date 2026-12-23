/* func_02027e80: clear bit 4 in `p->f_de` (u16). */
void func_02027e80(void *p) {
    unsigned short *f = (unsigned short *)((char *)p + 0xde);
    *f &= ~0x10;
}
