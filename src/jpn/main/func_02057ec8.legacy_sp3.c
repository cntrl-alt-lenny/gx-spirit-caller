extern int func_02054c84(int sock, const void *buf, int len, int flags);
extern int func_02054b88(int sock);
extern void func_0205ff60(int *a0, int a1, int a2);
extern void func_02058560(void *a0, int a1, int a2);
extern void func_02060430(int a, ...);
extern char data_02100114[];
extern char data_0210013c[];

int func_02057ec8(void *ctx, int sock, const void *a2, int a3, int *done, int *result, char *name) {
    int r;
    int err;

    r = func_02054c84(sock, a2, a3, 0);
    if (r == -1) {
        err = func_02054b88(sock);
        if (err != -6 && err != -26 && err != -76) {
            if (name[0] == 'P' && name[1] == 'R') {
                return 3;
            }
            func_0205ff60((int *)ctx, 5, (int)data_02100114);
            func_02058560(ctx, 3, 0);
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
