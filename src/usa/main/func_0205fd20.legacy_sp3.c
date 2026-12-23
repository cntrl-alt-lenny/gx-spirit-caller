extern int func_02060250(int src, char *key, char *buf, int size);
extern int func_020aab90(int a0, int a1, ...);
extern int func_0205fda4(int a, int b, int c, int d, int e);
extern char data_021010dc[];
extern char data_021010e4[];

int func_0205fd20(int a0, int a1, int a2, int src) {
    char buf[0x40];
    int v[3];
    int n;

    n = func_02060250(src, data_021010dc, buf, 0x40);
    if (n == 0) {
        return n;
    }
    n = func_020aab90((int)buf, (int)data_021010e4, &v[0], &v[1], &v[2]);
    if (n != 3) {
        return n;
    }
    return func_0205fda4(a0, (int)v, a1, 2, 0);
}
