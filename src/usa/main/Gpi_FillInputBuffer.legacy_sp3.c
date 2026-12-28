extern void *GsMem_ResizeBlock(void *p, int size);
extern int Gs_GetSocketError(int unused0);
extern int Gs_ReceiveBuffer(int socket, void *buffer, int size, int flags);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_IgnoreDebugMessage(int a, ...);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char gGpiBufferFileName[], gGpiSocketValidAssertText[], gGpiInputBufferAssertText[], gGpiBytesReadAssertText[], gGpiConnClosedAssertText[], gGpiBufferOutOfMemoryText[], gGpiSocketReadErrorText[], gGpiReceiveClosedLogFormat[], gGpiReceiveTotalLogFormat[];
struct Buffer { char *data; int size; int used; };
int Gpi_FillInputBuffer(int *ctx, int sock, struct Buffer *buf, int *out, int *done, char *name) {
    char *data;
    int used, size, count, total, ended;
    if (sock == -1) Assert_Fail(gGpiSocketValidAssertText, gGpiBufferFileName, 0, 0x150);
    if (!buf) Assert_Fail(gGpiInputBufferAssertText, gGpiBufferFileName, 0, 0x151);
    if (!out) Assert_Fail(gGpiBytesReadAssertText, gGpiBufferFileName, 0, 0x152);
    if (!done) Assert_Fail(gGpiConnClosedAssertText, gGpiBufferFileName, 0, 0x153);
    data = buf->data;
    used = buf->used;
    size = buf->size;
    total = 0;
    ended = 0;
    do {
        if (used + 0x800 > size) {
            size = used + 0x800;
            data = GsMem_ResizeBlock(data, size + 1);
            if (!data) {
                Gpi_SetErrorString(ctx, gGpiBufferOutOfMemoryText);
                return 1;
            }
        }
        count = Gs_ReceiveBuffer(sock, data + used, size - used, 0);
        if (count == -1) {
            int err = Gs_GetSocketError(sock);
            if (err != -6 && err != -26 && err != -76) {
                Gpi_SetErrorString(ctx, gGpiSocketReadErrorText);
                return 3;
            }
        } else if (count != 0) {
            used += count;
            total += count;
        } else {
            ended = 1;
            Gpi_IgnoreDebugMessage((int)ctx, (int)gGpiReceiveClosedLogFormat, name);
        }
        data[used] = 0;
    } while (count != -1 && !ended && total < 0x20000);
    if (total != 0) Gpi_IgnoreDebugMessage((int)ctx, (int)gGpiReceiveTotalLogFormat, name, total);
    buf->data = data;
    buf->used = used;
    buf->size = size;
    *out = total;
    *done = ended;
    return 0;
}

