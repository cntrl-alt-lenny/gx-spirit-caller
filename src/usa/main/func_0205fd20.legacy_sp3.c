extern int Gpi_CopyCommandValue(char *line, char *key, char *out, int size);
extern int sscanf(int src, int format, ...);
extern int func_0205fda4(int a, int b, int c, int d, int e);
extern char data_021010dc[];
extern char data_021010e4[];

/* type, text and length are not used. */
int func_0205fd20(int *ctx, void *peer, int type, char *headers, char *text, int length) {
    char buf[0x40];
    int v[3];
    int n;

    n = Gpi_CopyCommandValue(headers, data_021010dc, buf, 0x40);
    if (n == 0) {
        return n;
    }
    n = sscanf((int)buf, (int)data_021010e4, &v[0], &v[1], &v[2]);
    if (n != 3) {
        return n;
    }
    return func_0205fda4((int)ctx, (int)v, (int)peer, 2, 0);
}
