typedef struct {
    char *data;
    int cap;
    int len;
} StrBuf;

extern void *GsMem_ResizeBlock(void *p, int size);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char gGpiOutputBufferAssertText[];
extern char gGpiBufferFileName[];
extern char gGpiBufferOutOfMemoryText[];

int Gpi_AppendChar(void *ctx, StrBuf *b, char c) {
    int len;
    int cap;
    char *data;

    if (b == 0) {
        Assert_Fail(gGpiOutputBufferAssertText, gGpiBufferFileName, 0, 0x25);
    }
    len = b->len;
    cap = b->cap;
    data = b->data;
    if (cap == len) {
        cap += 0x800;
        data = GsMem_ResizeBlock(data, cap + 1);
        if (data == 0) {
            Gpi_SetErrorString(ctx, gGpiBufferOutOfMemoryText);
            return 1;
        }
    }
    data[len] = c;
    data[len + 1] = 0;
    b->len++;
    b->cap = cap;
    b->data = data;
    return 0;
}
