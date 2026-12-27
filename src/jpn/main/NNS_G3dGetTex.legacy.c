void *NNS_G3dGetTex(void *self) {
    unsigned short fc = *(unsigned short *)((char *)self + 0xc);
    unsigned short fe = *(unsigned short *)((char *)self + 0xe);
    char *base = (char *)self + fc;

    if (fe != 1) {
        goto not_one;
    }
    if (*(int *)self == 0x30585442) {
        return (char *)self + *(int *)base;
    }
    return 0;
not_one:
    return (char *)self + *(int *)(base + 4);
}
