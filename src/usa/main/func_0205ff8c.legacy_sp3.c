extern char data_02101154[], data_02101164[], data_02101174[], data_02101180[], data_02101190[];
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void func_0205ff60(int *a0, int a1, int a2);
extern void func_02058560(void *a0, int a1, int a2);

int func_0205ff8c(int *ctx, char *text, int *offset, char *key, char *value) {
    int c;
    char *start;
    int n;
    int count;
    if (text == 0) func_020a6c60(data_02101154, data_02101164, 0, 0x199);
    if (key == 0) func_020a6c60(data_02101174, data_02101164, 0, 0x19a);
    if (value == 0) func_020a6c60(data_02101180, data_02101164, 0, 0x19b);
    start = text + *offset;
    if (*start != '\\') {
        func_0205ff60(ctx, 1, (int)data_02101190);
        func_02058560(ctx, 3, 1);
        return 3;
    }
    c = start[1];
    text = start + 2;
    n = 0;
    while (c != '\\') {
        if (c == 0) {
            func_0205ff60(ctx, 1, (int)data_02101190);
            func_02058560(ctx, 3, 1);
            return 3;
        }
        if (n == 0x1ff) {
            func_0205ff60(ctx, 1, (int)data_02101190);
            func_02058560(ctx, 3, 1);
            return 3;
        }
        *key++ = c;
        c = *text++;
        n++;
    }
    *key = 0;
    count = 0;
    while ((c = *text++) != '\\' && c != 0) {
        if (count == 0x1ff) {
            func_0205ff60(ctx, 1, (int)data_02101190);
            func_02058560(ctx, 3, 1);
            return 3;
        }
        *value++ = c;
        count++;
    }
    *value = 0;
    *offset += text - start - 1;
    return 0;
}




