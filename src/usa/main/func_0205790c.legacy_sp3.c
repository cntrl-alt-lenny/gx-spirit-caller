extern int func_02057ec8(void *ctx, int sock, const void *a2, int a3, int *done, int *result, char *name);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern signed char *func_020a7294(signed char *dst, signed char *src, int n);
extern char data_020fffd8[], data_020ffff0[], data_020ffffc[], data_02100008[], data_02100014[];
struct Buffer { signed char *data; int unk4; int size; int used; };
int func_0205790c(void *ctx, int sock, struct Buffer *buf, int *out, int compact, char *name) {
    int size, total, remaining;
    signed char *data;
    int used;
    int result, done, count;
    if (!buf) func_020a6c60(data_020fffd8, data_020ffff0, 0, 0x1b9);
    total = 0;
    size = buf->size;
    used = buf->used;
    data = buf->data;
    remaining = size - used;
    if (remaining == 0) return 0;
    do {
        result = func_02057ec8(ctx, sock, data + (used + total), remaining, &done, &count, name);
        if (result != 0) return result;
        if (count != 0) { total += count; remaining -= count; }
    } while (count != 0 && remaining != 0);
    if (compact) {
        if (total > 0) {
            func_020a7294(data, data + total, remaining + 1);
            size -= total;
        }
    } else { used += total; }
    if (size < 0) func_020a6c60(data_020ffffc, data_020ffff0, 0, 0x1de);
    if (used < 0) func_020a6c60(data_02100008, data_020ffff0, 0, 0x1df);
    if (used > size) func_020a6c60(data_02100014, data_020ffff0, 0, 0x1e0);
    buf->size = size;
    buf->used = used;
    if (out) *out = done;
    return 0;
}


