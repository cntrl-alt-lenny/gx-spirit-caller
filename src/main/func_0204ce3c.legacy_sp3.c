extern void *DwcMatch_GetWork(void);
extern void *func_0204ead0(int a, int b, int c, int d, int e, int f);

void *func_0204ce3c(int a0) {
    void *ctx1 = DwcMatch_GetWork();
    void *ctx2 = DwcMatch_GetWork();
    void *ret = func_0204ead0(5, a0, *(int *)((char *)ctx1 + 0x24),
                               *(unsigned short *)((char *)ctx2 + 0xa4), 0, 0);

    *(int *)((char *)DwcMatch_GetWork() + 0x204) = 0;

    return ret;
}
