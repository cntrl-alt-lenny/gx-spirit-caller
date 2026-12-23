extern int data_021a8240;
extern void func_02098618(void *ctx);
extern void func_0209ca74(unsigned int dma, int src, void *dst, int size, void (*callback)(void *), void *arg, int async);

int func_020985cc(int a0, int a1, int a2, int a3) {
    func_0209ca74(data_021a8240, a2, (void *)a1, a3, func_02098618, (void *)a0, 1);
    return 6;
}
