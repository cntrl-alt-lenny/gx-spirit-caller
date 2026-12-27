struct s_020a5f10 {
    int f0;
    int f4;
};

int CTRDGi_RestoreAccessCycle(struct s_020a5f10 *self) {
    volatile unsigned short *reg = (volatile unsigned short *)0x04000204;
    int v;

    *reg = (self->f0 << 2) | (*reg & ~0xc);
    v = (self->f4 << 4) | (*reg & ~0x10);
    *reg = v;
    return v;
}
