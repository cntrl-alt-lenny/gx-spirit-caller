extern char data_02101280[];
extern char data_02101294[];
extern char data_021012cc[];
extern char data_021012e4[];
extern int Gs_PollSocket(int fd, int *rd, int *wr, int *ex);
extern void func_020604a4(int a, ...);
extern void Gpi_SetError(int *context, int error, int message);
extern void Gpi_QueueError(void *context, int a1, int kind);

int func_020601d0(int *ctx, int arg, int *status) {
    int a = 0;
    int b = 0;
    int r;

    r = Gs_PollSocket(arg, 0, &a, &b);
    if (r == -1) {
        func_020604a4((int)ctx, data_02101280);
        Gpi_SetError(ctx, 5, (int)data_02101294);
        Gpi_QueueError(ctx, 3, 1);
        return 3;
    }
    if (r > 0) {
        if (b != 0) {
            func_020604a4((int)ctx, data_021012cc);
            *status = 4;
            return 0;
        }
        if (a != 0) {
            func_020604a4((int)ctx, data_021012e4);
            *status = 3;
            return 0;
        }
    }
    *status = 0;
    return 0;
}
