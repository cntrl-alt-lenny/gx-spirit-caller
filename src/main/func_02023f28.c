/* func_02023f28: MMIO halfword RMW on REG (0x4000008): clear low 2
 * bits, OR in the signed-halfword field p->f_c8, write back; ret 1.
 * orr dest is the masked reg value (reg & ~3) first, then the field. */
int func_02023f28(char *p) {
    volatile unsigned short *reg = (volatile unsigned short *)0x4000008;
    signed short v = *(signed short *)(p + 0xc8);
    *reg = (unsigned short)((*reg & ~3) | v);
    return 1;
}
