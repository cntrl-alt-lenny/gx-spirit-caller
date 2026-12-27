extern char data_021011a0[];
extern char data_021011b4[];
extern char data_021011ec[];
extern char data_02101204[];
extern int Gs_PollSocket(int fd, int *rd, int *wr, int *ex);
extern void func_02060430(int a, ...);
extern void Gpi_SetError(int *context, int error, int message);
extern void Gpi_QueueError(void *context, int a1, int kind);

int func_0206015c(int *ctx, int arg, int *status) {
    int a = 0;
    int b = 0;
    int r;

    r = Gs_PollSocket(arg, 0, &a, &b);
    if (r == -1) {
        func_02060430((int)ctx, data_021011a0);
        Gpi_SetError(ctx, 5, (int)data_021011b4);
        Gpi_QueueError(ctx, 3, 1);
        return 3;
    }
    if (r > 0) {
        if (b != 0) {
            func_02060430((int)ctx, data_021011ec);
            *status = 4;
            return 0;
        }
        if (a != 0) {
            func_02060430((int)ctx, data_02101204);
            *status = 3;
            return 0;
        }
    }
    *status = 0;
    return 0;
}
