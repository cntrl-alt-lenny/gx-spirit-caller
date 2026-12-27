extern int func_020601d0(void *ctx, int a1, int *status);
extern void Gpi_SetError(void *context, int error, void *message);
extern void Gpi_QueueError(void *context, int a1, int kind);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02100370[];
extern char data_02100398[];
extern char data_021003b0[];

int func_02058954(void **a0) {
    void *p = *a0;
    int local;
    int ret = func_020601d0(a0, *(int *)((char *)p + 0x1d4), &local);

    if (ret != 0) {
        return ret;
    }
    if (local == 4) {
        Gpi_SetError(a0, 0x107, data_02100370);
        Gpi_QueueError(a0, 4, 1);
        return 4;
    }
    if (local == 0) {
        return 0;
    }
    if (local != 3) {
        Assert_Fail(data_02100398, data_021003b0, 0, 0x2ef);
    }
    *(int *)((char *)p + 0x1d8) = 2;
    return 0;
}
