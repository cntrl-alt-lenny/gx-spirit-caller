typedef struct { char *data; int cap; int len; int fC; int kind; int offset; } StrBuf;
typedef struct { char pad[0x10]; int timer; char pad14[0x24]; struct Self0205407c *list; } Node;
typedef struct Self0205407c { int count; } Self0205407c;
extern char data_02100a74[], data_02100a84[], data_02100ac4[], data_02100ad4[], data_02100ad8[], data_02100ae0[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_020aace8(const char *s);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int value);
extern int func_0205802c(void *ctx, StrBuf *buf, const char *src, int count);
extern int func_02058134(void *ctx, StrBuf *b, char c);
extern void DArray_AppendItem(Self0205407c *self, void *val);
/* The original consumes the timer left in r0 even when out is null. */
extern int Gs_GetSeconds(int *out);
int func_0205c34c(void *ctx, Node *node, int kind, const char *s) {
    int len;

    int result;
    if (node == 0) Assert_Fail(data_02100a74, data_02100a84, 0, 0x340);
    if (s == 0) Assert_Fail(data_02100ac4, data_02100a84, 0, 0x341);
    len = func_020aace8(s);
    StrBuf buf = {0};
    buf.kind = kind;
    result = Gpi_AppendString(ctx, &buf, data_02100ad4);
    if (result != 0) return result;
    result = Gpi_AppendInt(ctx, &buf, kind);
    if (result != 0) return result;
    result = Gpi_AppendString(ctx, &buf, data_02100ad8);
    if (result != 0) return result;
    result = Gpi_AppendInt(ctx, &buf, len);
    if (result != 0) return result;
    result = Gpi_AppendString(ctx, &buf, data_02100ae0);
    if (result != 0) return result;
    buf.offset = buf.len;
    result = func_0205802c(ctx, &buf, s, len);
    if (result != 0) return result;
    result = func_02058134(ctx, &buf, 0);
    if (result != 0) return result;
    DArray_AppendItem(node->list, &buf);
    node->timer = Gs_GetSeconds(0) + 0x12c;
    return 0;
}


