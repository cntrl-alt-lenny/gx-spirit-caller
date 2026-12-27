extern char data_02101234[], data_02101244[], data_02101254[], data_02101260[], data_02101270[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void Gpi_SetError(int *context, int error, int message);
extern void Gpi_QueueError(void *context, int a1, int kind);

int func_02060000(int *ctx, char *text, int *offset, char *key, char *value) {
    int c;
    char *start;
    int n;
    int count;
    if (text == 0) Assert_Fail(data_02101234, data_02101244, 0, 0x199);
    if (key == 0) Assert_Fail(data_02101254, data_02101244, 0, 0x19a);
    if (value == 0) Assert_Fail(data_02101260, data_02101244, 0, 0x19b);
    start = text + *offset;
    if (*start != '\\') {
        Gpi_SetError(ctx, 1, (int)data_02101270);
        Gpi_QueueError(ctx, 3, 1);
        return 3;
    }
    c = start[1];
    text = start + 2;
    n = 0;
    while (c != '\\') {
        if (c == 0) {
            Gpi_SetError(ctx, 1, (int)data_02101270);
            Gpi_QueueError(ctx, 3, 1);
            return 3;
        }
        if (n == 0x1ff) {
            Gpi_SetError(ctx, 1, (int)data_02101270);
            Gpi_QueueError(ctx, 3, 1);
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
            Gpi_SetError(ctx, 1, (int)data_02101270);
            Gpi_QueueError(ctx, 3, 1);
            return 3;
        }
        *value++ = c;
        count++;
    }
    *value = 0;
    *offset += text - start - 1;
    return 0;
}




