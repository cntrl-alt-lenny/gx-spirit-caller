extern int func_020602c4(char *line, char *key, char *out, int size);
extern int sscanf(int a0, int a1, ...);
extern int func_0205fe18(int a, int b, int c, int d, int e);
extern char data_021011bc[];
extern char data_021011c4[];

/* type, text and length are not used. */
int func_0205fd94(int *ctx, void *peer, int type, char *headers, char *text, int length) {
    char buf[0x40];
    int v[3];
    int n;

    n = func_020602c4(headers, data_021011bc, buf, 0x40);
    if (n == 0) {
        return n;
    }
    n = sscanf((int)buf, (int)data_021011c4, &v[0], &v[1], &v[2]);
    if (n != 3) {
        return n;
    }
    return func_0205fe18((int)ctx, (int)v, (int)peer, 2, 0);
}
