/* Script_FinishBackgroundLoad: clear bit 4 in `p->f_de` (u16). */
void Script_FinishBackgroundLoad(void *p) {
    unsigned short *flags = (unsigned short *)((char *)p + 0xde);
    *flags &= ~0x10;
}
