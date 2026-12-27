extern void *GsMem_ResizeBlock(void *p, int size);
extern int Gs_GetSocketError(int unused0);
extern int func_02054cd8(int unused0, int unused1, int unused2, int unused3);
extern void Gpi_SetErrorString(void *context, char *message);
extern void func_02060430(int a, ...);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_020ffff0[], data_02100020[], data_02100038[], data_0210004c[], data_02100060[], data_02100074[], data_02100084[], data_021000b0[], data_021000d4[];
struct Buffer { char *data; int size; int used; };
int func_02057a8c(int *ctx, int sock, struct Buffer *buf, int *out, int *done, char *name) {
    char *data;
    int used, size, count, total, ended;
    if (sock == -1) Assert_Fail(data_02100020, data_020ffff0, 0, 0x150);
    if (!buf) Assert_Fail(data_02100038, data_020ffff0, 0, 0x151);
    if (!out) Assert_Fail(data_0210004c, data_020ffff0, 0, 0x152);
    if (!done) Assert_Fail(data_02100060, data_020ffff0, 0, 0x153);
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
                Gpi_SetErrorString(ctx, data_02100074);
                return 1;
            }
        }
        count = func_02054cd8(sock, (int)(data + used), size - used, 0);
        if (count == -1) {
            int err = Gs_GetSocketError(sock);
            if (err != -6 && err != -26 && err != -76) {
                Gpi_SetErrorString(ctx, data_02100084);
                return 3;
            }
        } else if (count != 0) {
            used += count;
            total += count;
        } else {
            ended = 1;
            func_02060430((int)ctx, (int)data_021000b0, name);
        }
        data[used] = 0;
    } while (count != -1 && !ended && total < 0x20000);
    if (total != 0) func_02060430((int)ctx, (int)data_021000d4, name, total);
    buf->data = data;
    buf->used = used;
    buf->size = size;
    *out = total;
    *done = ended;
    return 0;
}

