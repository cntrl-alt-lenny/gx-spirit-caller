extern int func_020aace8(const char *s);
extern int func_0205802c(void *ctx, void *buf, char *src, int count);

int Gpi_AppendString(void *context, void *buffer, char *text) {
    int r = func_020aace8(text);
    return func_0205802c(context, buffer, text, r);
}
