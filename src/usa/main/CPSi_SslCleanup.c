/* CPSi_SslCleanup: tail-call MI_CpuFill8(&data_021a063c, 0, 0x170). */

extern int MI_CpuFill8(void *p, int a, int b);

extern char data_021a063c[];

int CPSi_SslCleanup(void) {
    return MI_CpuFill8(data_021a063c, 0, 0x170);
}
