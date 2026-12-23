int func_ov006_021ca3ac(char *self) {
    volatile unsigned short *reg = (volatile unsigned short *)0x0400100a;
    int lo, hi;

    *reg = (unsigned short)((*reg & ~3) | 1);
    *reg = (unsigned short)((*reg & 0x43) | 0x210 | 0x2000);

    lo = -*(int *)(self + 0x78);
    hi = -*(int *)(self + 0x7c);
    *(volatile unsigned int *)((char *)reg + 0xa) =
        (unsigned)(lo & 0x1ff) | ((unsigned)(hi << 16) & 0x01ff0000);
    return 1;
}
