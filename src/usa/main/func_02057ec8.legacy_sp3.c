extern int func_02054c84(int sock, const void *buf, int len, int flags);
extern int Gs_GetSocketError(int sock);
extern void Gpi_SetError(int *context, int error, int message);
extern void Gpi_QueueError(void *context, int a1, int kind);
extern void func_02060430(int a, ...);
extern char data_02100114[];
extern char data_0210013c[];

int func_02057ec8(void *ctx, int sock, const void *a2, int a3, int *done, int *result, char *name) {
    int r;
    int err;

    r = func_02054c84(sock, a2, a3, 0);
    if (r == -1) {
        err = Gs_GetSocketError(sock);
        if (err != -6 && err != -26 && err != -76) {
            if (name[0] == 'P' && name[1] == 'R') {
                return 3;
            }
            Gpi_SetError((int *)ctx, 5, (int)data_02100114);
            Gpi_QueueError(ctx, 3, 0);
            return 3;
        }
        *result = 0;
        *done = 0;
    } else if (r != 0) {
        *result = r;
        *done = 0;
    } else {
        func_02060430((int)ctx, data_0210013c, name);
        *result = 0;
        *done = 1;
    }
    return 0;
}
