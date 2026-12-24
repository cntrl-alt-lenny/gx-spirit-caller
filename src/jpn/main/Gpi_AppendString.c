extern int func_020aace8(const char *s);
extern int func_0205802c(void *ctx, void *buf, char *src, int count);

int Gpi_AppendString(void *ctx, void *buf, char *s) {
    int r = func_020aace8(s);
    return func_0205802c(ctx, buf, s, r);
}
