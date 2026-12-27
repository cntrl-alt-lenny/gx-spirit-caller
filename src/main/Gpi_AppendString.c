extern int func_020aaddc(const char *s);
extern int func_020580a0(void *ctx, void *buf, char *src, int count);

int Gpi_AppendString(void *context, void *buffer, char *text) {
    int r = func_020aaddc(text);
    return func_020580a0(context, buffer, text, r);
}
